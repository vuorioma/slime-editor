#pragma once

// The engine's public API, for programs built on it (see examples/): build a Scene, then RunApp
// opens a window and runs the game loop until it closes. Everything here is plain C++ with no
// Windows or D3D12 types. Dear ImGui is available too: the update function may draw UI with ImGui::.

#include "Audio.h"
#include "core/MaterialBuilders.h"
#include "core/Paths.h"
#include "core/Primitives.h"
#include "objects/Objects.h"
#include "core/Camera.h"
#include "core/Rig.h"
#include "core/Scene.h"
#include "core/Shape.h"

#include <functional>
#include <string>

struct AppSettings {
    std::string title = "SDF Engine";
    uint32_t width = 2560;  // window client size
    uint32_t height = 1920;
    bool vsync = true;
    uint32_t maxFps = 120;     // frames per second at most, 0 for no cap
    bool captureMouse = true;  // whether the mouse starts captured; false starts it released, for a UI (Escape toggles)
    // An .ogg file of the program's sounds to play as music from the start, through the loading screen
    // (Audio::PlayMusic); empty for none.
    std::string music;
    float musicVolume = 0.5f;
};

struct SpawnSlots;  // App.cpp

// One turn of the game loop, handed to the update function before the frame renders.
struct Frame {
    float dt;     // seconds since the last frame
    float time;   // seconds since the loop started
    Camera& camera;  // the player sets it before update runs, so a change made here lasts until the next frame
    const InputState& input;
    const InputState& previousInput;
    // The running scene. Before update, every kinematic Object is where Jolt put it. After update, the engine reads
    // every dynamic Object again: where it is, and for a rigged one its rig's clip and time, so update moves the
    // Object by its transform and plays a clip by advancing its time; a kinematic Object moved here is put there, at
    // rest. It also reads the values of every shape's Params (Object::params), which show the next frame,
    // and every Object's colliders. Nothing else changed here reaches the frame: the materials and the static
    // Objects' places are fixed.
    Scene& scene;
    // Sounds played once from an Object or a point, and the music. The Objects' own sounds (Object::sounds) start
    // with the scene; after update, each sound is placed where its Object is and heard from the camera.
    Audio& audio;
    // Set to close the window once this frame is drawn: RunApp then returns.
    bool close = false;
    SpawnSlots* spawns = nullptr;  // the engine's, for Spawn and Despawn

    // Adds object to the running scene, dynamic, from the next frame: returns its index into scene.objects, where
    // update moves it as any other dynamic Object. Its shape must be one of the scene's (Scene::AddShape) and
    // one part without a shadow shape, its materials the scene's, at most SceneGpu::kSpawnMaterialSlots; it has no
    // rig, sounds or parent; kinematic needs colliders. Throws std::invalid_argument for an Object that breaks these.
    // A despawned Object's place is taken again; when none is free, the scene grows by as many as it has spawned
    // places, at least 16, so references into scene.objects do not last past a Spawn. The frame that grows it waits
    // for the GPU to make its buffers again.
    uint32_t Spawn(Object object);
    // Takes a spawned Object out of the scene from the next frame; its index may come back from a later Spawn.
    void Despawn(uint32_t object);

    // Keys by scan code (ScanCode::W and so on), so they sit in the same place on every layout.
    bool KeyDown(uint32_t scanCode) const { return input.keyDown[scanCode]; }
    bool KeyPressed(uint32_t scanCode) const { return input.keyDown[scanCode] && !previousInput.keyDown[scanCode]; }
};

using UpdateFunction = std::function<void(Frame&)>;

// Runs scene in a window until it is closed, calling update once per frame. The mouse starts captured (unless
// AppSettings::captureMouse is false): Escape releases it, and Escape again captures it,
// and returns the process exit code. update reaches the running copy of the scene through Frame::scene. Shapes
// follow their .slang files: a saved change compiles in the
// background and shows once it is done, while an error is shown on screen and leaves the shape as it was. The
// baked sun and ambient occlusion of a static Object stay as they were until the next start.
// The player moves the camera each frame: F1 Source movement (the default), F2 third person, F3 free fly.
//
// The command line can override the settings: --size 1920x1080, --vsync, --no-vsync, --max-fps n (0: no cap,
// as in a scripted run), --debug (D3D12
// debug layer), --camera x,y,z,yaw,pitch (degrees), --mute (no sound). For scripted measurements: --frames n,
// --capture dir, --capture-frames dir (every frame, numbered, for a 60 fps video), --view, --skip,
// --upscaler off,dlss,fsr, --quality n, --jitter, --turn degrees, --orbit x,y,z,degrees (the camera circles that
// point at that many degrees a second, looking at it), --normals
// analytic|tetrahedral (how hit normals are taken; the shaders are compiled for one, by default tetrahedral in a dev
// run, which compiles faster, and analytic in a release run, which looks cleaner). --precompile loads the scene in a
// hidden window, compiles every shader into the shader cache, bakes the sun and point light visibility into it and
// returns: the build runs it (the <name>_precompile targets), so a run finds both ready.
//
// Run from a package (core/Paths.h), a program is a release run: shape files are not watched, and there is no
// stats window and no debug view (--view is ignored). --dev gives a package the tools back; --release takes them
// away in the build.
int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& settings = {}, const UpdateFunction& update = {});
