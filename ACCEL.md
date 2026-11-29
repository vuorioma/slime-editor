# Shape parts

A shape with many parts costs every ray that comes near it the whole shape, at every step, and every pixel that hits
it the whole shape four times more: three for the normal (`mapGradient`) and one for the material (`mapMaterial`).
`reaches` skips a part whose box is farther than the nearest so far, but it runs inside the shape at every step.

The plan: a shape may declare **parts**, each with its own box and its own distance. The renderer places an entry
per part on the GPU, so the BVH, the tile lists, cone marching, shadow ray lists and the box test of
`objectsDistance` cull parts as they cull Objects today, and a hit evaluates only the part it hit.

## Why, measured

`examples/knight_split` (a prototype, removed in step 3) shows the knight as ten Objects that call its part
functions: the body, the helm, and each side's tassets, pauldron, arm and leg. Its march pass against the knight
as one Object, 2026-11-29, RTX 4070, 2560 x 1421:

| Camera | One Object | Ten parts |
|---|---|---|
| Close-up, shading off, no upscaler | 2.65 ms | 1.69 ms |
| At an angle, 2.7 m, shading off, no upscaler | 1.47 ms | 1.22 ms |
| 4 m, shading off, no upscaler | 1.17 ms | 0.89 ms |
| Close-up, everything on, DLSS | 1.48 ms | 0.87 ms |
| 4 m, everything on, DLSS | 0.59 ms | 0.52 ms |

Tried before and dropped: sparse baked bricks of the distance (each step's fetches cost more than the shape), and a
hand-written conservative outline per shape (no faster: cone marching and `reaches` already skip the open space it
skips, and it does nothing for the steps near the surface or for normals and materials).

## The model: Object, shape, part

- An **Object** places a shape, gives its Params values and maps its material slots to materials. Unchanged.
- A **shape** is a `.slang` file. Unchanged for C++: C++ never names a part.
- A **part** is how the shape file divides itself for culling. It is the shape author's choice, like `reaches`
  today, and it replaces the top-level `reaches` calls.
- **Material slots belong to the shape**, as now: every part paints with the shape's slots, and every entry of an
  Object reads the Object's one material table (`materialsOffset`). Nothing about materials changes.
- **The shape is the union of its parts**, a hard one (`min`). A smooth blend, a carve or a decal across two parts
  is not possible: what blends goes in one part. Where two parts meet, the nearer one's material shows, as with
  `R.opUnion`.
- A shape without parts is one part: its `bounds` and `eval`, as now.

## A shape file with parts

```slang
public struct Knight : IShapeParts {
    public struct Params {}
    public static const uint kParts = 10;  // read by reflection

    // In the shape's space; each must hold its part's surface.
    public static Aabb partBounds(uint part, Params prm) { ... }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        switch (part) { case 0: return body<R>(p); case 1: return helm<R>(p); ... }
    }
}
```

- `kParts` is a constant, so C++ knows how many entries an Object takes without running the shape. Reflection reads
  it (`getDefaultValueBlob`).
- A shape in parts implements `IShapeParts` instead of `IShape`: it has no `bounds` or `eval` of the whole, which
  nothing needs. The tests take the nearest part as the shape's value. Other shapes still import its part
  functions, as `walking_knight` imports the knight's.
- A change to `kParts` while the program runs needs a restart: the reload says so and keeps the shapes from before.
- Mirrored parts are two parts: `evalPart` takes the side from the part number.

## The renderer

- An Object takes one `GpuObject` per part: its transform, Params, pose and materials, and its `part` and the index
  of its `object`. `GpuObject` grows from 80 bytes to 96.
- Everything that walks Objects walks entries: the bounds pass (`mapBounds(shape, part, pose)`), the BVH over the
  static ones, the movable list, tile lists, ray lists, the sun visibility bake and its key.
- The generated `mapDist`, `mapMaterial`, `mapGradient` and `mapBounds` take the part and pass it on. A shape
  without parts ignores it.
- What is per Object stays per Object: the Object IDs view and anything that reports a hit's Object use `object`;
  colliders, `params` and `movable` are the Object's.
- Motion vectors read last frame's entry, as they read last frame's Object now: entries keep their order between
  frames.

## Steps

1. **Slang and the scene module.** `IShapeParts` (`kParts`, `partBounds`, `evalPart`); reflection; the generated
   functions take a part, which the passes give as 0 until step 2. Shapes without parts compile as before. Tests:
   reflection, the generated source, a shape in parts on the GPU, every shape file still compiles.
2. **Entries.** One `GpuObject` per part in `SceneGpu`, `object` for what is per Object, the bounds pass, BVH,
   lists and bake over entries. Nothing has parts yet, so every picture is unchanged.
3. **The knight in parts.** Its top-level `reaches` become parts. Its arm and leg boxes grow to hold their padding
   (the shoulder's reaches y = 1.49, over the box's 1.46; the hip's 1.075, over 1.03). The bounds test checks each
   part. Measure against the table above; then delete `examples/knight_split`.
   *Done.* In the viewer, at the table's cameras, against the knight as one: 2.50 → 1.68 ms, 1.54 → 1.22, 1.21 →
   0.88; everything on, 1.46 → 0.85 and 0.58 → 0.51. The close-up's picture differs in 0.24% of its pixels by more
   than 8 of 255, single pixels on the shiny plate and the floor's checker edges (rays stop at other points within
   the hit distance), and nowhere in patches.
4. **Rigged shapes in parts.** `walking_knight` and the `rig` mannequin, whose part boxes follow their bones every
   frame (README: "culling inside rigged shapes"). Measure.
   *Done.* The walking knight is 13 parts (the body below the belt, the chest, the helm, each side's upper arm,
   forearm, thigh, shin and sabaton), all joined by a hard union as before. The mannequin is 5 (the body, each arm
   and leg); its limbs blend into the body, so a limb's part takes in the body's piece it joins (the upper spine,
   the pelvis), blends with it and is cut back to the blend's reach of the limb: the cut lies inside the body's
   part. A test checks every part's box through the walk clip. March pass, default cameras, 2560 x 1421, DLSS:
   courtyard 10.0 → 6.9 ms (frame 11.6 → 8.5), rig 4.26 → 2.83 ms. Pictures against the shapes as one, with the
   sun visibility cached for both: the rig differs in 0.05% of its pixels by more than 8 of 255, the courtyard in
   0.6%, small shifts of shading that do not show side by side.
5. **The other many-part shapes** where it measures faster (the courtyard's buildings, the sports car), and the
   README.
   *Done.* The sports car is 9 parts (the body, the interior, the rear wing, each mirror, each wheel). Its
   interior's and front wheels' boxes, which `reaches` culled them by, did not hold them: the top of the rear
   bulkhead was cut off behind the seats, and now shows. In the viewer, shading off and no upscaler, at a front
   corner, the side and 8 m: 6.47 → 5.31 ms, 6.79 → 5.16, 2.16 → 1.95; everything on, with DLSS: 3.49 → 2.96,
   3.72 → 2.98, 1.34 → 0.99. The courtyard's wing is 2 (its walls, its roof): the courtyard's march 6.86 → 6.60 ms.
   The gatehouse and the tower each cull one or two large pieces and were left as they are. In the courtyard, the
   hedges near the knights differ between two runs of the same build, in blocks: that is not the parts.

## Risks

- **Movable entries are scanned, not culled by a BVH.** Two 22-part mannequins are 44 entries in the movable list,
  which shadow ray lists, AO and overflowing tiles walk linearly. Tile lists still filter primary rays. If it
  shows, the movable entries get a BVH of their own, rebuilt each frame.
- **Shadow ray lists hold 16 entries** (`kRayListMax`). Two walking knights are 26, so a shadow ray that passes
  both searches every Object at each step, as it did before ray lists. Correct, but slower where it happens.
- **Tile lists hold 63 entries.** A tile that sees more falls back to the BVH. A scene of 50 Objects at 10 parts
  each is 500 entries, but a tile sees few of them.
- **Seams**: a part's box that does not hold its surface cuts the surface off, where `reaches` only made it a little
  wrong. The bounds test catches it per part.
