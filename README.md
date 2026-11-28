# SDF Engine

A real-time renderer for scenes made of signed distance fields (SDFs), on Windows and Direct3D 12.
Scenes are built in C++ from primitives combined with smooth unions, subtractions and modifiers. The renderer sphere-traces them in compute shaders, shades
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
    Object blob("Blob", Sdf::Box(1, 1, 1, 0.1f).SmoothUnion(Sdf::Sphere(0.6f).Move(0, 0.6f, 0), 0.2f), {red});
    scene.Add(blob);
    scene.AddCamera({0, 1.5f, 4}, {0, 0.5f, 0});
    return RunApp(argc, argv, scene, {.title = "Blob"}, [](Frame&) { /* once per frame */ });
}
```

## How it works

- **Scene** (`src/core/Scene.h`): Objects in a hierarchy. An Object has a transform and optional
  components: a **Shape** with a material per slot, a **Light** or a **Camera**.
- **Shapes** (`src/core/Sdf.h`): `Shape` values built with a fluent API. A shape flattens
  itself into a node array on first use; the scene keeps each distinct shape once, however many
  Objects use it.
- **Code generation** (`src/core/SdfCodegen.cpp`): every shape in the scene becomes a nested Slang type
  built from the node structs in `shaders/sdf/`, so Slang compiles each shape into specialized
  shader code rather than interpreting a node buffer.
- **Rendering** (`src/Renderer.cpp`, `shaders/`): a GPU-built BVH over Object bounds, per-tile
  Object lists and start depths, sphere tracing, PBR shading with baked sun shadows and ambient
  occlusion for static Objects, then DLSS or FSR 3.1 upscaling.
- **Rigs** (`src/core/Rig.h`, [`docs/rigged-objects.md`](docs/rigged-objects.md)): a skeleton and clips from a glTF file. A shape's parts follow
  bones with `Sdf::BoneTransform`, and the game loop advances the clip's time.
- **Collision** (`src/core/Physics.h`): an Object with `collision` set becomes a static Jolt body. A box, sphere,
  capsule, cylinder or plane shape maps to the matching Jolt primitive; any other shape is baked into a triangle mesh
  from its distance field.
- **App** (`src/Engine.h`, `src/App.cpp`): window, input and the game loop behind `RunApp`.

## Layout

```
src/core/      scene, shapes, math, codegen; no D3D12, shared with the tests
content/       predefined content: objects/, materials/ (shared materials), shapes/ (shape library)
src/           renderer, GPU resources, upscalers, app (the sdf_engine library)
shaders/       Slang: sdf/ nodes, march/, accel/, shade/, post/; common/Shared.h is shared with C++
examples/      programs built on the engine
tests/         CPU tests (doctest): bin\sdf_engine_tests.exe
```
