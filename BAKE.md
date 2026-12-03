# Light bake

The bake stores what static Objects do to light, so it doesn't have to be traced every frame. It records ambient
occlusion, the sun's shadow, the shadows of lights marked `baked`, and the light from emissive static Objects. Dynamic
Objects are never baked. They get live rays on top of the bake.

The code lives in `src/core/SunVisibility.h/.cpp` (format, budget, cache file), `src/SceneGpu.cpp` (`InitSunVisibility`,
`ContinueBake`, `FinishBake`) and `slang/march/march.slang` (the bake kernels and shading). This file describes the
code as of 2026-12-02. Bake version: `kSunVisibilityVersion = 21`.

## What gets baked

| Light | Baked | Live every frame |
|---|---|---|
| Ambient occlusion | the static Objects' distance (AO distance) | dynamic Objects' distance |
| Sun | shadow of the static Objects (plus tint through glass) | a short ray for the dynamic Objects' shadow; the sun's color is shaded live |
| Point light, `baked = true` | its shadow from the static Objects, in a slot | its light and highlights; one dynamic shadow ray per pixel |
| Directional light, `baked = true` (at most one) | its shadow from the static Objects | its light and highlights; a dynamic shadow ray |
| Emissive static Objects | their light (color and main direction) | nothing |
| Live point and directional lights | nothing: they may move | everything, shadow ray through all Objects |

For lights that are baked, only their **visibility** is stored. Shading still computes their light from the light's
position or direction, color and range, then multiplies it by the baked visibility. So their highlights are exact, and
their color and intensity can change without a rebake. Their position or direction cannot change. Dynamic Objects
shadow them through a live `kShadowDynamic` ray, and the shadow is the darker of the baked visibility and that ray.
So a spot already in static shadow is not darkened twice.

Emissive light can't be computed from a visibility alone: an emitter is a surface, not a point. So its light is
stored in full, in the light channel.

## Storage: a sparse brick map

The bake is a world-space grid of samples over the static Objects' bounds, 5 cm apart (`kSunVisibilityVoxelSize`)
unless the budget makes it coarser. It isn't stored as one dense texture:

- The grid is cut into **bricks** of 7³ cells (`kBakeBrickCells`). A brick holds 8³ samples (`kBakeBrickSamples`):
  neighbouring bricks share their faces, so a trilinear read never crosses bricks.
- The **brick map** is a `Texture3D<uint>` (R32_UINT) with one entry per brick. Each entry is one of:
  - an atlas slot number: the brick has samples stored in the atlases;
  - `kBakeOutside`: every sample is in the open (all visibilities 1, AO distance beyond its range);
  - `kBakeInside`: every sample is deep inside an Object (all values 0).
- The **atlases** are 3D textures holding the kept bricks, 256 bricks per row and per slice (`kBakeAtlasBricks`).
  Each channel below has an atlas of its own, all with the same layout, so one slot addresses every channel.

Only bricks near a surface keep samples. Shading reads the bake only at surfaces, and AO only up to 0.2 m from one,
so open air and solid interiors cost 4 bytes per brick, in the map.

Lookup (`bakedAt`): world position → brick → map entry. If the entry is a slot, the shader computes the atlas UVW and
does a trilinear sample. If not, it uses the entry's constant value (1 or 0).

## Channels

Each channel is baked only if the scene needs it (`BakeChannels`, `BakeChannelsFor`):

| Channel | Format | Bytes per sample | When |
|---|---|---|---|
| AO distance (+ sun visibility) | R8, or RG8 with a sun (sun in `.x`, AO in `.y`) | 1 or 2 | always; the sun part when the sun's color > 0 |
| Tint | RGBA8 (rgb used) | 4 | sun + transparent static Objects |
| Point visibility | RGBA8: 4 slots | 4 | a baked point light that casts shadows |
| Directional visibility | R8 | 1 | a baked directional light that casts shadows |
| Light: color | R11G11B10_FLOAT | 4 | emissive static Objects, or a baked point light without a slot |
| Light: main direction | RGB10A2 | 4 | together with the color |

- **AO distance** is the signed distance to the nearest static surface, clamped to -0.025 to 0.2 m (`kAoBakeBelow`,
  `kAoBakeAbove`) and stored as 0 to 1. `ambientOcclusion` steps along the normal and uses the smaller of the
  baked distance and the live distance to dynamic Objects at each step.
- **Sun visibility** is a soft shadow ray toward the sun through the opaque static Objects. **Tint** is the color
  that transparent static Objects let through. A sample inside glass counts as in the open, so things in a glass
  case are lit through it.
- **Point visibility** has 4 slots (`kBakedLightSlots`). `BakedLightSlots` gives each shadow-casting baked point
  light a slot, brightest first (largest color component × range²). Two lights whose ranges overlap (distance <
  sum of the ranges) never share a slot. So a sample is never inside the range of two lights with the same slot,
  and a slot can be reused across the scene. A light that finds no free slot gets `kBakedSlotInLight`: its light
  goes into the light channel instead, as for an emitter. A light that casts no shadow gets `kBakedSlotUnshadowed`
  and is shaded with no bake at all.
- **Directional visibility** holds one light's shadow. A scene with more than one baked directional light fails to
  load (`Fatal` in `SceneGpu`).
- **Light** is the irradiance from emitters and from overflow point lights, as a color and a main direction. The
  main direction is a vector toward where most of the light comes from; its length is the share that comes from
  there. Shading lights the surface with that share as if it came from a light in that direction, highlights
  included. The rest is treated as coming from all around, leaning toward the main side (`bakedLight`).

The scenes in `examples/` bake 1–2 bytes per sample with only a sun. With every channel they bake up to 19.

## How the bake runs

A bake starts at scene load when the cache has no matching file. It runs over the first frames, a slice at a time,
and those frames shade as if there were no bake (everything live). `--precompile` runs every scene until its bake is
finished and cached.

1. **Key and cache.** `SunVisibilityKey` hashes:
   - the static Objects: shape file text and its imports, Params values, world transforms, emissive materials;
   - their shadow tints;
   - the sun direction;
   - every field of every baked light;
   - the voxel size asked for, and the version.

   The cache file is `<cacheDir>/sun_<key>.vis`. Live lights are not in the key, so editing or moving them never
   triggers a rebake. **Shader changes are not in the key either**: when the bake's output changes, bump
   `kSunVisibilityVersion`.
2. **Sort** (`csClassifyBakeBricks`, a few map slices per frame). For each brick, the shader evaluates the static
   Objects' distance at the centers of its eight octants. If any is close enough to a surface (within 2 voxels,
   `kSunBakeBand`, or within the AO range, plus some margin), the brick gets the next atlas slot. If none is, it is
   marked outside or inside.
3. **Budget.** The map plus all atlases may take at most 512 MB (`kSunVisibilityMaxBytes`), and the map alone at
   most 64 MB. If the kept bricks don't fit, `CoarserSunVisibilityVoxelSize` picks a larger voxel and the sort runs
   again. The brick count is assumed to scale with 1/voxel², since bricks lie on surfaces. **Every channel a sample
   has counts against this budget**, so a scene with more channels gets coarser voxels.
4. **Find emitters** (`csFindEmitters`, only with emissive static Objects). The shader walks the kept bricks and
   records patches of emissive surface (`GpuEmitter`), at most 2¹⁸. On the CPU, `GroupEmitters` groups them by
   Object and sorts them so the result doesn't depend on GPU order.
5. **Bake** (`csBakeSunVisibility`, 2048 bricks per frame). For each kept sample:
   - AO distance from the static Objects' distance;
   - within 2 voxels of a surface, it traces shadow rays:
     - one toward the sun, giving the visibility and tint;
     - one per baked point light in range, written to that light's slot (or added to the light channel for
       `kBakedSlotInLight`);
     - one toward the baked directional light;
     - 64 rays to emitter patches (`kEmitterRays`). Each ray picks a patch by how much light it could bring
       (`pickEmitter`, 32 candidates resampled), and the results add up to the color and main direction.

   Samples farther from surfaces get the open-air or inside values.
6. **Finish.** The GPU copies the map and atlases back, the shaders start reading the bake, and a background thread
   writes the cache file.

## Cache file (`.vis`)

In order:
- magic, version, key, grid (origin, voxel size, brick counts per axis, kept brick count);
- the brick map, 4 bytes per brick;
- the first atlas: a uint8 channel count (1 or 2), then its samples;
- then for tint, point visibility, directional visibility, light color and light direction, in that order: a flag
  byte and, if the flag is set, that atlas's samples.

On load, `InitSunVisibility` checks that the key and version match, and that the channels in the file are exactly the
ones the scene needs now. Otherwise it bakes again.

## Shading order

`shade` runs one loop over all lights, so that `softShadow` is compiled only once:

0. the sun: baked visibility × tint, plus a dynamic ray up to 4 m long (`kDynamicSunShadowLength`);
1. live point lights: a full `kShadowAll` ray each;
2. live directional lights;
3. baked point lights: the visibility from each one's slot. Only the strongest one at the pixel (above 0.02) gets a
   dynamic ray;
4. the baked directional light: its visibility, plus a dynamic ray.

After the loop, the light channel is added (`bakedLight`), and AO is applied.

## Measurements

Five example scenes, compared with the bake before this format (sun + light packed together). Memory is the whole
bake; frame time is from 60-frame capture runs (`--frames 60 --capture` after `--precompile`).

| Scene | Memory (MB) | Frame (ms) | Voxel |
|---|---|---|---|
| hall | 208.6 → 139.2 | 2.52 → 2.43 | 5 cm |
| materials | 16.7 → 11.2 | 1.53 → 1.18 | 5 cm |
| courtyard | 300.8 → 302.4 | 13.85 → 14.72 | 11.9 cm |
| city | 288.0 → 288.1 | 1.97 → 1.60 | 19.4 cm |
| portal | 163.3 → 116.8 | 2.07 → 1.14 | 5 cm |

## Open issues

- **Small emitters make whole scenes coarse.** Courtyard's 20 torch flames (37 emitter patches) and city's lamp
  bulbs switch on the 8-byte light channel for *every* kept sample. That pushes both scenes over the budget: 6.5 →
  11.9 cm and 8.7 → 19.4 cm. Those flames and bulbs also have point lights of their own, so the area around them is
  lit twice. Options:
  1. a material flag that keeps an emissive material out of the bake, for glowing parts that already have a light
     (small; brings both scenes back to the sun-only cost);
  2. store the light channel only in bricks that emissive light reaches (a second level of sparsity; more work).
- **Courtyard is 0.9 ms slower**, because its live torch lights now trace their whole shadow every frame. Marking
  the torches `baked` would move their shadows into the point visibility slots.
- **A stale comment.** The comment on `Light::baked` in `src/core/Scene.h` still describes the old behaviour: baked
  into the light channel, no dynamic shadow, highlights from the main direction.
- The bake is not committed yet, and README, GLOSSARY and the examples README don't describe it.
