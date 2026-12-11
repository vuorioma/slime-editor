#include "Engine.h"
#include "Renderer.h"
#include "core/FileWatcher.h"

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
#include <utility>

namespace {

// A run with no one watching (--precompile, run by packaging): errors are printed and not shown in a dialog.
bool g_unattended = false;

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

namespace {

struct WindowState {
    uint32_t width = 0;
    uint32_t height = 0;
    bool resized = false;
    InputState input;
    bool captured = false;    // Escape toggles it: the mouse is hidden and held in the window
    bool focused = false;
    bool cursorHeld = false;  // what the cursor is doing now, see ApplyCursor
    bool confirmClose = false;    // AppSettings::confirmClose: the close button asks update instead of closing
    bool closeRequested = false;  // the close button was pressed since the last frame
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
    case WM_CLOSE:
        if (state && state->confirmClose) {
            state->closeRequested = true;
            return 0;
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

// The shape files of a scene and the files they import: a Slime shape's .slime file.
// The shape files and what they import, the material files the slots use, and the materials/ folders a new material
// file may appear in (a folder's time changes when a file is added to it).
std::vector<std::string> WatchedPaths(const Scene& scene) {
    std::vector<std::string> paths;
    for (const ShapeModule& module : scene.ShapeModules()) paths.push_back(module.path);
    for (std::string& path : scene.MaterialPaths()) paths.push_back(std::move(path));
    return paths;
}

// A scene as RunApp runs it: the program's scene and what the frame loop keeps of it from one frame to the next. Each
// load of the scene has its own.
struct RunningScene {
    explicit RunningScene(const Scene& scene) : world(scene) {}

    // Once the renderer has loaded world: the Objects placed every frame, and the shape files watched unless watch is
    // off.
    void Start(bool watch) {
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            const Object& object = world.objects[i];
            if (!object.shape || !object.visible || !object.dynamic) continue;
            (object.rig ? rigged : moving).push_back(i);
        }
        if (watch) watcher.Watch(WatchedPaths(world));
        shapesScene = world;
        appliedLights = world.lights;
        appliedParams.resize(world.objects.size());
        appliedSlotParams.resize(world.objects.size());
        for (uint32_t i = 0; i < world.objects.size(); ++i)
            if (world.objects[i].shape) {
                appliedParams[i] = world.objects[i].params;
                appliedSlotParams[i] = world.objects[i].slotParams;
            }
    }

    Scene world;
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
    // Per Object, the values of its shape's Params and of its slots' materials' that the renderer has; and the lights
    // it has.
    std::vector<ShapeParams> appliedParams;
    std::vector<std::map<std::string, ShapeParams, std::less<>>> appliedSlotParams;
    std::vector<Light> appliedLights;
};

}  // namespace

int AppOptionValues(const char* arg) {
    // RunApp's options, as its loop reads them.
    static const char* const kFlags[] = {"--debug", "--release", "--dev", "--precompile", "--hidden", "--vsync", "--no-vsync", "--jitter"};
    static const char* const kValued[] = {"--max-fps",      "--size",     "--frames",  "--view",    "--skip", "--capture", "--capture-frames",
                                          "--reload-every", "--upscaler", "--quality", "--normals", "--turn", "--orbit",   "--camera"};
    auto is = [&](const char* name) { return strcmp(arg, name) == 0; };
    if (std::any_of(std::begin(kFlags), std::end(kFlags), is)) return 0;
    if (std::any_of(std::begin(kValued), std::end(kValued), is)) return 1;
    return -1;
}

int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& appSettings, const UpdateFunction& update) {
    // What the program prints shows as it happens, also when a script reads it through a pipe.
    setvbuf(stdout, nullptr, _IONBF, 0);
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
    std::vector<uint32_t> views = {appSettings.view};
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
    bool hidden = false;  // --hidden: the window is never shown, for a scripted run with no screen
    uint32_t reloadEvery = 0;  // --reload-every n: frames between loads of the scene, 0 for none
    // A release run, the default in a package, has no tools: no shape file watching, no stats window and no debug
    // views. --dev turns them on in a package, --release off in the build.
    bool release = Packaged();
    // Every option here is in AppOptionValues too.
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--debug") == 0) debugLayer = true;
        else if (strcmp(argv[i], "--release") == 0) release = true;
        else if (strcmp(argv[i], "--dev") == 0) release = false;
        else if (strcmp(argv[i], "--precompile") == 0) precompile = g_unattended = true;
        else if (strcmp(argv[i], "--hidden") == 0) hidden = true;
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
    window.confirmClose = appSettings.confirmClose;
    // A precompile needs a swap chain like any run, but its window stays hidden; so does any run with --hidden.
    HWND hwnd = CreateAppWindow(appSettings.title, width, height, &window, !precompile && !hidden);

    Renderer renderer;
    // A dev run compiles the march shaders in a fraction of the time with tetrahedral normals; a release run has the
    // analytic gradient's cleaner ones.
    renderer.settings.normals = normals >= 0 ? (uint32_t)normals : release ? kNormalsAnalytic : kNormalsTetrahedral;
    renderer.settings.maxSteps = appSettings.maxSteps;
    renderer.settings.maxDistance = appSettings.maxDistance;
    renderer.settings.hitEpsilon = appSettings.hitEpsilon;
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
    renderer.statsWindow = !release && appSettings.stats;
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
    auto running = std::make_unique<RunningScene>(scene);
    showStep("Loading...");
    renderer.LoadScene(running->world, showStep, precompile);
    if (precompile) {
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
    running->Start(!release);
    InputState previousInput;
    uint32_t frameCount = 0;
    uint32_t scriptedFrame = 0;  // frames drawn by a scripted run (--frames), across its settings
    uint32_t framesSinceLoad = 0;  // for --reload-every
    uint32_t sceneVersion = 0;     // Frame::sceneVersion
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

    // Loads the scene again, behind the loading screen, and the camera starts at its first.
    auto load = [&]() {
        running = std::make_unique<RunningScene>(scene);
        showStep("Loading...");
        renderer.LoadScene(running->world, showStep);
        camera = SceneCamera(running->world);
        running->Start(!release);
        framesSinceLoad = 0;
        // The time loading took is not the next frame's.
        QueryPerformanceCounter(&previous);
    };

    float4 viewport = {};  // Frame::viewport, as update last left it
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

        // Changed shape files, and a reload that finished: either may put another scene in place of the running one.
        {
            RunningScene& run = *running;
            if (!release && appSettings.watchFiles && time >= run.nextFileCheck) {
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
            bool rebuilt = false;
            if (std::optional<Scene> reloaded = renderer.FinishReload(compileError, &rebuilt)) {
                ++sceneVersion;
                if (rebuilt) {
                    // Another scene (Frame::Rebuild): it runs from here, as it was asked for.
                    float reloadStart = run.reloadStart;
                    running = std::make_unique<RunningScene>(*reloaded);
                    running->Start(!release && appSettings.watchFiles);
                    running->reloadStart = reloadStart;
                } else {
                    Scene& world = run.world;
                    world.shapes = reloaded->shapes;
                    for (uint32_t i = 0; i < world.objects.size(); ++i) {
                        Object& object = world.objects[i];
                        // Its name too: a scene asked for anew (Frame::Rebuild) may name the same Objects otherwise.
                        object.name = reloaded->objects[i].name;
                        if (!object.shape) continue;
                        object.shapeIndex = reloaded->objects[i].shapeIndex;
                        object.shape = world.shapes[object.shapeIndex];
                        object.materials = reloaded->objects[i].materials;
                        // The values as update has them now, which may have moved on while the shapes compiled.
                        run.appliedParams[i] = reloaded->objects[i].params;
                        run.appliedSlotParams[i] = reloaded->objects[i].slotParams;
                    }
                    run.shapesScene = *reloaded;
                }
                RunningScene& landed = *running;
                landed.reloadError.clear();
                printf("Shapes compiled in %.1f s\n", time - landed.reloadStart);
                if (renderer.Reloading()) landed.reloadStart = time;
            } else if (!compileError.empty()) {
                // The shapes from before stay, until the file is fixed.
                run.reloadError = compileError;
                fprintf(stderr, "%s\n", run.reloadError.c_str());
            }
        }

        RunningScene& run = *running;
        Scene& world = run.world;
        renderer.BeginFrame();
        // A scripted run keeps its resolution, so that every run of it draws the same frames.
        if (!frameLimit) renderer.AdaptResolution(dt);

        if (appSettings.showCompiles && (renderer.Reloading() || !run.reloadError.empty())) {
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
        // F1 shows and hides the stats window, with its GPU times, render settings and debug views.
        if (!release && input.keyDown[ScanCode::F1] && !previousInput.keyDown[ScanCode::F1]) renderer.statsWindow = !renderer.statsWindow;
        bool closing = false;
        std::optional<Scene> rebuild;
        std::string capture;
        if (update) {
            Frame frame{dt, time, camera, input, previousInput, world};
            frame.scripted = frameLimit != 0;
            frame.view = renderer.settings.view;
            frame.sceneVersion = sceneVersion;
            frame.compiling = renderer.Reloading();
            frame.compileError = run.reloadError;
            frame.bounds.reserve(world.objects.size());
            for (uint32_t i = 0; i < world.objects.size(); ++i) frame.bounds.push_back(renderer.WorldBounds(i));
            frame.picked = renderer.Picked();
            frame.closeRequested = std::exchange(window.closeRequested, false);
            frame.viewport = viewport;
            update(frame);
            if (frame.viewport.x != viewport.x || frame.viewport.y != viewport.y || frame.viewport.z != viewport.z || frame.viewport.w != viewport.w) {
                viewport = frame.viewport;
                renderer.SetView((uint32_t)std::max(viewport.x, 0.0f), (uint32_t)std::max(viewport.y, 0.0f), (uint32_t)std::max(viewport.z, 0.0f),
                                 (uint32_t)std::max(viewport.w, 0.0f));
            }
            closing = frame.close;
            renderer.settings.view = frame.view;
            rebuild = std::move(frame.rebuild);
            capture = std::move(frame.capture);
            if (frame.pick) renderer.Pick(frame.pick->x, frame.pick->y);
        }
        if (rebuild) {
            try {
                if (!renderer.Reloading()) run.reloadStart = time;
                renderer.ReloadShapes(*rebuild);
            } catch (const ShapeError& error) {
                run.reloadError = error.what();
            }
        }
        // The values of Params that update changed reach the next frame.
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            Object& object = world.objects[i];
            if (!object.shape || (object.params == run.appliedParams[i] && object.slotParams == run.appliedSlotParams[i])) continue;
            try {
                renderer.SetParams(i, object);
            } catch (const ShapeError& error) {
                run.reloadError = error.what();
            }
            run.appliedParams[i] = object.params;
            run.appliedSlotParams[i] = object.slotParams;
            run.shapesScene.objects[i].params = object.params;
            run.shapesScene.objects[i].slotParams = object.slotParams;
        }
        // The lights as update left them, in place when there are as many of each kind as the renderer has; else they
        // wait for the scene a Rebuild makes with them.
        if (world.lights != run.appliedLights && renderer.UpdateLights(world.lights)) {
            run.appliedLights = world.lights;
            run.shapesScene.lights = world.lights;
        }
        // The dynamic Objects, where update left them; the rigged ones with each clip sampled at its time.
        if (!run.rigged.empty() || !run.moving.empty()) {
            std::vector<Transform> transforms = world.WorldTransforms();
            for (uint32_t index : run.moving) {
                if (world.objects[index].visible) renderer.PlaceObject(index, transforms[index]);
                else renderer.HideObject(index);
            }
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
        previousInput = input;
        window.input.mouseDelta = {};
        window.input.wheel = 0.0f;

        FrameView view;
        view.camera = &camera;
        view.time = time;
        // A frame update asked to save; with --frames and --capture, the last frame of each skip setting is saved; with
        // --capture-frames, every frame.
        if (!capture.empty()) {
            renderer.CaptureNextFrame(capture);
        } else if (frameLimit && !framesDir.empty()) {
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
        if (reloadEvery && ++framesSinceLoad >= reloadEvery) {
            printf("Reloading the scene, %u descriptors in use\n", renderer.DescriptorCount());
            load();
        }
    }

    window.captured = false;
    ApplyCursor(hwnd, &window);
    // Gone at once: what follows can wait seconds on a shape compile still running.
    ShowWindow(hwnd, SW_HIDE);
    if (frameTimer) CloseHandle(frameTimer);
    renderer.Shutdown();
    return 0;
}
