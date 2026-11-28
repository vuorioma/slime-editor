# Shapes in Slang

Status: steps 1 to 6 are built (2026-11-28). Step 7, the editor demo, is not. "What was built" at the end lists
where the result differs from the plan below.

A plan to replace the C++ node tree (`Sdf`, `Shapes::`, `.sdf` object files) with shapes written in Slang.
Every Shape names one `.slang` file. That file holds the shape's distance function and its bounds, and it
can use any shader math. C++ still builds the scene, places Objects (= Shape + Materials + Transform), gives slots their materials and sets
parameter values. Nothing evaluates a shape on the CPU.

## A shape file

```slang
// content/shapes/blob.slang: a rounded box with a ball resting in its top. Slot 0 is the box, slot 1 the ball.
import sdf;

public struct Blob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }

    // Local space, at these parameters. Must contain the surface; it need not be tight.
    public static Aabb bounds(Params prm) {
        float r = prm.radius;
        return Aabb(float3(-max(0.5, r), 0, -max(0.5, r)), float3(max(0.5, r), 1 + 2 * r, max(0.5, r)));
    }

    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = sdfBox<R>(q, 0.5, 0.1, 0);
        R ball = sdfSphere<R>(q - float3(0, 0.5 + prm.radius, 0), prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
```

The contract (`IShape` in `shaders/sdf/core.slang`):
- **`Params`** holds every value C++ can set, read from the Object's span of the params buffer. All of them
  are live: changing one never compiles. Constants that should fold go in the code or in `static const`.
- **`bounds(Params)`** returns the local box that contains the surface.
- **`eval<R>(p, Params)`** runs once per kind of evaluation, as it does today: `float` for marching,
  `SdfSample` for materials, UVs and motion, `SdfGrad` for normals. A leaf takes its slot, which picks from the
  Object's material list when it is placed, as now.

## Decisions

1. **Bounds**: every file has a `bounds` function. It runs on the GPU (see Bounds below).
2. **Per-part culling** is a library helper the author calls, like the `CulledUnion` node:
   `if (reaches(p, partBounds, r)) r = R.opUnion(r, part<R>(p, prm));`. The part's bounds function serves
   both the helper and `bounds`.
3. **Distance correctness**: every shape is assumed to be exact or an underestimate. `DistanceFactor` is
   dropped. A library warp (twist, bend, displace, noise) takes its correction factor as an argument.
4. **Physics** uses Jolt primitives declared on the Object in C++ (`object.colliders = {Collider::Box(...)}`),
   never the shape. Mesh sampling goes away. Colliders can follow params, because C++ sets both.
5. **The gizmo** is a Slang editor: it shows one shape, recompiles it on each change, draws its bounds and
   exposes `Params` as sliders through reflection.
6. **No CPU path.** Slang's CPU target is not used. Everything that used to read the node tree on the CPU
   either runs on the GPU or comes from C++.

## How the engine uses it

- **Params**: Slang reflection gives the field names, types and offsets of `Params`. C++ sets values by name
  per Object (`shape->params["radius"]`); a missing or unknown name is an error. The existing params buffer
  and `Pose.params` carry them; a generic `loadParams<P>()` reads the struct.
- **Scene module**: `GenerateSceneModule` shrinks to glue: one `import` per file, plus a case in `mapDist`,
  `mapMaterial` and `mapGradient` that binds the pose and calls `Blob.eval<R>(p, loadParams<Blob.Params>())`.
  There is one entry per file. Objects of the same file always share it, whatever their values.
- **Bounds**: a small compute pass that the glue also generates calls each Object's `bounds` and writes its
  world box into `GpuObject`.
  - Static Objects: the pass runs at load and after a param change, and the boxes are read back. The CPU
    builds the BVH from the readback, so the load waits one readback.
  - Movable and rigged Objects: the pass runs every frame on the GPU, after the transform and bones upload.
    The march reads those boxes directly, so they are never a frame late.
  - Rigged shapes evaluate `bounds` with the pose bound. That replaces clip-bounds fitting.
  - The CPU uses the last readback for scene-wide bounds such as the shadow range, padded.
- **Gradients**: the library leaves give analytic gradients through `SdfGrad`, as today. Raw math in a file
  goes through `sdfRaw<R>(d, slot)`, which marks the gradient unknown. The mark follows the value through
  every operation and modifier, and where a hit's gradient is unknown the march takes the normal by
  tetrahedral finite differences of the distance. Measured in step 5 (`examples/rawmath`, 21 blobs filling
  the frame at 2560 x 1920, RTX 4070):

  | Normals for raw math | March | `csMain` cold compile | Normals view against the library's |
  |---|---|---|---|
  | library leaves (analytic, the reference) | 1.05 to 1.12 ms | 0.52 s | |
  | `sdfRaw`, finite differences | 1.07 to 1.15 ms | 0.42 s | mean difference 0.15 of 255 |
  | Slang autodiff (`bwd_diff` per part) | 1.01 to 1.11 ms | 0.60 s | identical |

  The frame times are the same within the noise of a run: normals are taken once per pixel, and the march
  is what a frame costs. Finite differences were picked as what the engine does, because they need nothing
  from the author and work for any math. Autodiff needs every distance written as a `[Differentiable]`
  function of the point with its other arguments `no_diff`, and grows the code by a sixth. It stays open
  to a file that wants exact gradients: the file calls `bwd_diff` itself and gives the result to
  `R.leafGrad`, as `examples/rawmath/shapes/ad_blob.slang` does, and the engine needs to know nothing of it.
- **Rigs**: a library helper maps the point into a bone's rest frame and sets the motion
  (`BonePoint b = bonePoint(i, p); ... r = b.apply(r);`), replacing `BoneTransform`.
- **Hot reload**: unchanged from step 2b. The FileWatcher, the background compile, the pipeline swap and
  error reporting all stay; errors now come from Slang diagnostics, with file, line and column.
- **Baking**: unchanged. A static Object whose params change shows a stale bake, so mark it movable instead.

## What goes away, what stays

- **Goes**:
  - `core/Sdf.{h,cpp}` (the node tree, its CPU evaluator, `Bounds`, `DistanceFactor`)
  - `core/ShapeFile`, `core/LiveParams` and most of `core/SdfCodegen`
  - the `Shapes::` C++ library (ported to `.slang` files)
  - mesh collision in `Physics.cpp`
  - `FitClipBounds`
  - `Scene::EntryFor`, `ChangesCode` and `RebuildLive`
  - their tests
- **Stays**:
  - the node structs in `shaders/sdf/` (wrapped as functions such as `sdfBox<R>`), `ISdfValue` and the three
    evaluations
  - slots, the params buffer, `Pose`
  - the FileWatcher, async compile and swap
  - the timing mode
  - roadmap step 3. Compile cost is still DXC times call sites. Param edits stop compiling entirely, but a
    file edit still rebuilds the scene module.

## Steps

1. **The contract and the library.** `IShape`, function forms of every primitive, modifier and operation,
   `reaches`, `bonePoint`, `loadParams`. Port `table` and `blob`.
2. **Load Slang shapes beside the node tree.** Reflect `Params`, generate the glue, lay out params from
   reflection. An Object can be either kind, so hello renders with the ported shapes and the captures are
   compared against the node-tree ones.
3. **GPU bounds.** The bounds pass, the readback for the BVH, per-frame boxes for movable and rigged Objects.
4. **Colliders in C++.** Jolt primitives on the Object; remove mesh sampling.
5. **Gradients for raw math.** Measure autodiff against tetrahedral on a shape written without the library,
   and pick one.
6. **Port everything.** `Shapes::`, the examples, the rigs. Then delete the node tree and its CPU code, and
   rewrite the tests against the GPU, rendering captures and reading bounds back.
7. A demo for the live shader editor. Not built yet.

## Open questions

- **Rig authoring.** Rigs place parts on bones from C++ today. Does that move into the shape's Slang file,
  with the bone count checked against the rig through reflection?
  Answer:  The sdf file is responsible for computing how each bone transforms the shape. You bind a skeleton to an object at runtime and pass
  down the transform as parameters.
- **Collider placement.** Should colliders be written in the shape's file as data, for example a
  `static const` list that reflection exposes, so the shape and its collision sit together? That would cost
  them the ability to follow params.
  Answer:This is a later step but we could add a bake step for the distance field, then pass it to Jolt as a triangle mesh.
  But i'd rather start by restricting to bounding box primitives in jolt.

## What was built

Where the result differs from the plan above, or settles something it left open:

- **The C++ side.** A `Shape` is the file. An Object is made from a `ShapeComponent`: the Shape, the values of
  its `Params` (`shape->params["radius"] = 0.6f`) and its bone bindings. `content/shapes/Shapes.h` has a
  function per library shape that names the file and fills in the values (`Shapes::Box({20, 1, 20})`).
- **Reading Params.** There is no generic `loadParams<P>()`. The glue has a generated function per file that
  reads each field from the params buffer, in declaration order, one 32-bit value per component. Fields are
  `float`, `int`, `uint`, `float2` to `float4` and `Bone`.
- **Modifiers.** A modifier that moves the point gives a `Frame` (`rotatedY`, `mirrored`, `repeatedPolar`,
  `twisted` and so on): evaluate the part at `f.p`, then `f.apply(r)`, as `bonePoint` does. Moving a part is
  `p - offset`. The generic node structs (`Transform<T>`, `Union<A, B>`) are gone, and the leaf structs are
  internal, so a shape file is free to call its struct `Box`.
- **Imports.** A shape file can import a file beside it or one of `content/shapes` by name
  (`import fluted_column;`). The engine reads those files itself, so they are watched and cached like the rest.
- **Rigs.** Bones are `Bone` fields of `Params`, bound to joints by name in C++
  (`shape->Bind("hips", "mixamorig:Hips")`). A `Bone` gives its rest position and its matrices; the rest poses
  ride in the poses buffer after the two frames' matrices.
- **Colliders.** `object.colliders = {Collider::Box(size, center, rotation)}`, boxes only.
- **Bounds on the CPU.** For a movable Object the CPU reads back the box in the shape's own space, a few
  frames late, and places it with the Object's current transform, grown by a tenth and 5 cm. A static
  Object's box is read back when it is computed.
- **Slots.** The scene cannot know which slots a shape's code paints with, so it no longer checks them: a
  slot past the Object's materials shows its last one.
- **Scripted runs.** With `--frames`, a run steps a fixed sixtieth of a second, takes no input and flies the
  camera, so its captures repeat. The picture test (`tests/CaptureTests.cpp`) relies on it.
- **Tests.** `tests/GpuShapes.h` evaluates shapes on the GPU for the tests: distances, slots, gradients
  against finite differences, bone parts, and that every shape's bounds hold its surface.

Not verified: hello matches its node-tree captures exactly, but the pictures and frame times of the other
ported examples (hall, courtyard, city, gallery, rig, materials) were not compared with the old ones. Two
differences are known. The courtyard wings' battlements are left out: the old scene never showed them, as they
were mirrored from the wrong side of the plane. The bookshelf's books are picked by a hash in the shader
instead of `std::mt19937`, so they are not the same books.
