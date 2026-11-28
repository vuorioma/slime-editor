# SDF Engine

A real-time renderer for scenes made of signed distance fields (SDFs), on Windows and Direct3D 12.
Shapes are written in Slang, from primitives combined with smooth unions, subtractions and modifiers or from any shader math, and scenes are
built from them in C++. The renderer sphere-traces them in compute shaders, shades
them with physically based materials under an HDR sky, and upscales the result with DLSS or FSR.

![The Hall example](ss3.png)

## Getting started

Requires Windows, a D3D12 GPU (developed on an RTX 4070) and the MSVC build tools. Dependencies
are fetched at configure time.

```
scripts\build.cmd release
build\release\bin\hall.exe
```

In VS Code, F5 builds and asks which example to run.

## Examples

Programs built on the engine live in [`examples/`](examples/README.md), one folder each:

- `hello`: a few shapes and a lamp, with a game loop that orbits the camera.
- `hall`: the reference scene, a furnished 24 x 24 m hall.
- `courtyard`: a castle courtyard in the sun, 40 x 40 m inside four wings with corner towers.
- `rig`: a mannequin of SDF parts that follows a glTF skeleton and its clip.

A program builds a `Scene` and hands it to `RunApp`:

```cpp
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene;
    uint32_t red = scene.AddMaterial({.name = "Red", .baseColor = {0.8f, 0.1f, 0.1f}});
    Object blob("Blob", Shapes::Blob(0.6f, 0.2f), {red, red});  // content/shapes/blob.slang, with values for its parameters
    scene.Add(blob);
    scene.AddCamera({0, 1.5f, 4}, {0, 0.5f, 0});
    return RunApp(argc, argv, scene, {.title = "Blob"}, [](Frame&) { /* once per frame */ });
}
```

## How it works

- **Scene** (`src/core/Scene.h`): Objects in a hierarchy. An Object has a transform and optional
  components: a **Shape** with a material per slot, a **Light** or a **Camera**.
- **Shapes** (`src/core/Shape.h`, [`Slang.md`](Slang.md)): a shape is a `.slang` file that declares a struct with
  `Params`, a `bounds` function and an `eval` function (`IShape` in `shaders/sdf/core.slang`), built from the library
  in `shaders/sdf/` or from its own math. C++ names the file and sets the values of `Params` per Object; changing a
  value never compiles. Nothing evaluates a shape on the CPU.
- **Scene module** (`src/core/SceneModule.cpp`): Slang reflection finds each file's struct and the fields of its
  `Params`, and the generated `scene` module is the glue: an import and a case per file. A saved file compiles in
  the background while the program runs, and an error shows on screen and leaves the shapes as they were.
- **Rendering** (`src/Renderer.cpp`, `shaders/`): Object bounds from each shape's `bounds` function, run on the
  GPU; a GPU-built BVH over them, per-tile
  Object lists and start depths, sphere tracing, PBR shading with baked sun shadows and ambient
  occlusion for static Objects, then DLSS or FSR 3.1 upscaling.
- **Rigs** (`src/core/Rig.h`, [`docs/rigged-objects.md`](docs/rigged-objects.md)): a skeleton and clips from a glTF file. A shape's parts follow
  bones with `bonePoint`: its `Params` have `Bone` fields, which the Object binds to joints by name. The game loop
  advances the clip's time.
- **Collision** (`src/core/Physics.h`): an Object collides as the boxes in `Object::colliders`, which become a static
  Jolt body. They are declared in C++, not taken from the shape.
- **App** (`src/Engine.h`, `src/App.cpp`): window, input and the game loop behind `RunApp`.

## Layout

```
src/core/      scene, shapes, math, the scene module's generation; no D3D12
content/       predefined content: materials/ (shared materials), shapes/ (the shape library, .slang files)
src/           renderer, GPU resources, upscalers, app (the sdf_engine library)
shaders/       Slang: sdf/ (what shape files are written with), march/, accel/, shade/, post/; common/Shared.h is shared with C++
examples/      programs built on the engine
tests/         tests (doctest), some of which ask the GPU what the shapes are: bin\sdf_engine_tests.exe
```
