#pragma once

// The engine's public API, for programs built on it (see examples/): build a Scene, then RunApp
// opens a window and runs the game loop until it closes. Everything here is plain C++ with no
// Windows or D3D12 types. Dear ImGui is available too: the update function may draw UI with ImGui::.

#include "materials/Materials.h"
#include "shapes/Shapes.h"
#include "core/Camera.h"
#include "core/Scene.h"

#include <functional>
#include <string>

struct AppSettings {
    std::string title = "SDF Engine";
    uint32_t width = 2560;  // window client size
    uint32_t height = 1920;
    bool vsync = true;
    // WASD and right mouse button fly the camera, with a help window in the corner. Off: only the
    // update function moves the camera.
    bool freeFly = true;
};

// One turn of the game loop, handed to the update function before the frame renders.
struct Frame {
    float dt;     // seconds since the last frame
    float time;   // seconds since the loop started
    Camera& camera;  // starts at the scene's camera Object; changes are kept from frame to frame
    const InputState& input;
    const InputState& previousInput;

    // Keys by scan code (ScanCode::W and so on), so they sit in the same place on every layout.
    bool KeyDown(uint32_t scanCode) const { return input.keyDown[scanCode]; }
    bool KeyPressed(uint32_t scanCode) const { return input.keyDown[scanCode] && !previousInput.keyDown[scanCode]; }
};

using UpdateFunction = std::function<void(Frame&)>;

// Runs scene in a window until it is closed or Escape is pressed, calling update once per frame,
// and returns the process exit code. The scene's shapes are fixed once it starts.
//
// The command line can override the settings: --size 1920x1080, --vsync, --no-vsync, --debug (D3D12
// debug layer), --camera x,y,z,yaw,pitch (degrees). For scripted measurements: --frames n,
// --capture dir, --view, --skip, --upscaler off,dlss,fsr, --quality n, --jitter, --turn degrees, --normals
// analytic|tetrahedral (how hit normals are taken).
int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& settings = {}, const UpdateFunction& update = {});
