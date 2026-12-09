# Examples

Scenes for the editor, and programs built on the engine.

- **Scenes**: a folder with a scene file and the shapes and textures only it uses, such as `hall/` (`hall.json`,
  `shapes/*.slime`, `textures/`): open it with `editor examples/hall/hall.json`. The build compresses a scene's
  `textures/` as it does the object library's, so its shapes name them `../textures/<file>`. `hall/Hall.cpp` is the
  C++ the scene was made from, kept for reference and not built.
- **Programs**: a folder with a `main.cpp` that builds a `Scene` and hands it to `RunApp` (`src/Engine.h`), which
  opens a window and runs the frame loop.

- `_viewer`: one object of the library (`content/objects`) on black, with a flying camera. Out of the build: a folder
  whose name starts with `_` is not built. It is the only program that showed the Slang-only objects (`blob`,
  `knight`, `table`, `walking_knight`) and played rigs and a `time` Param; add `add_example(_viewer)` back to build it.

## Adding one

1. Make a folder here, such as `examples/garden/`, with a `main.cpp`:

   ```cpp
   #include "Engine.h"

   int main(int argc, char** argv) {
       Scene scene;
       uint32_t grass = scene.AddMaterial({.name = "Grass", .baseColor = {0.2f, 0.5f, 0.1f}});
       Object ground("Ground", Primitives::Box({20, 1, 20}), {grass});
       scene.Add(ground.At({0, -0.5f, 0}));
       scene.AddCamera({0, 1.6f, 5}, {0, 0, 0});
       FreeFlyController fly;  // WASD, Q and E (src/core/Camera.h)
       return RunApp(argc, argv, scene, {.title = "Garden"}, [&](Frame& frame) {
           // Runs once per frame: the camera first, then the program's own logic.
           fly.Update(frame.camera, frame.input, frame.dt);
           if (frame.KeyPressed(ScanCode::R)) frame.camera.yaw += Radians(90);
       });
   }
   ```

2. Add `add_example(garden)` to `examples/CMakeLists.txt`.
3. Build with `scripts\build.cmd release garden` and run `build\release\bin\garden.exe`.

An example's own shapes are `.slime` or `.slang` files in a `shapes/` folder beside its `main.cpp`, loaded with
`Shape::Load(ContentPath("examples/garden/shapes/pond.slime"))`; see the main README for what such a file holds, and reuse `Objects::` from `content/objects` where one fits.

Every example takes the same command-line options (`--size`, `--vsync`, `--frames`, ...), listed
in `src/Engine.h`.
