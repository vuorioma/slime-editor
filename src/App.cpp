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

// --- The player -----------------------------------------------------------------------------

// The body is an upright capsule 1.8 m tall, and the eyes sit 1.6 m above the floor.
constexpr float kCapsuleRadius = 0.3f;
constexpr float kCapsuleHalfHeight = 0.6f;
constexpr float kEyeOffset = 1.6f - (kCapsuleHalfHeight + kCapsuleRadius);  // above the body's center
// A floor this far below the center, the capsule's bottom plus a little, is underfoot.
constexpr float kFloorReach = kCapsuleHalfHeight + kCapsuleRadius + 0.05f;
constexpr float kRespawnHeight = -20.0f;  // falling below this puts the player back at the start
constexpr float kMouseSensitivity = 0.002f;  // radians per mouse count
constexpr float kMaxPitch = 1.5f;

// Source movement, with the values of Player.cs.
constexpr float kSourceJumpSpeed = 6.0f;
constexpr float kSourceWalkSpeed = 7.0f;
constexpr float kSourceSprintSpeed = 8.5f;
constexpr float kSourceGroundAccel = 14.0f;
constexpr float kSourceGroundDecel = 10.0f;
constexpr float kSourceGroundFriction = 6.0f;
constexpr float kSourceAirCap = 0.85f;
constexpr float kSourceAirAccel = 800.0f;
constexpr float kSourceAirMoveSpeed = 2222500.0f;

// Third person walking, with the values of Player.cs.
constexpr float kWalkSpeed = 5.0f;
constexpr float kWalkAccel = 50.0f;
constexpr float kWalkDecel = 60.0f;
constexpr float kAirControl = 0.3f;
constexpr float kWalkJumpSpeed = 4.5f;
constexpr float kThirdPersonDistance = 3.5f;
constexpr float kAvatarTurnRate = 12.0f;  // the avatar turns toward its walking direction at this rate

enum class PlayerMode { Source, ThirdPerson, FreeFly };

const char* ModeName(PlayerMode mode) {
    switch (mode) {
        case PlayerMode::Source: return "Source";
        case PlayerMode::ThirdPerson: return "Third person";
        case PlayerMode::FreeFly: return "Free fly";
    }
    return "";
}

bool Pressed(const InputState& input, const InputState& previous, uint32_t scanCode) {
    return input.keyDown[scanCode] && !previous.keyDown[scanCode];
}

// +1 while the positive key is held, -1 for the negative one, 0 for neither or both.
float Axis(const InputState& input, uint32_t positive, uint32_t negative) {
    return (input.keyDown[positive] ? 1.0f : 0.0f) - (input.keyDown[negative] ? 1.0f : 0.0f);
}

// The ground plane part of a vector: x and z.
float Dot2(float3 a, float3 b) { return a.x * b.x + a.z * b.z; }
float Length2(float3 v) { return std::sqrt(Dot2(v, v)); }

// Moves the ground part of from toward to by at most step, without passing it.
float3 MoveToward(float3 from, float3 to, float step) {
    float3 delta = {to.x - from.x, 0, to.z - from.z};
    float distance = Length2(delta);
    if (distance <= step) return {to.x, 0, to.z};
    return {from.x + delta.x / distance * step, 0, from.z + delta.z / distance * step};
}

// Turns from one yaw toward another the short way, by the fraction t.
float LerpAngle(float from, float to, float t) { return from + std::remainder(to - from, 2 * kPi) * t; }

// The player: a capsule body that the scene's floors hold up. F1 is Source movement, first person and the default;
// F2 is third person, walking with the capsule drawn as an avatar; F3 is free fly, where the camera flies on its own
// and the body stays where it was. Source movement and the third person walk are ported from Player.cs.
class Player {
public:
    // avatarObject is the dynamic Object of the scene that draws the body in third person.
    Player(uint32_t avatarObject, PhysicsWorld& physics, const Camera& camera, PlayerMode mode)
        : m_avatarObject(avatarObject), m_physics(physics),
          m_spawn(camera.position - float3{0, kEyeOffset, 0}),
          m_body(physics.AddUprightCapsule(m_spawn, kCapsuleRadius, kCapsuleHalfHeight)), m_mode(mode), m_bodyYaw(camera.yaw) {}

    PlayerMode Mode() const { return m_mode; }

    // The mode keys, the look and the body's velocity for this frame. The physics step follows in RunApp.
    void Control(Camera& camera, const InputState& input, const InputState& previous, float dt) {
        if (Pressed(input, previous, ScanCode::F1)) SetMode(PlayerMode::Source, camera);
        if (Pressed(input, previous, ScanCode::F2)) SetMode(PlayerMode::ThirdPerson, camera);
        if (Pressed(input, previous, ScanCode::F3)) SetMode(PlayerMode::FreeFly, camera);
        if (m_mode == PlayerMode::FreeFly) return;

        // The mouse always looks around here, as the mouse is captured in Player.cs.
        camera.yaw -= input.mouseDelta.x * kMouseSensitivity;
        camera.pitch = std::clamp(camera.pitch - input.mouseDelta.y * kMouseSensitivity, -kMaxPitch, kMaxPitch);
        if (m_physics.Position(m_body).y < kRespawnHeight) m_physics.Teleport(m_body, m_spawn);

        // Walk along the flat directions the camera faces, so looking up does not make the player fly.
        float3 forward = {-std::sin(camera.yaw), 0, -std::cos(camera.yaw)};
        float3 right = {std::cos(camera.yaw), 0, -std::sin(camera.yaw)};
        float3 wish = forward * Axis(input, ScanCode::W, ScanCode::S) + right * Axis(input, ScanCode::D, ScanCode::A);
        wish.y = 0;
        if (Length2(wish) > 0) wish = wish * (1.0f / Length2(wish));

        bool onFloor = IsOnFloor();
        bool jump = input.keyDown[ScanCode::Space];
        float3 velocity = m_physics.Velocity(m_body);
        if (m_mode == PlayerMode::Source) {
            SourceMove(velocity, wish, onFloor, jump, input.keyDown[ScanCode::LeftShift], dt);
        } else {
            WalkMove(velocity, wish, onFloor, jump, dt);
            if (Length2(velocity) > 0.5f) m_bodyYaw = LerpAngle(m_bodyYaw, std::atan2(-velocity.x, -velocity.z), 1 - std::exp(-kAvatarTurnRate * dt));
        }
        m_physics.SetVelocity(m_body, velocity);
    }

    // Places the camera and the avatar, after the physics step.
    void Follow(Camera& camera, Renderer& renderer) {
        float3 body = m_physics.Position(m_body);
        float3 eyes = body + float3{0, kEyeOffset, 0};
        Transform avatar;
        if (m_mode == PlayerMode::ThirdPerson) {
            // Behind the eyes, pulled in to just short of anything solid in between.
            float3 back = -camera.Forward();
            std::optional<float> hit = m_physics.Raycast(eyes, back, kThirdPersonDistance, m_body);
            camera.position = eyes + back * (hit ? std::max(*hit - 0.2f, 0.0f) : kThirdPersonDistance);
            avatar = Transform{body, AxisAngle({0, 1, 0}, m_bodyYaw), 1.0f};
            renderer.PlaceObject(m_avatarObject, avatar);
        } else {
            if (m_mode == PlayerMode::Source) camera.position = eyes;
            renderer.HideObject(m_avatarObject);
        }
    }

private:
    void SetMode(PlayerMode mode, const Camera& camera) {
        if (mode != PlayerMode::FreeFly && m_mode == PlayerMode::FreeFly) {
            // Back to the body: it starts where the camera is, and the camera keeps its look.
            m_physics.Teleport(m_body, camera.position - float3{0, kEyeOffset, 0});
            m_bodyYaw = camera.yaw;
        }
        m_mode = mode;
    }

    bool IsOnFloor() const { return m_physics.Raycast(m_physics.Position(m_body), {0, -1, 0}, kFloorReach, m_body).has_value(); }

    // Source movement: friction and acceleration on the floor, strafing in the air. Holding Space hops again on every
    // landing, and sprinting is faster on the ground.
    static void SourceMove(float3& velocity, float3 wish, bool onFloor, bool jump, bool sprint, float dt) {
        if (!onFloor) {
            SourceAir(velocity, wish, dt);
            return;
        }
        if (jump) velocity.y = kSourceJumpSpeed;
        SourceGround(velocity, wish, sprint ? kSourceSprintSpeed : kSourceWalkSpeed, dt);
    }

    static void SourceGround(float3& velocity, float3 wish, float speed, float dt) {
        float addSpeed = speed - Dot2(velocity, wish);
        if (addSpeed > 0) {
            float accel = std::min(kSourceGroundAccel * dt * speed, addSpeed);
            velocity.x += accel * wish.x;
            velocity.z += accel * wish.z;
        }
        float length = Length2(velocity);
        float drop = std::max(length, kSourceGroundDecel) * kSourceGroundFriction * dt;
        float scale = length > 0 ? std::max(length - drop, 0.0f) / length : 0.0f;
        velocity.x *= scale;
        velocity.z *= scale;
    }

    // The speed along the wish direction is capped, not the total, so turning while strafing keeps adding speed.
    static void SourceAir(float3& velocity, float3 wish, float dt) {
        float wishSpeed = std::min(kSourceAirMoveSpeed * Length2(wish), kSourceAirCap);
        float addSpeed = wishSpeed - Dot2(velocity, wish);
        if (addSpeed > 0) {
            float accel = std::min(kSourceAirAccel * kSourceAirMoveSpeed * dt, addSpeed);
            velocity.x += accel * wish.x;
            velocity.z += accel * wish.z;
        }
    }

    static void WalkMove(float3& velocity, float3 wish, bool onFloor, bool jump, float dt) {
        if (onFloor && jump) velocity.y = kWalkJumpSpeed;
        float3 target = wish * kWalkSpeed;
        bool speedingUp = Length2(wish) > 0 && Dot2(velocity, target) >= 0;
        float rate = (speedingUp ? kWalkAccel : kWalkDecel) * (onFloor ? 1.0f : kAirControl);
        float3 ground = MoveToward(velocity, target, rate * dt);
        velocity.x = ground.x;
        velocity.z = ground.z;
    }

    uint32_t m_avatarObject;
    PhysicsWorld& m_physics;
    float3 m_spawn;
    uint32_t m_body;
    PlayerMode m_mode;
    float m_bodyYaw;
};

}  // namespace

int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& appSettings, const UpdateFunction& update) {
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
    renderer.Init(hwnd, window.width, window.height, debugLayer);
    renderer.vsync = vsync;
    // A scripted run draws as fast as it can.
    renderer.capFps = maxFps != 0 && frameLimit == 0;
    if (maxFps) renderer.maxFps = maxFps;
    renderer.statsWindow = !release;
    if (views.empty() || release) views = {kViewLit};
    if (skips.empty()) skips = {RenderSettings().skip};
    if (upscalers.empty()) upscalers = {RenderSettings().upscaler};
    size_t setting = 0;  // index into upscalers x skips x views
    auto apply = [&](size_t index) {
        renderer.settings.view = views[index % views.size()];
        renderer.settings.skip = skips[index / views.size() % skips.size()];
        renderer.settings.upscaler = upscalers[index / (views.size() * skips.size())];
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
    // The scene plus the player's avatar: a dynamic capsule, placed every frame.
    Scene world = scene;
    uint32_t avatarMaterial = world.AddMaterial({.name = "Avatar", .baseColor = {0.9f, 0.45f, 0.15f}, .roughness = 0.5f});
    Object avatar("Avatar", Primitives::Capsule(kCapsuleRadius, 2 * (kCapsuleHalfHeight + kCapsuleRadius)), {avatarMaterial});
    avatar.dynamic = true;
    uint32_t avatarObject = world.Add(avatar);
    // The Objects that update spawns go after it, far below the scene while their slots are empty.
    SpawnSlots spawns;
    spawns.placeholder.name = "Spawn slot";
    spawns.placeholder.dynamic = true;
    spawns.placeholder.local.position = {0, -1e5f, 0};
    spawns.first = (uint32_t)world.objects.size();

    // Sound, but not for a precompile. The music starts now, so it plays through the loading screen.
    Audio audio;
    if (!precompile && !mute) audio.Init();
    if (!appSettings.music.empty()) audio.PlayMusic(appSettings.music, appSettings.musicVolume);

    showStep("Loading...");
    renderer.LoadScene(world, showStep, precompile);
    spawns.layouts = &renderer.ShapeLayouts();
    if (precompile) {
        // The sun and point light visibility, when none is cached, bakes over frames as on a first run, and is
        // cached once the last one is done (by the time the renderer is destroyed).
        renderer.vsync = false;
        Camera camera = SceneCamera(world);
        while (renderer.BakePending()) {
            renderer.BeginFrame();
            renderer.Render({.camera = &camera});
        }
        renderer.Shutdown();
        return 0;
    }

    // Start at the scene's camera, or where --camera x,y,z,yaw,pitch (degrees) says.
    Camera camera = SceneCamera(world);
    if (cameraOverride) {
        camera.position = {cameraArgs[0], cameraArgs[1], cameraArgs[2]};
        camera.yaw = Radians(cameraArgs[3]);
        camera.pitch = Radians(cameraArgs[4]);
    }
    // The player starts where the camera does, standing on the scene's floors.
    PhysicsWorld physics(world);
    // A scripted run flies, so its camera stays where it was put.
    Player player(avatarObject, physics, camera, frameLimit ? PlayerMode::FreeFly : PlayerMode::Source);
    FreeFlyController controller;
    audio.Start(world, camera);
    InputState previousInput;
    std::vector<uint32_t> rigged;  // the Objects posed every frame
    std::vector<uint32_t> moving;  // and the other dynamic ones, placed every frame where update left them
    for (uint32_t i = 0; i < world.objects.size(); ++i) {
        const Object& object = world.objects[i];
        if (!object.shape || !object.visible || !object.dynamic || i == avatarObject) continue;
        (object.rig ? rigged : moving).push_back(i);
    }
    uint32_t frameCount = 0;
    uint32_t scriptedFrame = 0;  // frames drawn by a scripted run (--frames), across its settings
    // When a scripted setting's second frame began: its first waits on loading and compiles.
    std::chrono::steady_clock::time_point settingStart;

    // The shape files, and the files they import, are watched while the program runs, unless it is a release run.
    // When one changes they are read again into shapesScene, the scene with the latest files asked for, and compile
    // in the background while the frames draw the shapes from before.
    auto watched = [](const Scene& of) {
        std::vector<std::string> paths;
        for (const ShapeModule& module : of.ShapeModules()) paths.push_back(module.path);
        return paths;
    };
    FileWatcher watcher;
    if (!release) watcher.Watch(watched(world));
    Scene shapesScene = world;
    float nextFileCheck = 0.0f;
    float reloadStart = 0.0f;
    std::string reloadError;
    // Per Object, the values of its shape's Params that the renderer has, and the colliders its body is made of.
    std::vector<ShapeParams> appliedParams(world.objects.size());
    std::vector<std::vector<Collider>> appliedColliders(world.objects.size());
    for (uint32_t i = 0; i < world.objects.size(); ++i) {
        if (world.objects[i].shape) appliedParams[i] = world.objects[i].params;
        appliedColliders[i] = world.objects[i].colliders;
    }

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

        if (!release && time >= nextFileCheck) {
            nextFileCheck = time + 0.25f;
            if (!watcher.Changed().empty()) {
                try {
                    shapesScene.ReloadFiles();
                    watcher.Watch(watched(shapesScene));
                    if (!renderer.Reloading()) reloadStart = time;
                    renderer.ReloadShapes(shapesScene);
                    printf("Compiling the shapes again\n");
                } catch (const ShapeError& error) {
                    // The shapes from before stay, until the file is fixed.
                    reloadError = error.what();
                    fprintf(stderr, "%s\n", reloadError.c_str());
                }
            }
        }
        std::string compileError;
        if (std::optional<Scene> reloaded = renderer.FinishReload(compileError)) {
            reloadError.clear();
            world.shapes = reloaded->shapes;
            for (uint32_t i = 0; i < world.objects.size(); ++i) {
                Object& object = world.objects[i];
                if (!object.shape) continue;
                object.shape = world.shapes[object.shapeIndex];
                // The values as update has them now, which may have moved on while the shapes compiled.
                appliedParams[i] = reloaded->objects[i].params;
            }
            // The spawned Objects as they are now: the reload laid out the slots as they were when it started.
            for (uint32_t i = spawns.first; i < spawns.first + spawns.live.size(); ++i) {
                if (!spawns.live[i - spawns.first]) continue;
                try {
                    renderer.Spawn(world, i);
                    appliedParams[i] = world.objects[i].params;
                } catch (const std::exception& error) {
                    reloadError = error.what();
                }
            }
            printf("Shapes compiled in %.1f s\n", time - reloadStart);
            if (renderer.Reloading()) reloadStart = time;
        } else if (!compileError.empty()) {
            // The shapes from before stay, until the file is fixed.
            reloadError = compileError;
            fprintf(stderr, "%s\n", reloadError.c_str());
        }

        renderer.BeginFrame();

        if (renderer.Reloading() || !reloadError.empty()) {
            ImGui::SetNextWindowPos({10, 10});
            ImGui::Begin("Reload", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
            if (renderer.Reloading()) ImGui::Text("Compiling shapes... %.0f s", time - reloadStart);
            if (!reloadError.empty()) ImGui::TextColored({1.0f, 0.4f, 0.3f, 1.0f}, "%s", reloadError.c_str());
            ImGui::End();
        }

        InputState input = frameLimit ? InputState{} : window.input;  // a scripted run takes no input
        // The mouse turns the camera only while it is captured: released (Escape), the camera keeps its orientation.
        input.looking = window.captured && window.focused;
        if (!input.looking) input.mouseDelta = {};
        if (ImGui::GetIO().WantCaptureKeyboard) memset(input.keyDown, 0, sizeof(input.keyDown));
        player.Control(camera, input, previousInput, dt);
        if (player.Mode() == PlayerMode::FreeFly) controller.Update(camera, input, dt);
        // The physics step, with the kinematic Objects' bodies moving to where update left them, and the placement of
        // the camera and avatar, in every example.
        float step = std::min(dt, 1.0f / 20.0f);
        physics.MoveBodies(world, step);
        physics.Step(step);
        physics.ReadBodies(world);
        player.Follow(camera, renderer);
        bool closing = false;
        if (update) {
            Frame frame{dt, time, camera, input, previousInput, world, audio};
            frame.spawns = &spawns;
            update(frame);
            closing = frame.close;
        }
        // The slots update added, and the Objects it spawned and despawned in them, in order. One spawned and despawned
        // again is only hidden.
        if (spawns.added > 0) {
            renderer.AddSpawnSlots(spawns.added);
            appliedParams.resize(world.objects.size());
            appliedColliders.resize(world.objects.size());
            shapesScene.objects.resize(world.objects.size(), spawns.placeholder);
            spawns.added = 0;
        }
        for (const SpawnSlots::Change& change : spawns.changes) {
            uint32_t i = change.object;
            if (change.spawned) {
                if (!spawns.live[i - spawns.first]) continue;
                const Object& object = world.objects[i];
                renderer.Spawn(world, i);
                appliedParams[i] = object.params;
                shapesScene.objects[i] = object;
                shapesScene.objects[i].shape = shapesScene.shapes[object.shapeIndex];
            } else {
                renderer.HideObject(i);
                appliedParams[i] = {};
                shapesScene.objects[i] = spawns.placeholder;
            }
        }
        spawns.changes.clear();
        // The colliders and the values of Params that update changed reach the next frame.
        for (uint32_t i = 0; i < world.objects.size(); ++i) {
            Object& object = world.objects[i];
            if (object.colliders != appliedColliders[i]) {
                physics.RebuildBody(world, i);
                appliedColliders[i] = object.colliders;
            }
            if (!object.shape || object.params == appliedParams[i]) continue;
            try {
                renderer.SetParams(i, object);
            } catch (const ShapeError& error) {
                reloadError = error.what();
            }
            appliedParams[i] = object.params;
            shapesScene.objects[i].params = object.params;
        }
        // The dynamic Objects, where update left them; the rigged ones with each clip sampled at its time. The sounds
        // follow them.
        std::vector<Transform> transforms;
        bool spawned = std::find(spawns.live.begin(), spawns.live.end(), true) != spawns.live.end();
        if (!rigged.empty() || !moving.empty() || spawned || audio.Enabled()) transforms = world.WorldTransforms();
        if (!rigged.empty() || !moving.empty() || spawned) {
            for (uint32_t index : moving) renderer.PlaceObject(index, transforms[index]);
            for (uint32_t i = 0; i < spawns.live.size(); ++i)
                if (spawns.live[i]) renderer.PlaceObject(spawns.first + i, transforms[spawns.first + i]);
            for (uint32_t index : rigged) {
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
            renderer.CaptureNextFrame(captureDir + "/upscaler" + std::to_string((int)renderer.settings.upscaler) + "_skip" +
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
            if (++setting == upscalers.size() * skips.size() * views.size()) break;
            apply(setting);
            renderer.ResetGpuTimings();
            frameCount = 0;
        }
        if (closing) break;
    }

    window.captured = false;
    ApplyCursor(hwnd, &window);
    if (frameTimer) CloseHandle(frameTimer);
    audio.Shutdown();
    renderer.Shutdown();
    return 0;
}
