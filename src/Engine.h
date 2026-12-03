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
#include <optional>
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
    // What the renderer starts with, as the stats window shows them: the march's most steps and farthest distance (m),
    // the exposure, and the haze's density (per meter, 0 for none) and color (linear HDR): the present pass fades the
    // image toward it with distance, apart from the scene's fog.
    int maxSteps = 150;
    float maxDistance = 100.0f;
    float exposure = 0.35f;
    float haze = 0.001f;
    float3 hazeColor = {1, 1, 1};
    // Named places for the camera. A scripted run (--frames) goes through every setting from each in turn and names
    // its captures after it (front_upscaler0_skip0_view0.bmp); an interactive one starts at the first. Empty: the
    // scene's camera, or --camera's.
    std::vector<std::pair<std::string, Camera>> shots;
};

struct SpawnSlots;  // App.cpp
class PhysicsWorld;  // core/Physics.h

// One turn of the game loop, handed to the update function before the frame renders.
struct Frame {
    float dt;     // seconds since the last frame
    float time;   // seconds since the loop started
    // Where the last frame left it, or the scene's first camera when the scene starts: update moves it, itself or with a
    // PlayerController.
    Camera& camera;
    const InputState& input;
    const InputState& previousInput;
    // The running scene. Before update, every kinematic Object is where Jolt put it. After update, the engine reads
    // every dynamic Object again: where it is and whether it is visible, and for a rigged one its rig's clip and time,
    // so update moves the Object by its transform, hides it and shows it again, and plays a clip by advancing its
    // time; a kinematic Object moved here is put there, at rest. A dynamic Object that is not visible when the scene
    // loads is never drawn. It also reads the values of every shape's Params (Object::params), which show the next
    // frame, and every Object's colliders. Nothing else changed here reaches the frame: the materials and the static
    // Objects' places are fixed.
    Scene& scene;
    // Sounds played once from an Object or a point, and the music. The Objects' own sounds (Object::sounds) start
    // with the scene; after update, each sound is placed where its Object is and heard from the camera.
    Audio& audio;
    // Set to close the window once this frame is drawn: RunApp then returns.
    bool close = false;
    // Which of RunApp's scenes is running, and how many it was given.
    uint32_t sceneIndex = 0;
    uint32_t sceneCount = 1;
    // The running scene's first frame: it has just loaded, at the start or after SwitchScene, and has no bodies the
    // program made yet (AddCharacter).
    bool sceneStarted = false;
    // A scripted run (--frames): no input, and the camera is the command line's (--camera, --turn, --orbit).
    bool scripted = false;
    SpawnSlots* spawns = nullptr;  // the engine's, for Spawn and Despawn
    int32_t nextScene = -1;        // the engine's: what SwitchScene asked for
    PhysicsWorld* physics = nullptr;  // the engine's, for the bodies below

    // A body of the program's own in the running scene's physics world, not an Object's, such as a player's
    // (PlayerController.h): an upright capsule (Collider::Capsule, its rotation ignored) centered at position. It
    // falls under gravity, stands on the colliders below it and pushes the kinematic Objects out of its way; it moves
    // only by translation, so it never tips or spins. Returns its handle. It lasts as long as the scene: make it
    // again when sceneStarted.
    uint32_t AddCharacter(const Collider& capsule, float3 position);
    float3 BodyPosition(uint32_t body) const;  // its center
    float3 BodyVelocity(uint32_t body) const;
    // Its velocity for the next physics step, which runs before the next update.
    void SetBodyVelocity(uint32_t body, float3 velocity);
    // Moves it there and stops it.
    void TeleportBody(uint32_t body, float3 position);
    // Distance along a ray to the first collider it hits within maxDistance, or nothing. direction has unit length.
    // The body ignoredBody, if given, is passed through.
    std::optional<float> Raycast(float3 origin, float3 direction, float maxDistance, std::optional<uint32_t> ignoredBody = {}) const;

    // Loads scene index of RunApp's scenes once this frame is drawn, behind the loading screen, in place of the running
    // one: the next frame's scene is a fresh copy of it, so its Object indices are its own and what update changed in
    // the scene before, spawned Objects included, is gone. The player keeps its movement mode and starts at the new
    // scene's first camera; the music plays on. Switching to the running scene loads it again. Throws
    // std::out_of_range for an index past the scenes.
    void SwitchScene(uint32_t index);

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
// point at that many degrees a second, looking at it), --reload-every n (loads the scene again every n frames,
// printing the descriptors in use before each load, to find leaks), --normals
// analytic|tetrahedral (how hit normals are taken; the shaders are compiled for one, by default tetrahedral in a dev
// run, which compiles faster, and analytic in a release run, which looks cleaner). --precompile loads the scene in a
// hidden window, compiles every shader into the shader cache, bakes the sun and point light visibility into it and
// returns: the build runs it (the <name>_precompile targets), so a run finds both ready.
//
// Run from a package (core/Paths.h), a program is a release run: shape files are not watched, and there is no
// stats window and no debug view (--view is ignored). --dev gives a package the tools back; --release takes them
// away in the build.
//
// With several scenes, the first runs at the start and Frame::SwitchScene loads another; --precompile does every one.
int RunApp(int argc, char** argv, const std::vector<Scene>& scenes, const AppSettings& settings = {},
           const UpdateFunction& update = {});
inline int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& settings = {}, const UpdateFunction& update = {}) {
    return RunApp(argc, argv, std::vector<Scene>{scene}, settings, update);
}

// The player, built on Frame: included here so that every program has it.
#include "PlayerController.h"
