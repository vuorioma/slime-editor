#include "Engine.h"
#include "Renderer.h"
#include "core/FileWatcher.h"
#include "core/Physics.h"

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <format>
#include <memory>
#include <optional>

namespace {

// A run with no one watching (--precompile, run by the build): errors are printed and not shown in a dialog.
bool g_unattended = false;

// Every Object's colliders as wireframes over the frame, in ImGui's background draw list (the stats window's
// Colliders): a static Object's green, a dynamic one's blue, a kinematic one's orange. A ball is three circles. They
// show through everything, as they are not depth tested.
void DrawColliders(const Scene& scene, const std::vector<Transform>& transforms, const Camera& camera) {
    ImVec2 size = ImGui::GetIO().DisplaySize;
    if (size.x <= 0 || size.y <= 0) return;
    float4x4 view = camera.View();
    float4x4 projection = camera.Projection(size.x / size.y);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    auto toView = [&](float3 p) {
        float4 v = view * float4{p.x, p.y, p.z, 1.0f};
        return float3{v.x, v.y, v.z};
    };
    auto toPixel = [&](float3 v) {
        float4 clip = projection * float4{v.x, v.y, v.z, 1.0f};
        return ImVec2{(clip.x / clip.w * 0.5f + 0.5f) * size.x, (0.5f - clip.y / clip.w * 0.5f) * size.y};
    };
    // An edge in view space, which looks down -Z, cut at the near plane so that no part behind the camera wraps
    // around the screen.
    float nearZ = -camera.nearZ;
    auto edge = [&](float3 a, float3 b, ImU32 color) {
        if (a.z > nearZ && b.z > nearZ) return;
        if (a.z > nearZ) a = a + (b - a) * ((nearZ - a.z) / (b.z - a.z));
        else if (b.z > nearZ) b = b + (a - b) * ((nearZ - b.z) / (a.z - b.z));
        draw->AddLine(toPixel(a), toPixel(b), color);
    };
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        ImU32 color = object.kinematic ? IM_COL32(255, 150, 40, 255)
                      : object.dynamic ? IM_COL32(70, 160, 255, 255)
                                       : IM_COL32(80, 230, 90, 255);
        const Transform& world = transforms[i];
        auto toWorld = [&](float3 local) { return toView(world.position + Rotate(world.rotation, local * world.scale)); };
        for (const Collider& collider : object.colliders) {
            if (collider.sphere) {
                // Around the three axes of the Object, so a ball shows how it turns.
                constexpr int kSegments = 24;
                float radius = collider.size.x * 0.5f;
                for (int axis = 0; axis < 3; ++axis) {
                    auto around = [&](int k) {
                        float angle = 2 * kPi * k / kSegments, c = radius * std::cos(angle), s = radius * std::sin(angle);
                        float3 offset = axis == 0 ? float3{0, c, s} : axis == 1 ? float3{c, 0, s} : float3{c, s, 0};
                        return toWorld(collider.center + offset);
                    };
                    for (int k = 0; k < kSegments; ++k) edge(around(k), around(k + 1), color);
                }
                continue;
            }
            if (collider.capsule) {
                // The circles where the cylinder meets the two half balls, and four lines between them.
                constexpr int kSegments = 24;
                float radius = collider.Radius(), cylinder = collider.size.y * 0.5f - radius;
                auto point = [&](float3 local) { return toWorld(collider.center + Rotate(collider.rotation, local)); };
                for (float y : {-cylinder, cylinder})
                    for (int k = 0; k < kSegments; ++k) {
                        float a = 2 * kPi * k / kSegments, b = 2 * kPi * (k + 1) / kSegments;
                        edge(point({radius * std::cos(a), y, radius * std::sin(a)}), point({radius * std::cos(b), y, radius * std::sin(b)}), color);
                    }
                for (float3 side : {float3{radius, 0, 0}, float3{-radius, 0, 0}, float3{0, 0, radius}, float3{0, 0, -radius}})
                    edge(point(side + float3{0, -cylinder, 0}), point(side + float3{0, cylinder, 0}), color);
                continue;
            }
            // Corner c is on the +X side for bit 1, +Y for bit 2, +Z for bit 4; placed as the physics body is.
            float3 corners[8];
            for (int c = 0; c < 8; ++c) {
                float3 side = {c & 1 ? 0.5f : -0.5f, c & 2 ? 0.5f : -0.5f, c & 4 ? 0.5f : -0.5f};
                corners[c] = toWorld(collider.center + Rotate(collider.rotation, collider.size * side));
            }
            for (int c = 0; c < 8; ++c)
                for (int bit : {1, 2, 4})
                    if (!(c & bit)) edge(corners[c], corners[c | bit], color);
        }
    }
}

}  // namespace

void Fatal(const char* fmt, ...) {
    char message[2048];
    va_list args;
    va_start(args, fmt);
    vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
    fprintf(stderr, "FATAL: %s\n", message);
    if (!g_unattended) MessageBoxA(nullptr, message, "sdf_engine", MB_ICONERROR);
    exit(1);
}

// The spawn slots: placeholder Objects without a shape at the end of the running scene, which Frame::Spawn fills and
// Frame::Despawn empties. When none is free, Spawn adds as many again as there are. After update, RunApp hands the
// renderer the slots added and what changed in them.
struct SpawnSlots {
    struct Change {
        uint32_t object;
        bool spawned;  // or despawned
    };
    Object placeholder;
    uint32_t first = 0;           // the first slot among the scene's Objects
    std::vector<uint32_t> free;   // the lowest last
    std::vector<bool> live;       // per slot
    uint32_t added = 0;           // slots this frame, the last ones
    std::vector<Change> changes;  // this frame's, in order: a slot may be emptied and filled again
    const std::vector<ShapeLayout>* layouts = nullptr;  // the loaded shapes'
};

uint32_t Frame::Spawn(Object object) {
    if (!object.shape) throw std::invalid_argument("a spawned Object needs a shape");
    auto shape = std::find_if(scene.shapes.begin(), scene.shapes.end(), [&](const Shape& s) { return s.Path() == object.shape->Path(); });
    if (shape == scene.shapes.end())
        throw std::invalid_argument(std::format("shape {} is not one of the scene's (Scene::AddShape)", object.shape->Path()));
    object.shapeIndex = (uint32_t)(shape - scene.shapes.begin());
    const ShapeLayout& layout = (*spawns->layouts)[object.shapeIndex];
    if (layout.PartCount() != 1 || layout.shadow)
        throw std::invalid_argument(std::format("shape {} is in parts or has a shadow shape, so it cannot be spawned", object.shape->Path()));
    if (object.rig || !object.sounds.empty() || object.parent != -1)
        throw std::invalid_argument("a spawned Object has no rig, sounds or parent");
    if (object.materials.empty() || object.materials.size() > SceneGpu::kSpawnMaterialSlots)
        throw std::invalid_argument(std::format("a spawned Object has 1 to {} materials", SceneGpu::kSpawnMaterialSlots));
    for (uint32_t material : object.materials)
        if (material >= scene.materials.size()) throw std::invalid_argument(std::format("a spawned Object uses missing material {}", material));
    if (object.kinematic && object.colliders.empty()) throw std::invalid_argument("a spawned kinematic Object needs colliders");
    try {
        PackParams(layout, object.params, object.bones, nullptr);
    } catch (const ShapeError& error) {
        throw std::invalid_argument(std::format("{}: {}", object.shape->Path(), error.what()));
    }
    if (spawns->free.empty()) {
        uint32_t count = std::max<uint32_t>(16, (uint32_t)spawns->live.size());
        uint32_t end = (uint32_t)scene.objects.size() + count;
        scene.objects.resize(end, spawns->placeholder);
        spawns->live.resize(spawns->live.size() + count, false);
        for (uint32_t i = end; i-- > end - count;) spawns->free.push_back(i);
        spawns->added += count;
    }
    object.dynamic = true;
    uint32_t index = spawns->free.back();
    spawns->free.pop_back();
    spawns->live[index - spawns->first] = true;
    scene.objects[index] = std::move(object);
    spawns->changes.push_back({index, true});
    return index;
}

void Frame::SwitchScene(uint32_t index) {
    if (index >= sceneCount) throw std::out_of_range(std::format("scene {} of {}", index, sceneCount));
    nextScene = (int32_t)index;
}

uint32_t Frame::AddCharacter(const Collider& capsule, float3 position) {
    if (!capsule.capsule) throw std::invalid_argument("a character's collider is a capsule");
    return physics->AddUprightCapsule(position, capsule.Radius(), capsule.size.y * 0.5f - capsule.Radius());
}
float3 Frame::BodyPosition(uint32_t body) const { return physics->Position(body); }
float3 Frame::BodyVelocity(uint32_t body) const { return physics->Velocity(body); }
void Frame::SetBodyVelocity(uint32_t body, float3 velocity) { physics->SetVelocity(body, velocity); }
void Frame::TeleportBody(uint32_t body, float3 position) { physics->Teleport(body, position); }
std::optional<float> Frame::Raycast(float3 origin, float3 direction, float maxDistance, std::optional<uint32_t> ignoredBody) const {
    return physics->Raycast(origin, direction, maxDistance, ignoredBody);
}

void Frame::Despawn(uint32_t object) {
    if (object < spawns->first || object - spawns->first >= spawns->live.size() || !spawns->live[object - spawns->first])
        throw std::invalid_argument(std::format("object {} was not spawned", object));
    spawns->live[object - spawns->first] = false;
    spawns->free.push_back(object);
    scene.objects[object] = spawns->placeholder;
    spawns->changes.push_back({object, false});
}

namespace {

struct WindowState {
    uint32_t width = 0;
    uint32_t height = 0;
    bool resized = false;
    InputState input;
    bool captured = false;    // Escape toggles it: the mouse is hidden and held in the window
    bool focused = false;
    bool cursorHeld = false;  // what the cursor is doing now, see ApplyCursor
};

// The window exists before the renderer (and ImGui) does.
bool GuiWantsMouse() { return ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse; }

// The cursor is held while the window has focus and the mouse is captured (Escape toggles it). Held: hidden and
// pinned to the middle of the window, while raw input keeps delivering the motion, which turns the camera. Not
// held: shown, for the GUI, and the camera keeps its orientation.
void ApplyCursor(HWND hwnd, WindowState* state) {
    bool hold = state->focused && state->captured;
    if (hold == state->cursorHeld) return;
    state->cursorHeld = hold;
    if (hold) {
        RECT client;
        GetClientRect(hwnd, &client);
        POINT center = {(client.right - client.left) / 2, (client.bottom - client.top) / 2};
        ClientToScreen(hwnd, &center);
        RECT clip = {center.x, center.y, center.x + 1, center.y + 1};
        ClipCursor(&clip);
        SetCapture(hwnd);
        ShowCursor(FALSE);
    } else {
        ReleaseCapture();
        ClipCursor(nullptr);
        ShowCursor(TRUE);
    }
    // The GUI gets no mouse while the cursor is held.
    if (ImGui::GetCurrentContext()) {
        ImGuiIO& io = ImGui::GetIO();
        if (hold) io.ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange;
        else io.ConfigFlags &= ~(ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    auto state = (WindowState*)GetWindowLongPtrW(hwnd, GWLP_USERDATA);
    bool guiConsumed = Gui::HandleMessage(hwnd, msg, wparam, lparam);

    switch (msg) {
    case WM_SIZE:
        if (state && wparam != SIZE_MINIMIZED) {
            state->width = LOWORD(lparam);
            state->height = HIWORD(lparam);
            state->resized = true;
        }
        return 0;
    case WM_INPUT: {
        RAWINPUT raw;
        UINT size = sizeof(raw);
        if (state && GetRawInputData((HRAWINPUT)lparam, RID_INPUT, &raw, &size, sizeof(RAWINPUTHEADER)) != (UINT)-1 &&
            raw.header.dwType == RIM_TYPEMOUSE && !(raw.data.mouse.usFlags & MOUSE_MOVE_ABSOLUTE)) {
            state->input.mouseDelta.x += (float)raw.data.mouse.lLastX;
            state->input.mouseDelta.y += (float)raw.data.mouse.lLastY;
        }
        break;
    }
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
    case WM_KEYUP:
    case WM_SYSKEYUP: {
        if (msg == WM_KEYDOWN && wparam == VK_ESCAPE) {
            // Escape toggles the mouse capture; a held key repeats, which does not count.
            if (state && !(lparam & (1 << 30))) {
                state->captured = !state->captured;
                ApplyCursor(hwnd, state);
            }
            return 0;
        }
        uint32_t scanCode = ((lparam >> 16) & 0xFF) | ((lparam & (1 << 24)) ? 0x100 : 0);
        if (state) state->input.keyDown[scanCode] = msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN;
        break;
    }
    case WM_MOUSEWHEEL:
        if (state && !GuiWantsMouse()) state->input.wheel += (float)GET_WHEEL_DELTA_WPARAM(wparam) / WHEEL_DELTA;
        return 0;
    case WM_SETFOCUS:
        if (state) {
            state->focused = true;
            ApplyCursor(hwnd, state);
        }
        break;
    case WM_KILLFOCUS:
        if (state) {
            state->focused = false;
            state->input.looking = false;
            ApplyCursor(hwnd, state);
            memset(state->input.keyDown, 0, sizeof(state->input.keyDown));
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    if (guiConsumed) return 1;
    return DefWindowProcW(hwnd, msg, wparam, lparam);
}

HWND CreateAppWindow(const std::string& title, uint32_t width, uint32_t height, WindowState* state, bool show) {
    WNDCLASSEXW wc = {sizeof(wc)};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = L"SdfEngineWindow";
    RegisterClassExW(&wc);

    std::wstring wideTitle(MultiByteToWideChar(CP_UTF8, 0, title.c_str(), (int)title.size(), nullptr, 0), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, title.c_str(), (int)title.size(), wideTitle.data(), (int)wideTitle.size());

    RECT rect = {0, 0, (LONG)width, (LONG)height};
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowExW(0, wc.lpszClassName, wideTitle.c_str(), WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                                rect.right - rect.left, rect.bottom - rect.top, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) Fatal("CreateWindowEx failed");

    state->width = width;
    state->height = height;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)state);

    RAWINPUTDEVICE mouse = {};
    mouse.usUsagePage = 0x01;  // generic desktop
    mouse.usUsage = 0x02;      // mouse
    mouse.hwndTarget = hwnd;
    if (!RegisterRawInputDevices(&mouse, 1, sizeof(mouse))) Fatal("RegisterRawInputDevices failed");

    if (show) ShowWindow(hwnd, SW_SHOW);
    return hwnd;
}

// A comma-separated list of numbers, such as "0,16,32".
std::vector<uint32_t> ParseList(char* text) {
    std::vector<uint32_t> values;
    for (char* value = text; *value;) {
        values.push_back((uint32_t)strtoul(value, &value, 10));
        if (*value == ',') ++value;
        else break;
    }
    return values;
}

// Waits until the counter reaches until: asleep on a high-resolution timer for most of it, then spinning the last
// fraction of a millisecond, which a timer cannot hit exactly.
void WaitUntil(HANDLE timer, LONGLONG until, LONGLONG frequency) {
    constexpr LONGLONG kSpinMicroseconds = 500;
    for (;;) {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        LONGLONG left = until - now.QuadPart;
        if (left <= 0) return;
        LONGLONG microseconds = left * 1000000 / frequency;
        if (microseconds <= kSpinMicroseconds || !timer) continue;
        LARGE_INTEGER due;
        due.QuadPart = -(microseconds - kSpinMicroseconds) * 10;  // relative, in 100 ns units
        if (SetWaitableTimerEx(timer, &due, 0, nullptr, nullptr, nullptr, 0)) WaitForSingleObject(timer, INFINITE);
    }
}

// Starts at the scene's first camera, if it has one.
Camera SceneCamera(const Scene& scene) { return scene.cameras.empty() ? Camera{} : scene.cameras[0]; }

// The shape files of a scene and the files they import: a SEAL shape's .seal file.
std::vector<std::string> WatchedPaths(const Scene& scene) {
    std::vector<std::string> paths;
    for (const ShapeModule& module : scene.ShapeModules()) paths.push_back(module.path);
    return paths;
}

// A scene as RunApp runs it: the program's scene with the spawn slots, its bodies, and what the frame loop keeps of it
// from one frame to the next. Each scene loaded has its own.
struct RunningScene {
    // The Objects that update spawns go after the scene's, far below it while their slots are empty.
    explicit RunningScene(const Scene& scene) : world(scene) {
        spawns.placeholder.name = "Spawn slot";
        spawns.placeholder.dynamic = true;
        spawns.placeholder.local.position = {0, -1e5f, 0};
        spawns.first = (uint32_t)world.objects.size();
    }

    // Once the renderer has loaded world: the bodies, the Objects placed every frame, and the shape files watched
    // unless watch is off.
    void Start(const Renderer& renderer, bool watch) {
        spawns.layouts = &renderer.ShapeLayouts();
        physics = std::make_unique<PhysicsWorld>(world);
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            const Object& object = world.objects[i];
            if (!object.shape || !object.visible || !object.dynamic) continue;
            (object.rig ? rigged : moving).push_back(i);
        }
        if (watch) watcher.Watch(WatchedPaths(world));
        shapesScene = world;
        appliedParams.resize(world.objects.size());
        appliedColliders.resize(world.objects.size());
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            if (world.objects[i].shape) appliedParams[i] = world.objects[i].params;
            appliedColliders[i] = world.objects[i].colliders;
        }
    }

    Scene world;
    SpawnSlots spawns;
    std::unique_ptr<PhysicsWorld> physics;
    bool started = true;  // until the first frame's update has run
    std::vector<uint32_t> rigged;  // the Objects posed every frame
    std::vector<uint32_t> moving;  // and the other dynamic ones, placed every frame where update left them

    // The shape files, and the files they import, are watched while the program runs, unless it is a release run.
    // When one changes they are read again into shapesScene, the scene with the latest files asked for, and compile
    // in the background while the frames draw the shapes from before.
    FileWatcher watcher;
    Scene shapesScene;
    float nextFileCheck = 0.0f;
    float reloadStart = 0.0f;
    std::string reloadError;
    // Per Object, the values of its shape's Params that the renderer has, and the colliders its body is made of.
    std::vector<ShapeParams> appliedParams;
    std::vector<std::vector<Collider>> appliedColliders;
};

}  // namespace

int RunApp(int argc, char** argv, const std::vector<Scene>& scenes, const AppSettings& appSettings, const UpdateFunction& update) {
    if (scenes.empty()) Fatal("RunApp was given no scene");
    bool debugLayer = false;
#ifdef _DEBUG
    debugLayer = true;
#endif
    bool vsync = appSettings.vsync;
    uint32_t maxFps = appSettings.maxFps;
    uint32_t width = appSettings.width, height = appSettings.height;
    uint32_t frameLimit = 0;  // 0: run until closed
    // With --frames, every upscaler with every skip setting (kSkip* flags) and every view in turn, each for that many
    // frames; with --capture, the last frame of each is saved there.
    std::vector<uint32_t> views = {kViewLit};
    std::vector<uint32_t> skips = {RenderSettings().skip};
    std::string captureDir;
    // With --frames and --capture-frames, every frame is saved there, numbered across the run, to be made into a
    // video (60 fps: a scripted run steps a sixtieth of a second). It takes the place of --capture.
    std::string framesDir;
    bool jitter = false;
    std::vector<UpscalerChoice> upscalers = {RenderSettings().upscaler};
    UpscalerQuality quality = RenderSettings().quality;
    int normals = -1;  // kNormals*, or -1 for the run's default: tetrahedral in a dev run, analytic in a release one
    float turn = 0.0f;  // degrees of yaw per frame, so scripted runs have motion
    // --orbit x,y,z,degrees: the camera circles the vertical axis through x,y,z at that many degrees per second,
    // keeping its distance and height and looking at the point. For video shots.
    float orbitArgs[4] = {};
    bool orbit = false;
    float cameraArgs[5] = {};
    bool cameraOverride = false;
    bool precompile = false;
    bool mute = false;
    uint32_t reloadEvery = 0;  // --reload-every n: frames between loads of the scene, 0 for none
    // A release run, the default in a package, has no tools: no shape file watching, no stats window and no debug
    // views. --dev turns them on in a package, --release off in the build.
    bool release = Packaged();
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--debug") == 0) debugLayer = true;
        else if (strcmp(argv[i], "--release") == 0) release = true;
        else if (strcmp(argv[i], "--dev") == 0) release = false;
        else if (strcmp(argv[i], "--precompile") == 0) precompile = g_unattended = true;
        else if (strcmp(argv[i], "--mute") == 0) mute = true;
        else if (strcmp(argv[i], "--vsync") == 0) vsync = true;
        else if (strcmp(argv[i], "--no-vsync") == 0) vsync = false;
        else if (strcmp(argv[i], "--max-fps") == 0 && i + 1 < argc) maxFps = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--size") == 0 && i + 1 < argc) sscanf_s(argv[++i], "%ux%u", &width, &height);        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) frameLimit = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--view") == 0 && i + 1 < argc) views = ParseList(argv[++i]);
        else if (strcmp(argv[i], "--skip") == 0 && i + 1 < argc) skips = ParseList(argv[++i]);
        else if (strcmp(argv[i], "--capture") == 0 && i + 1 < argc) captureDir = argv[++i];
        else if (strcmp(argv[i], "--capture-frames") == 0 && i + 1 < argc) framesDir = argv[++i];
        else if (strcmp(argv[i], "--jitter") == 0) jitter = true;
        else if (strcmp(argv[i], "--reload-every") == 0 && i + 1 < argc) reloadEvery = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--upscaler") == 0 && i + 1 < argc) {
            // A comma-separated list of off, dlss and fsr.
            upscalers.clear();
            char* context = nullptr;
            for (char* name = strtok_s(argv[++i], ",", &context); name; name = strtok_s(nullptr, ",", &context))
                upscalers.push_back(strcmp(name, "off") == 0   ? UpscalerChoice::Off
                                    : strcmp(name, "fsr") == 0 ? UpscalerChoice::Fsr
                                                               : UpscalerChoice::Dlss);
        } else if (strcmp(argv[i], "--quality") == 0 && i + 1 < argc)
            quality = (UpscalerQuality)std::min(atoi(argv[++i]), (int)UpscalerQuality::Count - 1);
        else if (strcmp(argv[i], "--normals") == 0 && i + 1 < argc)
            normals = strcmp(argv[++i], "tetrahedral") == 0 ? (int)kNormalsTetrahedral : (int)kNormalsAnalytic;
        else if (strcmp(argv[i], "--turn") == 0 && i + 1 < argc) turn = (float)atof(argv[++i]);
        else if (strcmp(argv[i], "--orbit") == 0 && i + 1 < argc)
            orbit = sscanf_s(argv[++i], "%f,%f,%f,%f", &orbitArgs[0], &orbitArgs[1], &orbitArgs[2], &orbitArgs[3]) == 4;
        else if (strcmp(argv[i], "--camera") == 0 && i + 1 < argc)
            cameraOverride = sscanf_s(argv[++i], "%f,%f,%f,%f,%f", &cameraArgs[0], &cameraArgs[1], &cameraArgs[2], &cameraArgs[3], &cameraArgs[4]) == 5;
    }

    if (!framesDir.empty()) std::filesystem::create_directories(framesDir);
    WindowState window;
    // A precompile needs a swap chain like any run, but its window stays hidden.
    HWND hwnd = CreateAppWindow(appSettings.title, width, height, &window, !precompile);

    Renderer renderer;
    // A dev run compiles the march shaders in a fraction of the time with tetrahedral normals; a release run has the
    // analytic gradient's cleaner ones.
    renderer.settings.normals = normals >= 0 ? (uint32_t)normals : release ? kNormalsAnalytic : kNormalsTetrahedral;
    renderer.settings.maxSteps = appSettings.maxSteps;
    renderer.settings.maxDistance = appSettings.maxDistance;
    renderer.settings.exposure = appSettings.exposure;
    renderer.settings.hazeDensity = appSettings.haze;
    renderer.settings.hazeColor[0] = appSettings.hazeColor.x;
    renderer.settings.hazeColor[1] = appSettings.hazeColor.y;
    renderer.settings.hazeColor[2] = appSettings.hazeColor.z;
    renderer.Init(hwnd, window.width, window.height, debugLayer);
    renderer.vsync = vsync;
    // A scripted run draws as fast as it can.
    renderer.capFps = maxFps != 0 && frameLimit == 0;
    if (maxFps) renderer.maxFps = maxFps;
    renderer.statsWindow = !release;
    if (views.empty() || release) views = {kViewLit};
    if (skips.empty()) skips = {RenderSettings().skip};
    if (upscalers.empty()) upscalers = {RenderSettings().upscaler};
    size_t setting = 0;  // index into upscalers x skips x views, then shots
    const std::vector<std::pair<std::string, Camera>>& shots = appSettings.shots;
    size_t perShot = upscalers.size() * skips.size() * views.size();
    size_t shot = 0;
    auto apply = [&](size_t index) {
        renderer.settings.view = views[index % views.size()];
        renderer.settings.skip = skips[index / views.size() % skips.size()];
        renderer.settings.upscaler = upscalers[index / (views.size() * skips.size()) % upscalers.size()];
        shot = index / perShot;
    };
    renderer.settings.skip = skips[0];
    renderer.settings.view = views[0];
    renderer.settings.jitter = jitter;
    apply(0);
    renderer.settings.quality = quality;

    // The loading screen, redrawn at each step as the scene loads, with the window kept responsive
    // between steps; closing it quits.
    auto showStep = [&](const std::string& step) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                renderer.Shutdown();
                exit(0);
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (IsIconic(hwnd)) return;
        if (window.resized) {
            window.resized = false;
            renderer.Resize(window.width, window.height);
        }
        renderer.RenderLoadingScreen(step);
    };
    // Sound, but not for a precompile. The music starts now, so it plays through the loading screen.
    Audio audio;
    if (!precompile && !mute) audio.Init();
    if (!appSettings.music.empty()) audio.PlayMusic(appSettings.music, appSettings.musicVolume);

    uint32_t sceneIndex = 0;
    auto running = std::make_unique<RunningScene>(scenes[0]);
    showStep("Loading...");
    renderer.LoadScene(running->world, showStep, precompile);
    if (precompile) {
        // Every scene in turn. Its sun and point light visibility, when none is cached, bakes over frames as on a
        // first run, and is cached once the last one is done (by the time the next scene, or the renderer, replaces it).
        renderer.vsync = false;
        for (size_t i = 0; i < scenes.size(); ++i) {
            if (i > 0) {
                running = std::make_unique<RunningScene>(scenes[i]);
                renderer.LoadScene(running->world, showStep, precompile);
            }
            Camera camera = SceneCamera(running->world);
            while (renderer.BakePending()) {
                renderer.BeginFrame();
                renderer.Render({.camera = &camera});
            }
        }
        renderer.Shutdown();
        return 0;
    }

    // Start at the scene's camera, the first shot, or where --camera x,y,z,yaw,pitch (degrees) says.
    Camera camera = shots.empty() ? SceneCamera(running->world) : shots[0].second;
    if (cameraOverride) {
        camera.position = {cameraArgs[0], cameraArgs[1], cameraArgs[2]};
        camera.yaw = Radians(cameraArgs[3]);
        camera.pitch = Radians(cameraArgs[4]);
    }
    running->Start(renderer, !release);
    audio.Start(running->world, camera);
    InputState previousInput;
    uint32_t frameCount = 0;
    uint32_t scriptedFrame = 0;  // frames drawn by a scripted run (--frames), across its settings
    uint32_t framesSinceLoad = 0;  // for --reload-every
    // When a scripted setting's second frame began: its first waits on loading and compiles.
    std::chrono::steady_clock::time_point settingStart;

    // The mouse starts captured, until Escape releases it, unless the settings start it released.
    window.focused = GetForegroundWindow() == hwnd;
    window.captured = frameLimit == 0 && appSettings.captureMouse;
    ApplyCursor(hwnd, &window);

    LARGE_INTEGER frequency, start, previous;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    previous = start;
    // While the cap is on, frames start at most renderer.maxFps times a second.
    HANDLE frameTimer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);

    // Puts next in place of the running scene, behind the loading screen: the old one's sounds stop and its bodies
    // go, and the camera starts at next's.
    auto load = [&](const Scene& next) {
        audio.StopSounds();
        running = std::make_unique<RunningScene>(next);
        showStep("Loading...");
        renderer.LoadScene(running->world, showStep);
        camera = SceneCamera(running->world);
        running->Start(renderer, !release);
        audio.Start(running->world, camera);
        framesSinceLoad = 0;
        // The time loading took is not the next frame's.
        QueryPerformanceCounter(&previous);
    };

    for (;;) {
        MSG msg;
        bool quit = false;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) quit = true;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (quit) break;

        if (IsIconic(hwnd)) {
            WaitMessage();
            continue;
        }
        if (window.resized) {
            window.resized = false;
            renderer.Resize(window.width, window.height);
        }

        if (renderer.capFps) WaitUntil(frameTimer, previous.QuadPart + frequency.QuadPart / renderer.maxFps, frequency.QuadPart);
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        float dt = (float)(now.QuadPart - previous.QuadPart) / (float)frequency.QuadPart;
        float time = (float)(now.QuadPart - start.QuadPart) / (float)frequency.QuadPart;
        previous = now;
        // A scripted run steps a sixtieth of a second per frame, so every run of it draws the same frames.
        if (frameLimit) {
            dt = 1.0f / 60.0f;
            time = (float)scriptedFrame++ * dt;
        }

        RunningScene& run = *running;
        Scene& world = run.world;
        if (!release && time >= run.nextFileCheck) {
            run.nextFileCheck = time + 0.25f;
            if (!run.watcher.Changed().empty()) {
                try {
                    run.shapesScene.ReloadFiles();
                    run.watcher.Watch(WatchedPaths(run.shapesScene));
                    if (!renderer.Reloading()) run.reloadStart = time;
                    renderer.ReloadShapes(run.shapesScene);
                    printf("Compiling the shapes again\n");
                } catch (const ShapeError& error) {
                    // The shapes from before stay, until the file is fixed.
                    run.reloadError = error.what();
                    fprintf(stderr, "%s\n", run.reloadError.c_str());
                }
            }
        }
        std::string compileError;
        if (std::optional<Scene> reloaded = renderer.FinishReload(compileError)) {
            run.reloadError.clear();
            world.shapes = reloaded->shapes;
            for (uint32_t i = 0; i < world.objects.size(); ++i) {
                Object& object = world.objects[i];
                if (!object.shape) continue;
                object.shape = world.shapes[object.shapeIndex];
                // The values as update has them now, which may have moved on while the shapes compiled.
                run.appliedParams[i] = reloaded->objects[i].params;
            }
            // The spawned Objects as they are now: the reload laid out the slots as they were when it started.
            for (uint32_t i = run.spawns.first; i < run.spawns.first + run.spawns.live.size(); ++i) {
                if (!run.spawns.live[i - run.spawns.first]) continue;
                try {
                    renderer.Spawn(world, i);
                    run.appliedParams[i] = world.objects[i].params;
                } catch (const std::exception& error) {
                    run.reloadError = error.what();
                }
            }
            printf("Shapes compiled in %.1f s\n", time - run.reloadStart);
            if (renderer.Reloading()) run.reloadStart = time;
        } else if (!compileError.empty()) {
            // The shapes from before stay, until the file is fixed.
            run.reloadError = compileError;
            fprintf(stderr, "%s\n", run.reloadError.c_str());
        }

        renderer.BeginFrame();

        if (renderer.Reloading() || !run.reloadError.empty()) {
            ImGui::SetNextWindowPos({10, 10});
            ImGui::Begin("Reload", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
            if (renderer.Reloading()) ImGui::Text("Compiling shapes... %.0f s", time - run.reloadStart);
            if (!run.reloadError.empty()) ImGui::TextColored({1.0f, 0.4f, 0.3f, 1.0f}, "%s", run.reloadError.c_str());
            ImGui::End();
        }

        InputState input = frameLimit ? InputState{} : window.input;  // a scripted run takes no input
        // The mouse turns the camera only while it is captured: released (Escape), the camera keeps its orientation.
        input.looking = window.captured && window.focused;
        if (!input.looking) input.mouseDelta = {};
        if (ImGui::GetIO().WantCaptureKeyboard) memset(input.keyDown, 0, sizeof(input.keyDown));
        // The physics step, with the bodies of the dynamic Objects moving to where update left them and the program's
        // own (Frame::AddCharacter) at the velocities it gave them; then update, which sees where they are now.
        float step = std::min(dt, 1.0f / 20.0f);
        run.physics->MoveBodies(world, step);
        run.physics->Step(step);
        run.physics->ReadBodies(world);
        bool closing = false;
        int32_t nextScene = -1;  // loaded once the frame is drawn
        if (update) {
            Frame frame{dt, time, camera, input, previousInput, world, audio};
            frame.sceneIndex = sceneIndex;
            frame.sceneCount = (uint32_t)scenes.size();
            frame.sceneStarted = run.started;
            frame.scripted = frameLimit != 0;
            frame.spawns = &run.spawns;
            frame.physics = run.physics.get();
            update(frame);
            closing = frame.close;
            nextScene = frame.nextScene;
        }
        run.started = false;
        // The slots update added, and the Objects it spawned and despawned in them, in order. One spawned and despawned
        // again is only hidden.
        SpawnSlots& spawns = run.spawns;
        if (spawns.added > 0) {
            renderer.AddSpawnSlots(spawns.added);
            run.appliedParams.resize(world.objects.size());
            run.appliedColliders.resize(world.objects.size());
            run.shapesScene.objects.resize(world.objects.size(), spawns.placeholder);
            spawns.added = 0;
        }
        for (const SpawnSlots::Change& change : spawns.changes) {
            uint32_t i = change.object;
            if (change.spawned) {
                if (!spawns.live[i - spawns.first]) continue;
                const Object& object = world.objects[i];
                renderer.Spawn(world, i);
                run.appliedParams[i] = object.params;
                run.shapesScene.objects[i] = object;
                run.shapesScene.objects[i].shape = run.shapesScene.shapes[object.shapeIndex];
            } else {
                renderer.HideObject(i);
                run.appliedParams[i] = {};
                run.shapesScene.objects[i] = spawns.placeholder;
            }
        }
        spawns.changes.clear();
        // The colliders and the values of Params that update changed reach the next frame.
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            Object& object = world.objects[i];
            if (object.colliders != run.appliedColliders[i]) {
                run.physics->RebuildBody(world, i);
                run.appliedColliders[i] = object.colliders;
            }
            if (!object.shape || object.params == run.appliedParams[i]) continue;
            try {
                renderer.SetParams(i, object);
            } catch (const ShapeError& error) {
                run.reloadError = error.what();
            }
            run.appliedParams[i] = object.params;
            run.shapesScene.objects[i].params = object.params;
        }
        // The dynamic Objects, where update left them; the rigged ones with each clip sampled at its time. The sounds
        // follow them.
        std::vector<Transform> transforms;
        bool spawned = std::find(spawns.live.begin(), spawns.live.end(), true) != spawns.live.end();
        if (!run.rigged.empty() || !run.moving.empty() || spawned || audio.Enabled()) transforms = world.WorldTransforms();
        if (!run.rigged.empty() || !run.moving.empty() || spawned) {
            for (uint32_t index : run.moving) {
                if (world.objects[index].visible) renderer.PlaceObject(index, transforms[index]);
                else renderer.HideObject(index);
            }
            for (uint32_t i = 0; i < spawns.live.size(); ++i)
                if (spawns.live[i]) renderer.PlaceObject(spawns.first + i, transforms[spawns.first + i]);
            for (uint32_t index : run.rigged) {
                const Object& object = world.objects[index];
                const Rig& rig = *object.rig;
                uint32_t clip = std::min(rig.clip, (uint32_t)rig.asset->clips.size() - 1);
                std::vector<Transform> pose = SamplePose(*rig.asset, clip, rig.time);
                renderer.PoseObject(index, transforms[index], pose);
            }
        }
        camera.yaw += Radians(turn);
        if (orbit) {
            float3 center = {orbitArgs[0], orbitArgs[1], orbitArgs[2]};
            float3 offset = camera.position - center;
            float angle = Radians(orbitArgs[3]) * dt, c = std::cos(angle), s = std::sin(angle);
            camera.position = center + float3{offset.x * c + offset.z * s, offset.y, -offset.x * s + offset.z * c};
            float3 forward = Normalize(center - camera.position);
            camera.yaw = std::atan2(-forward.x, -forward.z);
            camera.pitch = std::asin(forward.y);
        }
        audio.Update(camera, transforms);
        if (renderer.statsWindow && renderer.showColliders) {
            if (transforms.empty()) transforms = world.WorldTransforms();
            DrawColliders(world, transforms, camera);
        }
        previousInput = input;
        window.input.mouseDelta = {};
        window.input.wheel = 0.0f;

        FrameView view;
        view.camera = &camera;
        view.time = time;
        // With --frames and --capture, the last frame of each skip setting is saved; with --capture-frames, every frame.
        if (frameLimit && !framesDir.empty()) {
            char name[32];
            snprintf(name, sizeof(name), "/frame_%05u.bmp", scriptedFrame - 1);
            renderer.CaptureNextFrame(framesDir + name);
        } else if (frameLimit && !captureDir.empty() && frameCount + 1 == frameLimit)
            renderer.CaptureNextFrame(captureDir + "/" + (shots.empty() ? "" : shots[shot].first + "_") + "upscaler" +
                                      std::to_string((int)renderer.settings.upscaler) + "_skip" +
                                      std::to_string(renderer.settings.skip) + "_view" +
                                      std::to_string(renderer.settings.view) + ".bmp");
        renderer.Render(view);

        // With --frames, print the smoothed GPU times of each skip setting for scripted measurements.
        if (frameLimit && ++frameCount == 1) settingStart = std::chrono::steady_clock::now();
        if (frameLimit && frameCount >= frameLimit) {
            printf("Resolution %u x %u, %u frames, upscaler %d, skip %u, view %u\n", window.width, window.height, frameCount,
                   (int)renderer.settings.upscaler, renderer.settings.skip, renderer.settings.view);
            if (frameCount > 1)
                printf("Wall clock %.3f ms per frame\n",
                       std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - settingStart).count() / (frameCount - 1));
            for (const GpuProfiler::Timing& timing : renderer.GpuTimings())
                printf("GPU %*s%s %.3f ms\n", (int)timing.depth * 2, "", timing.name, timing.ms);
            if (++setting == perShot * std::max<size_t>(1, shots.size())) break;
            size_t previousShot = shot;
            apply(setting);
            if (shot != previousShot) camera = shots[shot].second;
            renderer.ResetGpuTimings();
            frameCount = 0;
        }
        if (closing) break;
        // With --reload-every n, the scene loads again every n frames, the descriptors in use printed before each load:
        // a count that grows from one load to the next is a leak.
        if (nextScene >= 0) {
            sceneIndex = (uint32_t)nextScene;
            printf("Switching to scene %u, %u descriptors in use\n", sceneIndex, renderer.DescriptorCount());
            load(scenes[sceneIndex]);
        } else if (reloadEvery && ++framesSinceLoad >= reloadEvery) {
            printf("Reloading the scene, %u descriptors in use\n", renderer.DescriptorCount());
            load(scenes[sceneIndex]);
        }
    }

    window.captured = false;
    ApplyCursor(hwnd, &window);
    if (frameTimer) CloseHandle(frameTimer);
    audio.Shutdown();
    renderer.Shutdown();
    return 0;
}
