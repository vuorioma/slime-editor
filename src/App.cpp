#include "Engine.h"
#include "Renderer.h"

#include <imgui.h>

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

void Fatal(const char* fmt, ...) {
    char message[2048];
    va_list args;
    va_start(args, fmt);
    vsnprintf(message, sizeof(message), fmt, args);
    va_end(args);
    fprintf(stderr, "FATAL: %s\n", message);
    MessageBoxA(nullptr, message, "sdf_engine", MB_ICONERROR);
    exit(1);
}

namespace {

struct WindowState {
    uint32_t width = 0;
    uint32_t height = 0;
    bool resized = false;
    InputState input;
};

// The window exists before the renderer (and ImGui) does.
bool GuiWantsMouse() { return ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse; }

void SetMouseLook(HWND hwnd, WindowState* state, bool looking) {
    if (state->input.looking == looking || !ImGui::GetCurrentContext()) return;
    state->input.looking = looking;
    ImGuiIO& io = ImGui::GetIO();
    if (looking) {
        // Pin the hidden cursor where it is; raw input keeps delivering motion.
        SetCapture(hwnd);
        POINT cursor;
        GetCursorPos(&cursor);
        RECT clip = {cursor.x, cursor.y, cursor.x + 1, cursor.y + 1};
        ClipCursor(&clip);
        ShowCursor(FALSE);
        io.ConfigFlags |= ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange;
    } else {
        ReleaseCapture();
        ClipCursor(nullptr);
        ShowCursor(TRUE);
        io.ConfigFlags &= ~(ImGuiConfigFlags_NoMouse | ImGuiConfigFlags_NoMouseCursorChange);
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
            DestroyWindow(hwnd);
            return 0;
        }
        uint32_t scanCode = ((lparam >> 16) & 0xFF) | ((lparam & (1 << 24)) ? 0x100 : 0);
        if (state) state->input.keyDown[scanCode] = msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN;
        break;
    }
    case WM_RBUTTONDOWN:
        if (state && !GuiWantsMouse()) SetMouseLook(hwnd, state, true);
        return 0;
    case WM_RBUTTONUP:
        if (state) SetMouseLook(hwnd, state, false);
        return 0;
    case WM_MOUSEWHEEL:
        if (state && !GuiWantsMouse()) state->input.wheel += (float)GET_WHEEL_DELTA_WPARAM(wparam) / WHEEL_DELTA;
        return 0;
    case WM_KILLFOCUS:
        if (state) {
            SetMouseLook(hwnd, state, false);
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

HWND CreateAppWindow(const std::string& title, uint32_t width, uint32_t height, WindowState* state) {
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

    ShowWindow(hwnd, SW_SHOW);
    return hwnd;
}

void DrawCameraWindow(const Camera& camera, const FreeFlyController& controller) {
    // Pinned to the bottom left corner, also when the window resizes.
    ImGui::SetNextWindowPos({10, ImGui::GetIO().DisplaySize.y - 10}, ImGuiCond_Always, {0, 1});
    ImGui::SetNextWindowBgAlpha(0.7f);
    ImGui::Begin("Camera", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove);
    ImGui::Text("Position  %.2f %.2f %.2f", camera.position.x, camera.position.y, camera.position.z);
    ImGui::Text("Yaw %.1f  Pitch %.1f", camera.yaw * 180.0f / kPi, camera.pitch * 180.0f / kPi);
    ImGui::Text("Speed %.2f m/s", controller.speed);
    ImGui::TextDisabled("RMB look, WASD move, Q/E down/up");
    ImGui::TextDisabled("Shift fast, Ctrl slow, wheel speed");
    ImGui::End();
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

// Starts at the scene's camera Object, if it has one.
Camera SceneCamera(const Scene& scene) {
    Camera camera;
    std::vector<Transform> world = scene.WorldTransforms();
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        if (!scene.objects[i].camera) continue;
        float3 forward = Rotate(world[i].rotation, {0, 0, -1});
        camera.position = world[i].position;
        camera.yaw = std::atan2(-forward.x, -forward.z);
        camera.pitch = std::asin(forward.y);
        camera.fovY = scene.objects[i].camera->fovY;
        camera.nearZ = scene.objects[i].camera->nearZ;
        break;
    }
    return camera;
}

}  // namespace

int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& appSettings, const UpdateFunction& update) {
    bool debugLayer = false;
#ifdef _DEBUG
    debugLayer = true;
#endif
    bool vsync = appSettings.vsync;
    uint32_t width = appSettings.width, height = appSettings.height;
    uint32_t frameLimit = 0;  // 0: run until closed
    // With --frames, every upscaler with every skip setting (kSkip* flags) and every view in turn, each for that many
    // frames; with --capture, the last frame of each is saved there.
    std::vector<uint32_t> views = {kViewLit};
    std::vector<uint32_t> skips = {RenderSettings().skip};
    std::string captureDir;
    bool jitter = false;
    std::vector<UpscalerChoice> upscalers = {RenderSettings().upscaler};
    UpscalerQuality quality = RenderSettings().quality;
    uint32_t normals = RenderSettings().normals;
    float turn = 0.0f;  // degrees of yaw per frame, so scripted runs have motion
    float cameraArgs[5] = {};
    bool cameraOverride = false;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--debug") == 0) debugLayer = true;
        else if (strcmp(argv[i], "--vsync") == 0) vsync = true;
        else if (strcmp(argv[i], "--no-vsync") == 0) vsync = false;
        else if (strcmp(argv[i], "--size") == 0 && i + 1 < argc) sscanf_s(argv[++i], "%ux%u", &width, &height);        else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) frameLimit = (uint32_t)atoi(argv[++i]);
        else if (strcmp(argv[i], "--view") == 0 && i + 1 < argc) views = ParseList(argv[++i]);
        else if (strcmp(argv[i], "--skip") == 0 && i + 1 < argc) skips = ParseList(argv[++i]);
        else if (strcmp(argv[i], "--capture") == 0 && i + 1 < argc) captureDir = argv[++i];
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
            normals = strcmp(argv[++i], "tetrahedral") == 0 ? kNormalsTetrahedral : kNormalsAnalytic;
        else if (strcmp(argv[i], "--turn") == 0 && i + 1 < argc) turn = (float)atof(argv[++i]);
        else if (strcmp(argv[i], "--camera") == 0 && i + 1 < argc)
            cameraOverride = sscanf_s(argv[++i], "%f,%f,%f,%f,%f", &cameraArgs[0], &cameraArgs[1], &cameraArgs[2], &cameraArgs[3], &cameraArgs[4]) == 5;
    }

    WindowState window;
    HWND hwnd = CreateAppWindow(appSettings.title, width, height, &window);

    Renderer renderer;
    renderer.Init(hwnd, window.width, window.height, debugLayer);
    renderer.vsync = vsync;
    if (views.empty()) views = {kViewLit};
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
    renderer.settings.normals = normals;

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
    showStep("Loading...");
    renderer.LoadScene(scene, showStep);

    // Start at the scene's camera, or where --camera x,y,z,yaw,pitch (degrees) says.
    Camera camera = SceneCamera(scene);
    if (cameraOverride) {
        camera.position = {cameraArgs[0], cameraArgs[1], cameraArgs[2]};
        camera.yaw = Radians(cameraArgs[3]);
        camera.pitch = Radians(cameraArgs[4]);
    }
    FreeFlyController controller;
    InputState previousInput;
    uint32_t frameCount = 0;

    LARGE_INTEGER frequency, start, previous;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    previous = start;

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

        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        float dt = (float)(now.QuadPart - previous.QuadPart) / (float)frequency.QuadPart;
        float time = (float)(now.QuadPart - start.QuadPart) / (float)frequency.QuadPart;
        previous = now;

        renderer.BeginFrame();

        InputState input = window.input;
        if (ImGui::GetIO().WantCaptureKeyboard) memset(input.keyDown, 0, sizeof(input.keyDown));
        if (appSettings.freeFly) {
            controller.Update(camera, input, dt);
            DrawCameraWindow(camera, controller);
        }
        if (update) {
            Frame frame{dt, time, camera, input, previousInput};
            update(frame);
        }
        camera.yaw += Radians(turn);
        previousInput = input;
        window.input.mouseDelta = {};
        window.input.wheel = 0.0f;

        FrameView view;
        view.camera = &camera;
        view.time = time;
        // With --frames and --capture, the last frame of each skip setting is saved.
        if (frameLimit && !captureDir.empty() && frameCount + 1 == frameLimit)
            renderer.CaptureNextFrame(captureDir + "/upscaler" + std::to_string((int)renderer.settings.upscaler) + "_skip" +
                                      std::to_string(renderer.settings.skip) + "_view" +
                                      std::to_string(renderer.settings.view) + ".bmp");
        renderer.Render(view);

        // With --frames, print the smoothed GPU times of each skip setting for scripted measurements.
        if (frameLimit && ++frameCount >= frameLimit) {
            printf("Resolution %u x %u, %u frames, upscaler %d, skip %u, view %u\n", window.width, window.height, frameCount,
                   (int)renderer.settings.upscaler, renderer.settings.skip, renderer.settings.view);
            for (const GpuProfiler::Timing& timing : renderer.GpuTimings())
                printf("GPU %*s%s %.3f ms\n", (int)timing.depth * 2, "", timing.name, timing.ms);
            if (++setting == upscalers.size() * skips.size() * views.size()) break;
            apply(setting);
            renderer.ResetGpuTimings();
            frameCount = 0;
        }
    }

    renderer.Shutdown();
    return 0;
}
