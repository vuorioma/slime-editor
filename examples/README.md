# Examples

Programs built on the engine. Each folder has a `main.cpp` that builds a `Scene` and hands it to
`RunApp` (`src/Engine.h`), which opens a window and runs the game loop.

- `hello`: a few shapes, materials and a lamp, with an update function that orbits the camera.
- `hall`: the reference scene built in `Hall.cpp`.
- `courtyard`: a castle courtyard in the sun, built in `Courtyard.cpp`.
- `rig`: a mannequin whose parts follow the bones of a glTF rig (`Armature.glb`), playing its clip on two Objects.
- `rawmath`: a wall of blobs written with their own math, to compare the ways of getting their normals (`--kind library|raw|autodiff`).
- `gallery`: every primitive, modifier, operation and profile (extrusions and revolutions), each on its own station on a concrete floor.

## Adding one

1. Make a folder here, such as `examples/garden/`, with a `main.cpp`:

   ```cpp
   #include "Engine.h"

   int main(int argc, char** argv) {
       Scene scene;
       uint32_t grass = scene.AddMaterial({.name = "Grass", .baseColor = {0.2f, 0.5f, 0.1f}});
       Object ground("Ground", Sdf::Box(20, 1, 20), {grass});
       scene.Add(ground.At({0, -0.5f, 0}));
       scene.AddCamera({0, 1.6f, 5}, {0, 0, 0});
       return RunApp(argc, argv, scene, {.title = "Garden"}, [](Frame& frame) {
           // Runs once per frame: hold Space to rise.
           if (frame.KeyDown(ScanCode::Space)) frame.camera.position.y += 2 * frame.dt;
       });
   }
   ```

2. Add `add_example(garden)` to `examples/CMakeLists.txt`.
3. Build with `scripts\build.cmd release garden` and run `build\release\bin\garden.exe`.

Every example takes the same command-line options (`--size`, `--vsync`, `--frames`, ...), listed
in `src/Engine.h`.
