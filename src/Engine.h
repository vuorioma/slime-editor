#pragma once

// The engine's public API, for programs built on it (see examples/): build a Scene, then RunApp
// opens a window and runs the game loop until it closes. Everything here is plain C++ with no
// Windows or D3D12 types. Dear ImGui is available too: the update function may draw UI with ImGui::.

#include "core/MaterialBuilders.h"
#include "core/Paths.h"
#include "core/Primitives.h"
#include "objects/Objects.h"
#include "core/Camera.h"
#include "core/Rig.h"
#include "core/Scene.h"
#include "core/Shape.h"
#include "common/Shared.h"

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
    // Whether the shape files are watched in a dev run, and compiled again when one changes. A program that hands the
    // engine its shapes itself (Frame::Rebuild) turns it off.
    bool watchFiles = true;
    // Whether the engine shows its own line while shapes compile, and their errors, at the top left. A program that
    // shows them itself (Frame::compiling, Frame::compileError) turns it off.
    bool showCompiles = true;
    // Whether the window's close button (or Alt+F4) asks update instead of closing: Frame::closeRequested is set, and
    // update sets Frame::close to close, for a program that asks about unsaved work first.
    bool confirmClose = false;
    // Whether a dev run shows the engine's stats window (timings and render settings) at the top left.
    bool stats = true;  // whether the stats window starts shown (F1 toggles it; never in a release run)
    // What the frame shows at first (kView* in slang/common/Shared.h), unless --view says.
    uint32_t view = kViewLit;
    // What the renderer starts with, as the stats window shows them: the march's most steps and farthest distance (m),
    // the exposure, and the haze's density (per meter, 0 for none) and color (linear HDR): the present pass fades the
    // image toward it with distance, apart from the scene's fog.
    int maxSteps = 150;
    float maxDistance = 100.0f;
    float hitEpsilon = 0.001f;  // a hit is a distance below this times the distance travelled: about a pixel's footprint
    float exposure = 0.35f;
    float haze = 0.001f;
    float3 hazeColor = {1, 1, 1};
    // Named places for the camera. A scripted run (--frames) goes through every setting from each in turn and names
    // its captures after it (front_upscaler0_skip0_view0.bmp); an interactive one starts at the first. Empty: the
    // scene's camera, or --camera's.
    std::vector<std::pair<std::string, Camera>> shots;
};

// One turn of the game loop, handed to the update function before the frame renders.
struct Frame {
    float dt;     // seconds since the last frame
    float time;   // seconds since the loop started
    // Where the last frame left it, or the scene's first camera when the scene starts: update moves it.
    Camera& camera;
    const InputState& input;
    const InputState& previousInput;
    // The running scene. After update, the engine reads every dynamic Object again: where it is and whether it is
    // visible, and for a rigged one its rig's clip and time, so update moves the Object by its transform, hides it and
    // shows it again, and plays a clip by advancing its time. A dynamic Object that is not visible when the scene
    // loads is never drawn. It also reads the values of every shape's Params (Object::params), which show the next
    // frame. Nothing else changed here reaches the frame: the materials and the static Objects' places are fixed.
    Scene& scene;
    // Set to close the window once this frame is drawn: RunApp then returns.
    bool close = false;
    // The close button was pressed, with AppSettings::confirmClose: the window stays open unless update sets close.
    bool closeRequested = false;
    // Where the scene is drawn in the window, in pixels from its top left: x, y, width (z) and height (w), as the last
    // frame left it; a width or height of 0 is the whole window. A program with UI around the view sets it: the image
    // is rendered at the view's size and the camera takes its aspect. Pick still takes pixels of the window.
    float4 viewport = {};
    // A scripted run (--frames): no input, and the camera is the command line's (--camera, --turn, --orbit).
    bool scripted = false;
    // What the frame shows (kView*: the lit image, or a debug view; ViewName names them), as the stats window's View
    // left it: update may change it.
    uint32_t view = kViewLit;

    // Which scene the frame draws: 0 for RunApp's, then one more each time a scene given to Rebuild is put in place.
    uint32_t sceneVersion = 0;
    // Whether shapes are compiling (a Rebuild's, or files that changed), and the last compile's error, or a shape's
    // values that do not fit it; empty once a compile works.
    bool compiling = false;
    std::string compileError;

    // Puts next in place of the running scene once its shapes have compiled, in the background; until then the frames
    // draw the scene as it is, and update goes on changing it. Then sceneVersion goes up, and frame.scene is next, as
    // update last asked for it: the Objects added, removed, given other shapes or materials. A compile error leaves
    // the scene as it was, and says why in compileError. Each call replaces the last one that has not started
    // compiling. ShapeError when next's shapes cannot be put together is put in compileError too.
    void Rebuild(Scene next) { rebuild = std::move(next); }
    std::optional<Scene> rebuild;  // the engine's: what Rebuild asked for
    // Set to save this frame, before the UI is drawn, as a 24-bit BMP at this path.
    std::string capture;

    // Each Object's box in the world, as the renderer has it (a little large, a few frames late for a dynamic one);
    // empty for one that is not drawn.
    std::vector<Aabb> bounds;
    // Asks which Object is drawn at a pixel of the window (from its top left): the answer is picked, the next frame.
    void Pick(float2 pixel) { pick = pixel; }
    std::optional<float2> pick;  // the engine's: what Pick asked for
    // The answer to the last Pick, for the frame after it: the Object's index in scene.objects, or -1 for none.
    std::optional<int32_t> picked;

    // Keys by scan code (ScanCode::W and so on), so they sit in the same place on every layout.
    bool KeyDown(uint32_t scanCode) const { return input.keyDown[scanCode]; }
    bool KeyPressed(uint32_t scanCode) const { return input.keyDown[scanCode] && !previousInput.keyDown[scanCode]; }
};

using UpdateFunction = std::function<void(Frame&)>;

// Runs scene in a window until it is closed, calling update once per frame. The mouse starts captured (unless
// AppSettings::captureMouse is false): Escape releases it, and Escape again captures it,
// and returns the process exit code. update reaches the running copy of the scene through Frame::scene. Shapes
// follow their .slang files: a saved change compiles in the
// background and shows once it is done, while an error is shown on screen and leaves the shape as it was.
//
// The command line can override the settings: --size 1920x1080, --vsync, --no-vsync, --max-fps n (0: no cap,
// as in a scripted run), --debug (D3D12
// debug layer), --camera x,y,z,yaw,pitch (degrees). For scripted measurements: --frames n,
// --capture dir, --capture-frames dir (every frame, numbered, for a 60 fps video), --hidden (the window is never
// shown), --view, --skip,
// --upscaler off,dlss,fsr, --quality n, --jitter, --turn degrees, --orbit x,y,z,degrees (the camera circles that
// point at that many degrees a second, looking at it), --reload-every n (loads the scene again every n frames,
// printing the descriptors in use before each load, to find leaks), --normals
// analytic|tetrahedral (how hit normals are taken; the shaders are compiled for one, by default tetrahedral in a dev
// run, which compiles faster, and analytic in a release run, which looks cleaner). --precompile loads the scene in a
// hidden window, compiles every shader into the shader cache and returns: packaging runs it, so a package's first
// run finds them ready.
//
// Run from a package (core/Paths.h), a program is a release run: shape files are not watched, and there is no
// stats window and no debug view (--view is ignored). --dev gives a package the tools back; --release takes them
// away in the build.
int RunApp(int argc, char** argv, const Scene& scene, const AppSettings& settings = {}, const UpdateFunction& update = {});

// How many values one of RunApp's options takes, 0 or 1; -1 for an argument that is none of them. For a program
// checking its own command line, so that a mistyped option is an error rather than ignored.
int AppOptionValues(const char* arg);
