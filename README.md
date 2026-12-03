# SDF Engine

A real-time renderer for scenes made of signed distance fields (SDFs), on Windows and Direct3D 12. Shapes are
written in Slang, from a library of primitives, modifiers and smooth operations or from any shader math, and
scenes are built from them in C++. The renderer sphere-traces them in compute shaders, shades them with physically
based materials under an HDR sky, and upscales the result with DLSS or FSR.

![The Hall example](resources/ss.png)

## Getting started

Requires Windows, a D3D12 GPU (developed on an RTX 4070) and the MSVC build tools. Dependencies are fetched at
configure time.

```
scripts\build.cmd release
build\release\bin\hall.exe
```

In VS Code, F5 builds and asks which example to run. In a running example, F1 walks (Source movement), F2 walks in
third person and F3 flies (WASD, Q and E): every example runs a `PlayerController` (`src/PlayerController.h`) in its
update function, with a capsule body of its own and an avatar Object. Escape releases the mouse and holds the camera still; Escape again takes
the mouse back. Every example takes the options listed in `src/Engine.h`, such as `--size 1920x1080`, and
`--frames n --capture dir` for a scripted run: it steps a fixed sixtieth of a second and takes no input, so it
draws the same frames every time. `--capture-frames dir` saves every frame of it instead (`frame_00000.bmp`...), for a
60 fps video: `ffmpeg -framerate 60 -i dir/frame_%05d.bmp -c:v libx264 -crf 16 -pix_fmt yuv420p shot.mp4`.

To ship one, `scripts\build.cmd release wall_package` makes `build\release\package\wall\`: a folder that runs
on another Windows machine with a D3D12 GPU, with the program, its DLLs (the MSVC runtime too), the shaders,
textures and shape files, and its shaders compiled and its scene baked in its `cache/` (layout in
`src/core/Paths.h`). `packages` makes every example's. Run from a package, a program is a release run: no shape
file watching, stats window or debug views (`--dev` gives them back).

The examples, in [`examples/`](examples/README.md): `hello` (a few objects and a lamp), `hall` (the reference
scene, a furnished hall), `courtyard` (a castle courtyard), `city`, `gallery` (every primitive, modifier and
operation), `rig` (a mannequin following a glTF skeleton) and `materials`.

## A scene

A program builds a `Scene` in C++ and hands it to `RunApp`, with a function that runs once per frame:

```cpp
#include "Engine.h"

int main(int argc, char** argv) {
    Scene scene;
    uint32_t stone = scene.AddMaterial(Plain("Stone", {0.55f, 0.53f, 0.5f}, 0.8f));
    Object floor("Floor", Primitives::Box({20, 1, 20}), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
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
  roughness. `hello`'s gold ring is one.
- **Transparency**: a material with `transmission` (glTF's, with `attenuationColor` and `attenuationDistance` for
  absorption) makes its Object transparent. The camera sees through it one layer deep, in a straight line (light does
  not bend): what is behind keeps what the surface does not reflect, tinted, and darkened by the thickness the ray
  crosses. A static transparent Object's shadow is tinted, in the bake; a dynamic one casts none, unless its shape has
  a shadow shape, which casts a whole shadow. `hello` has a glass ball, and the slime is half see-through jelly.
- **Dynamic** Objects can be moved every frame, and are left out of the baked sun shadows and ambient occlusion,
  which a static Object is in: their sun shadows and occlusion are traced live.
- **Collision**: an Object collides as the boxes, balls and capsules in `colliders`, which become a static Jolt body. They
  are declared in C++, not taken from the shape. A dynamic Object's body follows it wherever update moves it, and
  pushes the player out of its way. A **kinematic** Object (`kinematic`, which needs `dynamic` and colliders) is
  simulated by Jolt: it falls, bounces and tumbles, and the engine places the Object where its body is each frame.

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
  shapes as they were. A static Object's baked light stays as it was until the next start.

A shape can also be written in SEAL (`seal/docs/seal.txt`), a small S-expression language of primitives,
operations and modifiers: a `.seal` file loads like a `.slang` one, and the engine generates its Slang, its bounds and
its parts. Its material slots have names, which the Object gives materials:
`Object("Chair", Objects::LoadShape("chair"), MaterialNames{{"wood", wood}})`. Slot 0 is the fallback, `"default"`,
which a part inside no `materialize` is painted with. A `.seal` file's defconsts are set per Object,
`tree.constants = {{"kind", 1}}`, and each set of values compiles a variant of its own. Loading a `.seal` file writes
the `.slang` beside it; `seal chair.seal --slang` prints it.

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
- The knight, the sports car, the walking knight, the mannequin and the courtyard's wing are in parts; `ACCEL.md`
  has what it measured.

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
the frame draws. See `examples/rig`.

## Sound

Sound plays through XAudio2 (`src/Audio.h`), heard from the camera: each sound is panned by where it is and turned
down with its distance (`SoundGain` in `src/core/Sound.h`: full within `reference`, half as loud at each doubling past
it, silent at `range`). Walls do not muffle it yet.

```cpp
Object fountain("Fountain", Shape::Load(...), {stone});
fountain.sounds = {{.file = "water.ogg", .loop = true, .offset = {0, 1, 0}, .reference = 2, .range = 25}};

RunApp(argc, argv, scene, {.title = "Garden", .music = "theme.ogg"}, [&](Frame& frame) {
    if (landed) frame.audio.Play(Objects::WalkingKnightStep(n), knight);  // follows the knight while it plays
});
```

The wall torch crackles (its builder gives it the sound), and the wall example plays a knight's step at each foot as
it lands, found in the run by `Footfalls` (`core/Rig.h`).

- **Files**: `.ogg` or `.wav`, in the example's `sounds/` folder (read as they are, copied into a package's `sounds/`),
  or `<object>/<file>` for one in `content/objects/<object>/sounds/`. A sound on an Object is played mono.
- **An Object's sounds** (`Object::sounds`) start with the scene, looping ones each at their own point in the file,
  and follow the Object as it moves.
- **One-shots**: `frame.audio.Play(sound, object)` or `PlayAt(sound, point)`. One out of range is not started, nor one
  past the 64 already playing.
- **Music** belongs to the program, not the scene: `AppSettings::music` starts it before the loading screen, and
  `frame.audio.PlayMusic` / `StopMusic` change it with a cross-fade. It streams on its own thread (`.ogg` only), so it
  plays on while a scene loads.
- `--mute` runs without sound; a precompile has none.

## How it works

- **Scene module** (`src/core/SceneModule.cpp`): Slang reflection finds each shape's struct and the fields of its
  `Params`. The generated `scene` module imports each file, reads an Object's values from the params buffer, and
  switches over the shapes in `mapDist`, `mapMaterial`, `mapGradient` and `mapBounds`. Nothing evaluates a shape
  on the CPU.
- **Frame** (`src/Renderer.cpp`, `slang/`): a bounds pass calls each shape's `bounds`, or each part's (at load and
  when a static Object's values change; every frame for dynamic ones), a GPU-built BVH over the static Objects'
  boxes (a box per part), per-tile Object lists and start depths, sphere tracing, PBR shading with soft shadows, the mirrors' reflections (csReflect), the transparent Objects over that (csTransmit), baked sun visibility and ambient
  occlusion for the static Objects (in bricks: only those near their surfaces keep samples, `src/core/SunVisibility.h`), then DLSS or FSR 3.1 and a present pass (tone mapping, haze, grading).
- **Compile cost**: DXC is nearly all of it, and it grows with the scene's code times its call sites: each call of
  `mapDist` or `mapGradient` in a kernel compiles every shape again, so the march kernels make their calls from loops
  (the sun and the point lights' shadows through one `softShadow`, a normal and its motion through one gradient), and
  a dev run leaves the gradient out (tetrahedral normals). Compiled
  shaders are cached in `build/<preset>/cache` by their inputs. The `<example>_precompile` targets (all of them:
  `precompile`) fill it at build time by running the program with `--precompile`, which also bakes the sun and
  point light visibility (`sun_*.vis`) there, so its first start reads both; a shape file changed since compiles,
  and a changed scene bakes, at start as before. A package (`<example>_package`) has a cache of its own, filled
  the same way when it is made.

## Tests

`build\release\bin\sdf_engine_tests.exe`. Besides the CPU tests, `tests/GpuShapes.h` evaluates shapes on the GPU:
distances, slots, gradients against finite differences, bone parts, and that every shape's bounds hold its
surface.

## Layout

```
src/core/         scene, shapes, rigs, collision, math, the scene module's generation; no D3D12
src/              renderer, GPU resources, upscalers, audio, app (the sdf_engine library)
slang/            Slang: sdf/ (what shapes are written with, and the built-in primitives), march/, accel/, shade/,
                  post/; common/Shared.h is shared with C++
content/objects/  the object library: <name>/<name>.cpp, shapes/<name>.slang, textures/
examples/         programs built on the engine, each with its own shapes/ and textures/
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
  scene. The sun is baked
  and cannot move. This is a choice, for performance.
- **Next**: the steps to game development are in [ROADMAP.md](ROADMAP.md).
