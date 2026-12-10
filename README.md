# SDF Editor

The base of an editor for Slime shapes (see [EDITOR.md](EDITOR.md)): a real-time renderer for signed distance fields
(SDFs) on Windows and Direct3D 12, stripped down from the SDF engine to what previewing a shape needs. Shapes are
written in Slime or Slang, from a library of primitives, modifiers and smooth operations or from any shader math. The
renderer sphere-traces them in compute shaders, shades them with physically based materials under an HDR sky, and
upscales the result with DLSS or FSR.

## Getting started

Requires Windows, a D3D12 GPU (developed on an RTX 4070) and the MSVC build tools. Dependencies are fetched at
configure time.

```
scripts\build.cmd release
build\release\bin\editor.exe examples\hall\hall.json
```

In VS Code, F5 builds and runs the Slime editor (`editor/`, see EDITOR.md), which starts with a new, empty, temporary
scene under `%LOCALAPPDATA%\Slime\scenes` (`editor --info` prints where it is, File > Save scene moves
it where you choose, File > Open file... adds a `.slime` file, File > Open scene... opens a scene). Its camera orbits: right drag turns,
middle drag pans, the wheel zooms. Every program takes the options listed in `src/Engine.h`, such as `--size 1920x1080`, and
`--frames n --capture dir` for a scripted run: it steps a fixed sixtieth of a second and takes no input, so it
draws the same frames every time. `--capture-frames dir` saves every frame of it instead (`frame_00000.bmp`...), for a
60 fps video: `ffmpeg -framerate 60 -i dir/frame_%05d.bmp -c:v libx264 -crf 16 -pix_fmt yuv420p shot.mp4`.

To ship it, `scripts\build.cmd release editor_package` makes `build\release\package\editor\`: a folder that runs
on another Windows machine with a D3D12 GPU, with the program, its DLLs (the MSVC runtime too), the shaders,
textures and shape files, and its shaders compiled in its `cache/` (layout in `src/core/Paths.h`). Run from a
package, a program is a release run: no shape file watching, stats window or debug views (`--dev` gives them back).

The one program is the editor, in `editor/`; [`examples/`](examples/README.md) holds scenes for it. The library
viewer is kept in `examples/_viewer`, out of the build.

## A scene

A program builds a `Scene` in C++ and hands it to `RunApp`, with a function that runs once per frame:

```cpp
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene;
    uint32_t stone = scene.AddMaterial(Plain("Stone", {0.55f, 0.53f, 0.5f}, 0.8f));
    Object floor("Floor", Primitives::Box({20, 1, 20}), {stone});
    scene.Add(floor.At({0, -0.5f, 0}));

    Object blob = Objects::Blob(scene, 0.6f, 0.2f);  // a ready-made Object: shape and materials
    blob.dynamic = true;
    uint32_t index = scene.Add(blob);
    scene.AddCamera({0, 1.5f, 4}, {0, 0.5f, 0});
    return RunApp(argc, argv, scene, {.title = "Blob"}, [&](Frame& frame) {
        frame.scene.objects[index].params["radius"] = 0.6f + 0.1f * std::sin(frame.time);  // no compile
    });
}
```

- A **Scene** is a collection of Objects, lights (`Light`, `AddPointLight`, `AddSun`) and cameras (`Camera`,
  `AddCamera`; the first is where the program starts).
- An **Object** is a shape, a material per slot of the shape, and a transform. Build one once and place copies
  with `At`.
- **Shapes**: a shape is a signed distance function written in Slang. `Primitives::` (box, sphere, capsule,
  cylinder, torus, cone, ellipsoid) are built into the engine; any other shape is a `.slang` file,
  `Shape::Load(path)`. An Object gives values to its shape's `Params`:
  `Object("Ball", shape, {{"radius", 0.5f}}, materials)`, and `object.params` changes them. Objects of one file
  share its code, whatever their values, and changing a value shows the next frame without a compile.
- **Objects library** (`content/objects/<name>/`): a function per object (`Objects::Crate(scene)`,
  `Objects::LampPost(scene)`) builds it from its shape file and its materials, which it adds to the scene, with
  textures in the object's `textures/` folder. Examples reuse these rather than build their own.
- **Materials**: glTF-style metallic-roughness, made with the builders of `src/core/MaterialBuilders.h`
  (`Plain`, `Textured`, `Tinted`, `Pbr`, `Glowing`, `Glass`). A texture is a stem in the example's `textures/` folder,
  or `<object>/<stem>` for an object's. The build compresses JPEGs and PNGs to BC7 DDS files.
- **Mirrors**: a material with `roughness` 0 reflects the scene (csReflect traces one bounce: a mirror in a mirror
  shows the sky, and transparent Objects are not seen); a rougher one reflects the sky alone, blurred by its
  roughness.
- **Transparency**: a material with `transmission` (glTF's, with `attenuationColor` and `attenuationDistance` for
  absorption) makes its Object transparent. The camera sees through it one layer deep, in a straight line (light does
  not bend): what is behind keeps what the surface does not reflect, tinted, and darkened by the thickness the ray
  crosses. A transparent Object casts no shadow, unless its shape has a shadow shape, which casts a whole shadow. The
  slime is half see-through jelly.
- **Dynamic** Objects can be moved every frame: they have BVHs of their own, rebuilt every frame, where the static
  Objects' is built once. Every shadow and all ambient occlusion are traced live, through every Object.

## A shape file

A shape is a struct that implements `IShape` (`slang/sdf/core.slang`): its `Params`, the box that holds it, and
its value at a point.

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

- `eval<R>` runs as `float` for marching and `SdfSample` for materials, UVs and motion. The distance must be exact
  or an underestimate.
- **Normals** are the gradient of the distance, which Slang's automatic differentiation works out from `eval<float>`
  (`fwd_diff`, in the generated `mapGradient`) in a release run. A dev run takes them by finite differences of the
  distance instead (`--normals tetrahedral`, the default there), which compile in a fraction of the time and are
  slightly softer at sharp edges; `--normals analytic` gives a dev run the release look. Either way `eval` is
  `[Differentiable]`, and so is every function of the
  file that it passes the point or a value derived from it to, or whose result it adds to one: Slang reports one
  that is not ("derivative cannot be propagated through non-differentiable call"), with its line, and so does the
  running program. A call whose derivative should be dropped goes in `no_diff(...)`. The library's `length`,
  `floor`, `ceil`, `round`, `trunc`, `sign` and `step` replace the core module's, so that they can be called on the
  point: `length` has an exact derivative where the core module's shrinks near zero, and the others a zero one.
- **Fields** of `Params` are `float`, `int`, `uint`, `float2` to `float4` and `Bone`, set by name from C++ (a
  missing or unknown name is an error). A constant that should fold goes in the code.
- **The library** (`import sdf;`): leaves `sdfBox<R>`, `sdfSphere<R>` and the rest (half sizes, then the material
  slot), 2D profiles (`sdfCircle<R>`...) for `extruded` and `revolved`; operations on the value
  (`R.opUnion`, `R.opSmoothUnion`, `R.opSubtract`, `R.opIntersect` and their smooth forms); modifiers that move the
  point give a `Frame` (`rotatedY`, `mirrored`, `repeatedPolar`, `twisted`, `bent`...): evaluate the part at `f.p`,
  then `f.apply(r)`. `displaced`, `rounded` and `onion` change a value. `reaches(p, box, r)` lets a union skip a part
  that cannot be nearer than what it has, which keeps many-part shapes cheap.
- **Own math**: `R.leaf(d, slot)` takes a distance the file works out itself, painted with a slot, and
  `R.leafUv(d, slot, uv)` gives it a `SurfaceUv` as well. Its normal comes from automatic differentiation like any
  other part's, so the math need only be `[Differentiable]`.
- **Imports**: a file can import a file beside it, or an object's shape file by name (`import fluted_column;`).
- **Live editing**: a saved file compiles in the background while the program runs, and the frames draw the
  shapes from before until it is done. An error shows on screen with Slang's file, line and column, and leaves the
  shapes as they were.

A shape can also be written in Slime (`slime/docs/SKILL.md`), a small S-expression language in which a shape is a
function of a point that gives its signed distance, a profile the same in 2D, a curve a function of `t` and a material
a function of the surface's UV that gives a dictionary. Built-in primitives and operations make these functions, and a
file can write its own, `(fn [p] (- (length p) 0.5))`, which becomes a differentiable Slang function. A `.slime` file
loads like a `.slang` one, and the engine generates its Slang and its bounds: a function's box is found by sampling it,
when the file compiles if it reads only its point, else in the bounds pass. A material whose values vary with the UV
or a Param is worked out per pixel by the shape's generated `surface` function. Its material slots have names, which
the Object gives materials:
`Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"wood", wood}})`. Slot 0 is the fallback, `"default"`,
which a part inside no `paint` is painted with. A Slime shape comes in parts (below), one per shape its unions join
(through `paint`, `translate`, `rotate` and `scale`, which each part takes for its own; up to 32, past which
neighbouring ones share a part), has no shadow shape, and has no compile-time constants an Object sets: a choice between shapes is a bool Param, `(if arched (arch) (square))`, which
compiles both. Loading a `.slime` file writes the `.slang` beside it; `slime chair.slime --slang` prints it.

## A shape in parts

A shape with many parts costs every ray that comes near it the whole shape, and a hit evaluates it four times more
(the normal and the material). A shape can instead come in parts, each with its own box: the renderer culls them one
by one, as it culls Objects, and a hit evaluates only its part. Such a shape implements `IShapeParts`
(`slang/sdf/core.slang`) instead of `IShape`:

```slang
public struct Knight : IShapeParts {
    public struct Params {}
    public static const uint kParts = 10;  // read by reflection

    public static Aabb partBounds(uint part, Params prm) { ... }  // each must hold its part's surface
    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) { ... }
}
```

- C++ never names a part: an Object of the shape takes an entry on the GPU per part, which share its transform,
  values and materials. Every part paints with the shape's slots.
- The shape is the union of its parts, a hard one: what blends, carves or paints across two parts goes in one part.
  A limb that blends into a body can take in the body's piece it joins and be cut back to the blend's reach of the
  limb, the cut inside the body's part (`examples/rig/shapes/mannequin.slang`).
- A rigged shape's part boxes follow their bones (`content/objects/walking_knight/shapes/walking_knight.slang`).
- Changing `kParts` while the program runs needs a restart; the reload says so.
- The knight, the sports car and the walking knight are in parts.

## Rigs

A rig is a skeleton and its clips from a glTF file (`LoadRigGltf`; joints must keep scale 1). A rigged shape has
`Bone` fields in its `Params`, which the Object binds to joints by name, and authors each part where its bone is in
the rest pose:

```slang
BonePoint b = bonePoint(prm.head, p);  // p, taken back to the rest pose
R skull = b.apply(sdfSphere<R>(b.p - prm.head.rest(), 0.12, 1));
```

```cpp
Object hero("Hero", Shape::Load(".../mannequin.slang"), {suit, skin});
hero.Bind("head", "mixamorig:Head");
hero.dynamic = true;
hero.rig = Rig{&asset, /*clip*/ 0};  // the update function advances hero.rig->time
```

Each part is rigid to its bone; the shape joins neighboring bones' parts with `R.opSmoothUnion`, which hides the
joints. `apply` also sets where the surface was last frame, so the upscalers get motion vectors that follow the
bones. The shape's `bounds` moves its parts' rest positions with `Bone.apply`, and runs every frame for the pose
the frame draws. See `content/objects/walking_knight`.

## How it works

- **Scene module** (`src/core/SceneModule.cpp`): Slang reflection finds each shape's struct and the fields of its
  `Params`. The generated `scene` module imports each file, reads an Object's values from the params buffer, and
  switches over the shapes in `mapDist`, `mapMaterial`, `mapGradient` and `mapBounds`. Nothing evaluates a shape
  on the CPU.
- **Frame** (`src/Renderer.cpp`, `slang/`): a bounds pass calls each shape's `bounds`, or each part's (at load and
  when a static Object's values change; every frame for dynamic ones), a GPU-built BVH over the static Objects'
  boxes (a box per part), per-tile Object lists and start depths, sphere tracing, PBR shading with soft shadows and ambient occlusion, the mirrors' reflections (csReflect), the transparent Objects
  over that (csTransmit), then DLSS or FSR 3.1 and a present pass (tone mapping, haze, grading).
- **Compile cost**: DXC is nearly all of it, and it grows with the scene's code times its call sites: each call of
  `mapDist` or `mapGradient` in a kernel compiles every shape again, so the march kernels make their calls from loops
  (the sun and the point lights' shadows through one `softShadow`, a normal and its motion through one gradient), and
  a dev run leaves the gradient out (tetrahedral normals). Compiled
  shaders are cached in `build/<preset>/cache` by their inputs, so a second start with the same shapes compiles
  nothing. A package (`editor_package`) has a cache of its own, filled when it is made by running the program with
  `--precompile`.

## Tests

`build\release\bin\sdf_engine_tests.exe`. Besides the CPU tests, `tests/GpuShapes.h` evaluates shapes on the GPU:
distances, slots, gradients against finite differences, bone parts, and that every shape's bounds hold its
surface.

## Layout

```
src/core/         scene, shapes, rigs, math, the scene module's generation; no D3D12
src/              renderer, GPU resources, upscalers, app (the sdf_engine library)
slang/            Slang: sdf/ (what shapes are written with, and the built-in primitives), march/, accel/, shade/,
                  post/; common/Shared.h is shared with C++
content/objects/  the object library: <name>/<name>.cpp, shapes/<name>.slime or .slang, textures/
slime/             Slime: the shape language's reader, evaluator, Slang generator, slime.exe and its tests
editor/           the Slime editor (EDITOR.md)
examples/         scenes for the editor (hall/: hall.json, its shapes and textures); _viewer/, out of the build
tests/            doctest
```

## Limits and what is next

- **Cost follows the shape under each pixel.** A shape with many parts should come in parts (above), and `reaches`
  culls within a part. Dynamic Objects' entries have BVHs of their own, rebuilt every frame. A shadow ray's list
  holds 16 entries, and a tile's list the nearest 64 (the stats window's "Cone list size"): a tile that sees more
  drops the farthest.
- **A shape file edit recompiles the scene module** for every pass (a few seconds to tens of seconds on the
  larger examples); value edits never compile.
- **Lighting is direct light plus sky**: no bounce light, no refraction, and only mirrors (roughness 0) reflect the
  scene. This is a choice, for performance.
- **Next**: the editor, in [EDITOR.md](EDITOR.md).
