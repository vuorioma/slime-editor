# Slime Editor

An editor for 3D shapes written as signed distance fields (SDFs), on Windows and Direct3D 12. Shapes are written in
**Slime** (a small S-expression language, `slime/docs/SKILL.md`) or **Slang** (shader code). The renderer
sphere-traces them in compute shaders, shades them with physically based materials under an HDR sky, upscales with
DLSS or FSR, and the editor exports them to glTF. The intended workflow: a user's LLM agent, given `SKILL.md`, builds
a scene in `.slime` files while the user watches it update live in the editor.

## Quick reference

```
scripts\build.cmd release                     build everything (configures on first run); `debug` for a debug build
scripts\build.cmd release editor              build one target (editor, slime_cli, sdf_engine_tests, slime_tests...)
build\release\bin\editor.exe                  the editor, on a new temporary scene (--info prints where it is)
build\release\bin\editor.exe x.slime|x.json   the editor on a shape file or a scene file
ctest --test-dir build\release                every test (sdf_engine_tests, slime_tests, slime_docs)
build\release\bin\slime.exe x.slime --slang   compile-check a Slime file without the GPU: prints the Slang it makes
build\release\bin\editor.exe x.slime --preview out.png --from front,left,top
                                              render images, no window (see "Checking your work")
build\release\bin\slime.exe --docs slime\docs regenerate SKILL.md and slime.html from slime/src/slime/Docs.cpp
```

Requires Windows, a D3D12 GPU (developed on an RTX 4070) and the MSVC build tools; dependencies are fetched at
configure time. In VS Code, F5 builds and runs the editor. `scripts\build.cmd release editor_package` makes
`build\release\package\editor\`, a folder that runs on another machine, with its shaders precompiled.

## Where things live

| Path | What | Notes |
|---|---|---|
| `editor/` | The editor program | Its manual and code map: `editor/README.md`. A file per window (`Outline`, `Properties`, `Viewport`, `Code`), `Menu`, `Saving`, `Headless` (`--info`, `--export`, `--preview`), `SceneFile` (scene JSON), `Export` (glTF by marching cubes) |
| `slime/src/slime/` | The Slime language | `Reader` → `Evaluator` (with `Builtins`) → `SlangShape` (Slang generation). `Docs.cpp` is the source of the language docs. Builds alone with `cmake -S slime`, no GPU SDKs |
| `slime/docs/` | `SKILL.md`, `slime.html` | **Generated** from `Docs.cpp`; the `slime_docs` test fails when they are stale |
| `slime/cli/`, `slime/tests/` | `slime.exe`; the language's tests | |
| `src/core/` | Scene, shapes, rigs, math, scene-module generation | No D3D12 here |
| `src/` | Renderer, GPU resources, shader compiler, upscalers, app loop (`sdf_engine` library) | `Engine.h` lists every command-line option |
| `slang/` | Shaders | `sdf/` (the shape library: primitives, operations, modifiers), `march/`, `accel/`, `shade/`, `post/`; `common/Shared.h` is shared with C++ |
| `content/shapes/` | The shape library: `.slime` files any scene places, any Slang shape imports by name | Their own materials in `content/shapes/materials/`. How to add one: `content/GUIDELINE.md` |
| `content/materials/` | The material library: a `.slime` file per material, which slots find by name | `textures/` beside them. The skill's Part 5 lists them |
| `content/volumes/` | The volume library: tileable 3D fields (`.dds`, R16) that `displace` and `(volume)` read by name | Loaded as they are, no build step (`src/Volume.h`). A shape's or scene's own go in its `volumes/` |
| `content/_objects/`, `content/__objects/` | ~340 older objects (materials in C++ builders, paints of dictionaries), kept out of the build | Not migrated to named slots |
| `examples/` | Scenes for the editor: `hall/`, `lookdev/`, `supermarket/` | A folder with a `.json` scene, its `shapes/`, `materials/` and `textures/`. `supermarket/` is not migrated to named slots yet and does not load. `_viewer/` is out of the build |
| `tests/` | Engine tests (doctest) | `GpuShapes.h` runs shapes on the GPU |
| `web/` | The project's web page | |
| `build/<preset>/` | Build output, shader cache (`cache/`) | Not in git |

## Rules that aren't obvious from the code

- **`.slang` beside a `.slime` of the same name is generated.** Loading a `.slime` file writes it. Edit the `.slime`.
  A `.slang` with no `.slime` beside it (`tests/shapes/`) is hand-written.
- **A `.slime` file in a `materials/` folder is a material**, not a shape: its main function gives a dictionary.
- **Edit the language docs in `slime/src/slime/Docs.cpp`**, never in `SKILL.md` or `slime.html`, then run
  `slime --docs slime\docs`. When a built-in changes, its doc in `Docs.cpp` and `Builtins` change with it.
- **Shader compile speed matters more than frame rate.** A shape edit should show in the editor within seconds. Avoid
  changes that add call sites of `mapDist`/`mapGradient` in a kernel or make every shape recompile (see "How it
  works").
- **A folder whose name starts with `_` is not built** (`content/_objects/`, `examples/_viewer/`).
- **Textures are compressed by the build.** Put `.jpg`/`.png` in a `textures/` folder; the build makes BC7 DDS files.
  A new texture needs a build (Ninja reruns CMake for new files in globbed folders).
- **A distance must be exact or an underestimate**, or the sphere tracer steps through surfaces. A displace by a volume
  keeps it so with a slope bound per block of the volume, which near steep relief is far below the true distance: its
  Objects have `GpuObject.refineHits`, and the march and the shadows take their hits by the distance's sign.
- **`Params` are set by name from C++**; a missing or unknown name is an error.
- **Changing a shape's `kParts` while running needs a restart**; the reload says so.
- **The editor reloads files changed on disk within a second**, so a user may be watching the file you are editing.
  Compile-check a `.slime` with `slime.exe x.slime --slang` before saving a broken file into their view.
- **A running editor locks `editor.exe`**: the link fails with LNK1168. Ask the user to close it; don't kill it.
- **Previews take a lot of memory** (~4 GB each, one Slang session per CPU thread, up to 16).
  `SLIME_COMPILE_THREADS=2` caps the sessions for runs that compile little. `--preview` runs wait for each other
  (a named mutex, "waiting for another preview to finish"), so give them a generous timeout, and run at most 6-8
  agents that preview at once. Kill only processes whose command line has `--preview`.

## Checking your work

**Tests.** `ctest --test-dir build\release` runs:

- `slime_tests`: reader, evaluator and Slang generation; no GPU. The fastest loop for language work.
- `slime_docs`: fails when `SKILL.md`/`slime.html` don't match `Docs.cpp`.
- `sdf_engine_tests`: CPU tests (BVH, camera, rigs, scene files, shapes, layout of shared structs...) and, through
  `tests/GpuShapes.h`, shapes evaluated on the GPU: distances, slots, gradients against finite differences, bone parts,
  and that every shape's bounds hold its surface. Needs the GPU.

**Looking at a shape or scene.** `editor.exe <file> --preview out.png` renders without a window:

- Views: `--from front,back,left,right,top,bottom` (one file per side, `out_front.png`...), or `--yaw 0,90,180 --pitch 25`
  for angle lists. `--target x,y,z` and `--extent meters` (the view's height at the target) frame it.
  `--projection orthographic` keeps one scale across sides.
- `--mode normals|material-ids|cavity|edge|...` shows the view menu's debug modes, by name.
- Fast checks: `--upscaler off --frames 3` (2-3 s). Shadows and ambient occlusion stay speckled then, which is not a
  bug. Final look: leave the upscaler on and use `--frames 30`.
- A one-part edit recompiles about a second's worth; compiled parts are cached on disk.

**Exporting.** `editor.exe <file> --export out.glb` meshes the scene by marching cubes (`--voxel`, `--keep`,
`--triangles` tune it).

**Scripted runs.** Every program takes `--frames n --capture dir` (a fixed 1/60 s step, no input, the same frames every
time) and `--capture-frames dir` for every frame, for video:
`ffmpeg -framerate 60 -i dir/frame_%05d.bmp -c:v libx264 -crf 16 -pix_fmt yuv420p shot.mp4`.

**Dev and release runs.** A run from the build is a dev run: shape files are watched, there is a stats window and debug
views, and normals use finite differences (`--normals tetrahedral`), which compile much faster. A package is a release
run: analytic normals, no tools (`--dev` gives them back). `--normals analytic` gives a dev run the release look.

## Concepts

- A **Scene** is a collection of Objects.
- An **Object** is a thing in the scene, placed by a transform: a shape, a light or a camera. (In C++, `Object` is the
  shape kind; lights and cameras are `Light` and `Camera`, added with `AddPointLight`, `AddSun`, `AddCamera`.) A shape
  Object gives values to its shape's `Params` (`object.params["radius"] = 0.5f`): a value change shows the next frame
  with no compile, and Objects of one file share its code.
- A **shape** is a signed distance function plus the materials it paints its surface with, compiled to Slang.
  `Primitives::` (box, sphere, capsule, cylinder, torus, cone, ellipsoid) are built in; any other shape is a `.slime`
  or `.slang` file, `Shape::Load(path)`.

- A **material** gives, at each point of the surface, the properties glTF supports: color, roughness, metallic, alpha
  and emission. Normal and occlusion come from the geometry when the shape is baked to a mesh. A material is a file of
  its own, `materials/<name>.slime`, whose main function gives a dictionary whose values may be functions of the
  surface (position, normal, curvature: cavity, edge, noise; see `SKILL.md`, Part 5) and of its parameters, its Params.
  In C++, `Pbr(name, {...})` takes the same keys and defaults, and `Plain` is a color with roughness and metallic
  (`src/core/MaterialBuilders.h`). A texture is a stem in the program's `textures/` folder, or `<folder>/<stem>` for a
  material file's (`materials/CrateWood_Albedo`).
- A shape paints named **slots**, `(paint @oak ...)`, `@rusty-iron/lid` a variant of `rusty-iron`. The scene binds each
  slot to a material (`Scene::Add`, `core/Materials.h`): the one its object binds it to, else the material file its name
  finds in the shape's folder's `materials/`, the scene's (`Scene::folder`), then `content/materials/`, else a color
  guessed from its name. A procedural material's Params take, per slot, the slot's own value (`Object::slotParams`),
  else the object's shape Param of that name, else the default.
- **Mirrors**: roughness 0 reflects the scene, one bounce (a mirror in a mirror shows the sky; transparent Objects are
  not seen). Rougher materials reflect only the sky, blurred.
- **Transparency**: alpha below 1 is seen through one layer deep, in a straight line, tinted by the color; the
  export writes it as the base color's alpha. A transparent Object casts no shadow unless its shape has a shadow shape.
- **Lighting is live**: every shadow and all ambient occlusion are traced every frame, through every Object.
- **Dynamic** Objects can move every frame: their BVHs are rebuilt every frame, where the static Objects' is built
  once.

A program built on the engine looks like this (`src/Engine.h`):

```cpp
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene;
    uint32_t stone = scene.AddMaterial(Plain("Stone", {0.55f, 0.53f, 0.5f}, 0.8f));
    Object floor("Floor", Primitives::Box({20, 1, 20}), {stone});
    scene.Add(floor.At({0, -0.5f, 0}));

    // A library shape: its slots find their materials by name (content/materials/).
    Object blob("Ball", Shape::Load(ContentPath("examples/hall/shapes/ball.slime")), MaterialNames{});
    blob.dynamic = true;
    uint32_t index = scene.Add(blob);
    scene.AddCamera({0, 1.5f, 4}, {0, 0.5f, 0});
    return RunApp(argc, argv, scene, {.title = "Blob"}, [&](Frame& frame) {
        frame.scene.objects[index].params["r"] = 0.6f + 0.1f * std::sin(frame.time);  // no compile
    });
}
```

## Slime shapes

The full reference is `slime/docs/SKILL.md`; how to make a library object is `content/GUIDELINE.md`. In short: a shape
is a function of a point that gives its signed distance, a profile the same in 2D, a curve a function of `t`, and a
material a function of the surface point that gives a dictionary. Built-ins make these functions, and a file can write
its own, `(fn [p] (- (length p) 0.5))`, which becomes a differentiable Slang function.

- The engine generates the Slang and the bounds. A function's box is found by sampling it: when the file compiles if it
  reads only its point, else in the bounds pass.
- **Material slots have names**, which find their materials by name; an Object binds others by name or ID:
  `Object("Chair", Shape::Load(path), MaterialNames{{"dark-wood", "oak"}})`. Slot 0, `"default"`, paints a part inside
  no `paint`.
- **Parts**: a Slime shape comes in one part per shape its unions join (through `paint`, `translate`, `rotate`,
  `scale`), up to 32; past that, neighbouring ones share a part. See "Shapes in parts".
- A choice between shapes is a bool Param, `(if arched (arch) (square))`, which compiles both: Slime has no
  compile-time constants an Object sets, and no shadow shapes.
- `slime x.slime --slang` prints the generated Slang; `--parts` prints each part's module.

## Slang shapes

A shape is a struct that implements `IShape` (`slang/sdf/core.slang`): its `Params`, the box that holds it, and its
value at a point.

```slang
// blob.slang: a rounded box with a ball melted into its top. Slot 0 is the box, slot 1 the ball.
import sdf;

public struct Blob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }

    // In the shape's space, at these values. It must hold the surface; it need not be tight.
    public static Aabb bounds(Params prm) {
        float r = max(0.5, prm.radius);
        return Aabb(float3(-r, 0, -r), float3(r, max(1.0, 1.1 + prm.radius), r)).grown(0.25 * prm.blend);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = sdfBox<R>(q, 0.5, 0.1, 0);
        R ball = sdfSphere<R>(q - float3(0, 0.6, 0), prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
```

- `eval<R>` runs as `float` for marching and `SdfSample` for materials, UVs and motion.
- **Normals** are the distance's gradient, from Slang's automatic differentiation in a release run, by finite
  differences in a dev run. So `eval` is `[Differentiable]`, and so is every function it passes the point (or a value
  derived from it) to, or whose result it adds to one. Slang reports one that is not ("derivative cannot be propagated
  through non-differentiable call"). Wrap a call whose derivative should be dropped in `no_diff(...)`. The library's
  `length`, `floor`, `ceil`, `round`, `trunc`, `sign` and `step` replace the core module's so they can take the point.
- **`Params` fields** are `float`, `int`, `uint`, `float2`-`float4` and `Bone`. A constant that should fold goes in
  the code, not in `Params`.
- **The library** (`import sdf;`): leaves `sdfBox<R>`, `sdfSphere<R>`... (half sizes, then the material slot); 2D
  profiles (`sdfCircle<R>`...) for `extruded` and `revolved`; `R.opUnion`, `R.opSmoothUnion`, `R.opSubtract`,
  `R.opIntersect` and smooth forms; point modifiers return a `Frame` (`rotatedY`, `mirrored`, `repeatedPolar`,
  `twisted`, `bent`...): evaluate at `f.p`, then `f.apply(r)`. `displaced`, `rounded` and `onion` change a value.
  `reaches(p, box, r)` lets a union skip a part that can't be nearer, which keeps many-part shapes cheap.
- **Own math**: `R.leaf(d, slot)` wraps a distance the file computes; `R.leafUv(d, slot, uv)` adds a `SurfaceUv`.
- **Imports**: a file can import a file beside it, or a library object's shape by name (`import fluted_column;`).
- **Live editing**: a saved file compiles in the background; the old shapes draw until it's done. An error shows on
  screen with file, line and column, and leaves the shapes as they were.

## Shapes in parts

A ray near a shape pays for the whole shape, and a hit evaluates it four more times (normal and material). A shape in
parts gives each part its own box: the renderer culls parts like Objects, and a hit evaluates only its part. Slime
shapes are in parts automatically; a Slang one implements `IShapeParts` instead of `IShape`:

```slang
public struct Knight : IShapeParts {
    public struct Params {}
    public static const uint kParts = 10;  // read by reflection

    public static Aabb partBounds(uint part, Params prm) { ... }  // each must hold its part's surface
    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) { ... }
}
```

- C++ never names a part: an Object takes a GPU entry per part, sharing its transform, values and materials.
- The shape is the hard union of its parts: whatever blends, carves or paints across two parts must go in one part.

## Animation

The current rigs (glTF skeletons via `LoadRigGltf`, `Bone` Params bound to joints; `tests/shapes/walking_knight.slang`)
are outdated and will be replaced by better animation support. Don't build new work on them. A float `time` Param,
which follows the editor's clock, still animates a shape.

## How it works

- **Materials compile apart** (`src/ShapeCalls.cpp`): each procedural material file is a callable of its own, which a
  hit's shading calls with its slot's block of values; shapes' parts hold no material code. A shape's edit compiles
  no material, a material's edit no shape, and a material of constants compiles nothing.
- **Scene module** (`src/core/SceneModule.cpp`): Slang reflection finds each shape's struct and `Params` fields. The
  generated `scene` module imports every shape file and switches over them in `mapDist`, `mapMaterial`, `mapGradient`
  and `mapBounds`. Nothing evaluates a shape on the CPU.
- **A frame** (`src/Renderer.cpp`, `slang/`): a bounds pass (at load and on value changes; every frame for dynamic
  Objects), a GPU-built BVH over the static Objects' part boxes, per-tile Object lists and start depths, sphere
  tracing, PBR shading with soft shadows and ambient occlusion, mirror reflections (`csReflect`), transparency
  (`csTransmit`), DLSS or FSR 3.1, and a present pass (tone mapping, haze, grading).
- **Volumes** (`src/Volume.cpp`, `slang/sdf/volume.slang`): a volume is evened out when it loads (so `:coverage` is
  the share covered), given mips and an 8³-texel block buffer of its range and steepest slope. A shape reads it through
  a `Volume` field of its Params, `volume_<name>`, which C++ binds by name like a `Bone`, so a new volume compiles
  nothing. `displace` reads the finest level by a cubic B-spline; a part that displaces has analytic normals in dev runs
  too, as its distance has creases. The plan and its changes: `volume.md`.
- **Compile cost** is nearly all DXC, and grows with the scene's code times its call sites: each `mapDist` or
  `mapGradient` call in a kernel compiles every shape again. So the kernels call them from loops (all shadows through
  one `softShadow`), and dev runs skip the gradient. Shaders are cached in `build/<preset>/cache` by their inputs, so a
  restart with the same shapes compiles nothing. A package fills its own cache with `--precompile`.

## Limits

- **Cost follows the shape under each pixel.** Use parts and `reaches`. A shadow ray's list holds 16 entries, a tile's
  the nearest 64 (the stats window's "Cone list size"); a tile that sees more drops the farthest.
- **A shape edit recompiles the scene module** (seconds to tens of seconds on large scenes); value edits never compile.
- **Lighting is direct light plus sky**: no bounce light, no refraction, and only roughness-0 mirrors reflect the
  scene. A choice, for performance.
