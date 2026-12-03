# Distant objects

The goal: a scene shows thousands to a million copies of a few shapes, most of them far off (a forest to the
horizon, a city seen from a hill, a crowd in a stadium) at 120 fps on the RTX 4070, 2560 x 1421 with DLSS. That is
8.3 ms a frame for everything. Distant copies should cost about 1.5 ms all together, whatever their number.

The plan: shapes stay as they are, but a copy is drawn three ways by how big it is on screen. A copy that covers a
lot of pixels is marched as today. A smaller one is not marched at all: it is **splatted**, drawn from a picture of
its shape baked from many directions (an **impostor**) into a depth buffer that the march then stops at. A copy
under a pixel is a stochastic dot that DLSS averages over frames. The copies come in **instance sets**: one Object
as a template and a buffer of transforms, which the CPU never walks per frame.

## What stops it today

Read from the code, 2026-12-01:

- **Every copy is a full Object.** `App.cpp` compares every Object's colliders and Params each frame (the loop
  after `spawns.changes.clear()`), each has strings, a map of Params, materials and an optional rig, and each takes
  a 96-byte `GpuObject` per part. A million Objects is a million of each, and the frame loop alone would be
  milliseconds.
- **A tile keeps the nearest 64 entries** (`kMaxTileObjects`). A tile at the horizon of a forest sees hundreds of
  trees and drops the farthest, so distant ones vanish there, and which ones vanish changes as the camera moves.
- **Distance.** `maxDistance` is 100 m by default (1000 m on the slider). A ray to the horizon of a scattered field
  grazes box after box: every step walks the tile's list, and each near miss takes a short step, so rays run out of
  their 150 steps and show sky where the trees are.
- **A far hit costs as much as a near one.** A tree four pixels tall still takes the march steps, three or four
  more evaluations for its normal and one for its material, and its shadow and AO rays.
- **Sub-pixel copies alias.** A shape thinner than a pixel is hit by some rays and missed by others, and shimmers.
- **The bake walks the static Objects as a flat list** (`kSourceStatic`), which is no good past a few thousand,
  and its memory cap coarsens big scenes already (see the light bake's notes).

## The three tiers

A copy's tier comes from the size of its box on screen, in pixels of the render size (not its distance, so a wide
field of view or a low resolution moves copies to the cheaper tiers sooner). The bounds are settings:

| Tier | On screen | Drawn by | Costs |
|---|---|---|---|
| **Near** | above ~48 px | an entry, marched, shaded and shadowed as today | as today, for the few hundred near copies |
| **Far** | ~1.5 to 48 px | an impostor splat into the visibility buffer; shaded from the impostor | its pixels, a few texture reads each |
| **Dot** | under ~1.5 px | one pixel, written with the chance its box covers it | one thread |

Copies hidden behind what was in front last frame are culled before any of this (occlusion against last frame's
depth), so most of a forest seen from inside it costs a box test.

Between near and far there is a band (say 40 to 56 px) where a copy is in both, and each pixel picks one by a hash
of the pixel and the frame, weighted by where the copy is in the band. DLSS blends the two over frames, so a copy
fades from impostor to SDF instead of popping. Far and dot are blended the same way.

## Instance sets

```cpp
Object pine = Objects::Pine(scene);        // shape, values, materials: the template
InstanceSet& forest = scene.AddInstances(pine);
for (const Transform& t : Scatter(...)) forest.Add(t);   // position, rotation, uniform scale
forest.tint = {.hue = 0.04f, .value = 0.1f};             // optional per-copy variation from a hash of its index
```

- A copy is 32 bytes on the GPU: position, rotation as a packed quaternion, scale, its set and a seed. A million is
  32 MB. All copies of a set share the template's shape, Params values and materials: different values are another
  set (another impostor).
- **Static by default.** The transforms are uploaded once and sorted into clusters of 64 by Morton code at load, each
  with its box. A set can be **dynamic**: update writes ranges of its transforms (a crowd walking), and its
  clusters' boxes are refitted on the GPU.
- The CPU sees the set as one thing: no per-copy loop in the frame, no per-copy `Object`.
- What a set is not, at first: rigged (a copy is one rigid shape; see Later), kinematic, or a source of sounds.
  Colliders: open question 2.

## The frame

New passes come before the tile pass; the march and shading change only at the edges.

1. **Cull clusters** (one thread per cluster: 16k for a million copies): frustum, distance (the splat pass's own
   far distance, kilometers, apart from the march's `maxDistance`), and occlusion against a depth pyramid of last
   frame's depth, reprojected. Survivors go to a list.
2. **Classify copies** (one thread per copy of a surviving cluster): frustum and occlusion again for the copy's own
   box, then its size on screen sends it to the near list, the far list, the dot list, or two of them in a band.
3. **Promote near copies.** Each near copy becomes entries (`GpuObject`s, one per part) written by the GPU after the
   dynamic Objects', and a BVH over them is built each frame with the existing builder (bvh.slang), up to a cap
   (say 4096 copies). The tile pass walks it as a third tree, and `objectsDistance` (kSourceAll, shadows, AO) a
   third too. From there a near copy is an entry like any other: normals, materials, motion vectors, mirrors.
4. **Splat** (below) the far and dot lists into a visibility buffer: 64 bits a pixel, depth above and the copy's
   index below, written with `InterlockedMax` (64-bit typed atomics, Shader Model 6.6, which the 4070 has).
5. **Tile depth and march** as today, except a primary ray's `tEnd` is the splat's depth where the pixel has one:
   rays stop at the forest instead of grazing through it. The march's `maxDistance` then only needs to reach what is
   marched (near copies, the ground, big Objects).
6. **Shade splats.** A pixel whose ray reached the splat depth is shaded from the impostor: normal, slot and depth
   give the position and the material (the material code is the same `MaterialSet` path, at a coarse texture mip),
   then the sun, the sky and the lights. Its depth and motion vector go to DLSS like a marched pixel's (a static
   copy moves only with the camera; a dynamic set's copies keep last frame's transform for theirs).

### Impostors

Baked per shape and Params values (as a light bake is per scene), on the GPU at load, kept in `cache/` by their
inputs like the shaders and the `.vis` files, and made by `--precompile` for packages.

- **Views**: an octahedral atlas, say 8 x 8 directions over the sphere, each view 64 x 64 texels (a setting per
  set: a tree seen from below needs the lower half, a rock does not). Each view is the shape marched
  orthographically in its own space, by a kernel that calls the existing `mapDist`, `mapGradient` and
  `mapMaterial`: no new code per shape.
- **Per texel**: depth from the view's plane (16 bits), normal (octahedral, 2 x 8 bits), the two material slots and
  the blend between them, and the shape's own ambient occlusion (8 bits). About 8 bytes, 2 MB a shape at the sizes
  above, with mips. Materials are looked up at shading time, not baked, so sets with other materials share the
  impostor, and textures stay the material's.
- **The splat** of a far copy: its box projected to a screen rectangle; for each pixel, a ray in the copy's space
  read against the nearest view (parallax by the stored depth, a few steps), giving the depth that goes into the
  atomic. A copy of up to 8 x 8 pixels is one thread; a bigger one is split into 8 x 8 blocks in a work queue that
  a second dispatch drains, so a 48-pixel tree is not one thread's 2304 pixels.
- **Which view**: the nearest to the direction from the camera, picked per frame with a jitter between the three
  around it, so the view changes blend over frames instead of popping.
- A **dot** reads the impostor's last mip (its mean color and coverage) and writes one pixel with that chance, using
  a hash of the copy and the frame.

### Light on distant copies

- **Sun shadow onto a splat**: the baked visibility where the bake reaches, else none (the sun's direct light, times
  the impostor's own occlusion). No live shadow rays for splats.
- **Shadows cast by splats**: near copies are entries, so they are in the bake (static sets) or traced live
  (dynamic ones) like Objects. Far copies cast none onto each other or the ground, at first. Later: splat the
  copies from the sun into a shadow map with the same pass, which gives far shadows for the cost of a second splat.
- **The bake**: a static set's copies are static, so the bake must see them; it walks a BVH (the clusters') instead
  of the flat static list.

## Budget

Estimates to measure, at 1707 x 947 (DLSS quality of 2560 x 1421), a million copies, most of them out of view or
hidden:

| Pass | Estimate |
|---|---|
| Cull clusters (16k) | 0.02 ms |
| Classify copies (up to 1M, 32 MB read) | 0.1 to 0.2 ms |
| Promote near copies, build their BVH (4096) | 0.05 ms |
| Splat far and dot (overdraw ~3 over the covered pixels) | 0.3 to 0.5 ms |
| Shade splats | 0.2 to 0.4 ms |
| **Distant copies, all together** | **under 1.5 ms** |

The march should get cheaper where splats cover the screen, since its rays stop at them.

## Steps

One commit each, measured against the step before on the benchmark example. Each keeps the image of every other
example unchanged (captures compared).

1. **The benchmark.** `examples/forest`: a ground, and N copies of a few shapes (a tree, a rock, a lamp post from
   `content/objects`) scattered over 10 x 10 km, `--count 1000|100000|1000000`, cameras on the ground, on a hill and
   in the air. Measured on today's path with plain Objects as far as it goes (1000, 10000), to show what breaks
   and where.
2. **Instance sets, near tier only.** `Scene::AddInstances`, the copies buffer and its clusters, promotion of every
   copy in range to entries by the GPU (no far tier yet, a fixed cap), the third BVH in the tile pass and
   `objectsDistance`, the bake through a BVH. The forest at 1000 copies looks as with Objects and the CPU frame
   no longer grows with N.
3. **Culling and tiers.** Cluster and copy culling with the depth pyramid, classification by size, and a "Tiers"
   debug view (a color per tier, and the band). Far and dot copies are counted but not drawn.
4. **Impostors.** The bake per shape and values, its cache, a debug view of a set's atlas, and a GPU test
   (`tests/GpuShapes.h`) that the impostor's depth and normal match the shape's within a texel.
5. **Splats.** The visibility buffer, the far splat and its work queue, `tEnd` for primary rays, the splats'
   shading, depth and motion vectors. The forest at a million copies.
6. **Dots and transitions.** The dot tier, the bands, the view jitter. Checked with `--capture-frames` and
   `--orbit` videos for popping and shimmer.
7. **Light.** Baked sun onto splats, the impostor's AO, the tint per copy.
8. **Docs.** README (a section like "A shape in parts"), GLOSSARY (Instance set, Impostor, Splat, Tier), and what
   the steps measured, here.

## Open questions

1. **Plain static Objects in the far tier too?** A building 2 km off is marched today. With an impostor per Object
   (per shape and values), any static Object could be splatted when small: the city would gain the most. It costs
   an impostor per distinct shape and values, which most scenes have few of. Proposed: yes, as a step after 5.
2. **Colliders for copies.** A million static Jolt bodies is a lot of memory. Proposed: a set's colliders are
   optional and become Jolt bodies only within a radius of the player, added and removed as it moves.
3. **Animated copies** (a crowd of walking knights). Not in these steps: near copies could follow a rig (entries
   with poses), but far ones would need an impostor per clip frame. Proposed: later.
4. **Impostor size**: 8 x 8 views of 64 x 64 (2 MB a shape) as the default, or more?
5. **Far shadows** (the sun-view splat): in these steps or later? Proposed: later.
6. **The bands**: 48 px and 1.5 px are guesses. Proposed: settings in the stats window, tuned on the forest.

## Later

- Cluster impostors: past a few million copies, a far cluster of 64 copies is splatted as one baked picture.
- Rigged copies with an impostor per clip frame.
- Far shadows from a sun-view splat.
- Plain dynamic Objects in the far tier (an impostor per values is too many when they change every frame; a far
  Object whose values change could keep its last impostor).
