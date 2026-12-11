# 3D volumes

Plan, 2026-12-11. A volume is a tileable 3D texture of a continuous field. A shape moves its surface by one,
`(displace :volume ...)`, and the material at a hit reads how much it moved there, `(displacement)`: rust eats into a
surface exactly where it is colored, also on moving and deforming parts. A material can paint by a volume itself,
`(volume ...)`, where nothing is displaced. Scratches, brushing and grain stay 2D textures in materials.

## Goals

- Relief and paint agree by construction: no UVs, no projection, no seams.
- The pattern sticks to moving and deforming parts, and under rigs.
- A small library of volumes serves every shape, varied per object by scale, seed and coverage.
- Materials stay compiled apart; shape edits compile as fast as now.
- The distance stays exact or an underestimate.
- Nothing costs anything for shapes and materials that read no volume.

## The language

**`displace`** moves the surface of the shapes in it by a volume:

```clojure
(defn shader-ball-rusted [(rust 0.4) (seed 0) (depth 0.0008)]
  "The shader ball, eaten depth meters deep where the rust is, as much of it as rust says."
  (displace :volume "rust_spread" :amplitude (- depth) :coverage rust :scale 0.2 :seed seed
    (shader-ball-body)))
```

- `(displace :volume name :amplitude 0.001 :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 shapes...)`.
- Out along the normal by `amplitude` times the mask; below 0 it carves in. The mask is the field thresholded so that
  `coverage` of it is masked, smoothly over `softness`.
- `:volume` is a constant name. `:scale` is meters per repeat. `:seed` moves and turns the read point within the tile.
  All but the name may be parameters.
- **It reads the point as it stands.** Inside a `rotate`, `bend`, `twist` or a rig's bone, that is the part's rest
  space (a deformation maps the query point back before the part's code runs), so the relief sticks to the part.
  Outside what moves, the part moves through a fixed pattern. The docs' rule: **put `displace` inside what moves.**
- Nested `displace`s add.

**`ripple`** is the sine-wave `displace` of today, renamed. `displace` with `:frequency` is an error that says so.

**In materials:**

- `(displacement)`: how much of its amplitude the shape's `displace` moved the surface at this hit, 0 to 1. No
  arguments: it is the shape's own value, so it agrees with the relief per part, on moving parts, whatever the Params
  are called. 0 where nothing is displaced.
- `(volume name :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 :at (position))`: the material reads a volume itself,
  for painting where nothing is displaced. It reads at `(position)`, so on moving parts it swims, as `noise` does.

```clojure
(defn rusty-metal [...]
  (let [r (displacement)] (mix :factor r steel rusted)))
```

## How (displacement) reaches the material

The march evaluates the distance only (`eval` as `float`). At the hit, the shading kernel evaluates the shape again as
`SdfSample` (`mapMaterial`), which carries the slots, UV and motion; the mask rides along:

- `ISdfValue` gains `withDisplacement(float mask)`: a no-op on `float`, so marching never pays; stored on `SdfSample`.
- Unions pass on the nearer side's, smooth unions blend it, as with UVs and slots. With nested `displace`s the
  innermost one's stands.
- `materialSurface` copies it into `SurfaceInput.displacement`, which `(displacement)` reads.

## The modifier

In `slang/sdf/volume.slang`, a sketch:

```slang
// The field at p (the shape's meters), 0 to 1: one trilinear read, wrapping, scale meters per repeat, the point moved
// and turned by seed. A custom derivative: the trilinear gradient of the same eight texels.
[Differentiable]
public float volumeField(no_diff uint volume, float3 p, no_diff float scale, no_diff float seed);

[Differentiable]
public float volumeMask(no_diff uint volume, float3 p, no_diff float scale, no_diff float seed,
                        no_diff float coverage, no_diff float softness) {
    float t = 1.0 - coverage;
    return smoothstep(t - 0.5 * softness, t + 0.5 * softness, volumeField(volume, p, scale, seed));
}

// Keeps the slope at most 1: the mask's slope is at most the field's (per repeat, from the build) over scale, times
// smoothstep's steepest, 1.5 / softness.
public float volumeDisplaceFactor(float amplitude, float fieldSlope, float scale, float softness) {
    return 1.0 / (1.0 + abs(amplitude) * (fieldSlope / scale) * (1.5 / softness));
}

// Reads the volume only within reach of the surface; farther out, takes the side that cannot overshoot.
[Differentiable]
public R displacedByVolume<R : ISdfValue>(R r, float3 p, no_diff uint volume, no_diff float amplitude,
                                          no_diff float scale, no_diff float seed, no_diff float coverage,
                                          no_diff float softness, no_diff float factor) {
    float d = r.distance();
    float reach = abs(amplitude) * 1.5;
    if (d > reach)  return r.withDistance((d - max(amplitude, 0.0)) * factor);
    if (d < -reach) return r.withDistance((d - min(amplitude, 0.0)) * factor);
    float mask = volumeMask(volume, p, scale, seed, coverage, softness);
    return r.withDistance((d - amplitude * mask) * factor).withDisplacement(mask);
}
```

- The jump at the shell's edge is safe: both sides are underestimates, and hits land inside.
- The factor: 0.8 mm of carving, field slope 4, scale 0.2 m, softness 0.1 give 0.97, steps 3% shorter.
- Generated: `displacedByVolume<R>(inner, p, prm.__volume0, ...)`. The volume's index and slope are uniforms the scene
  fills, so adding or regenerating a volume recompiles nothing.
- Bounds grow by `max(amplitude, 0)`; a shape that reads a volume is boxed in the bounds pass.
- Normals: autodiff through the custom derivative in release runs, finite differences in dev runs.
- Shadows and occlusion see the displaced shape.

## The volumes

- A continuous field, 0 to 1: `coverage` picks how much.
- Tileable in all three directions, smooth over a few voxels.
- 256³ (128³ for soft fields), one channel, R16 on the GPU: about 38 MB with mips at 256³. BC4 (about 10 MB) if the
  library grows; the build's format is one line.
- In `content/volumes/<name>.dds`, used by shapes and materials alike; found by name: the shape's folder's
  `volumes/`, the scene's, then the library's.
- First library, from `H:\tools\grunge\samples\3d` (18 noises, 256³, R16, tileable): `rust_spread` from the
  domain-warped fBm or a multifractal, `dents` from the fractal clouds. A 3D `wear` or `grit` generator in the tool
  would make better rust and pits later.

The build adds mips (texconv, or a small step of our own if it cannot do volumes) and finds the field's largest slope.
A new volume needs a build.

**Mips** are for `(volume ...)` in materials only: it picks a level by the pixel's footprint, as textures do, so a far
surface does not shimmer. `displace` always reads level 0: a distance that changed with the camera would change the
surface, and a shadow ray would see another shape than the camera's; `:softness` sets how smooth the relief is. The
chain is box filtered (each texel the mean of a 2×2×2 block, so no level has a seam at the tile's border), +14%
memory.

## The engine

- `Dds.cpp` reads 3D DDS files; `SceneGpu` creates `Texture3D` resources and keeps the scene's volumes in a list, with
  their slopes.
- The frame constants gain `volumesIndex`, a buffer of the volumes' descriptor indices and slopes, read by every
  kernel that evaluates shapes: marching, shadows, occlusion, reflections, transparency, bounds, the probe (export,
  tests) and the callable parts.
- `(volume ...)` in materials generates `volumeMask(...)`, as `noise` generates `fractalNoise`.

## Docs and tests

- `Docs.cpp`: `displace` (and its rule), `ripple`, `(displacement)`, `(volume ...)`, a section on volumes, the
  library's volumes listed. Language version up by one.
- Slime tests: arguments, generated code, a volume name that finds nothing, `displace` with `:frequency`.
- Engine tests: a displaced sphere's distance is an underestimate, its bounds hold, its gradient matches finite
  differences; `(displacement)` equals the shape's mask at surface points; inside a `rotate`, the same spot on the
  part reads the same `(displacement)` at two angles.
- Build: a test volume converts, with mips, and loads.

## Order

1. 3D DDS loading, `Texture3D`, the build's mips and slope, the volumes from the samples.
2. `volume.slang`, the volume list, `(volume ...)` in materials: paint by a volume on the shader ball.
3. `displace` by a volume, `ripple`, `(displacement)`, the kernels' access, the tests.
4. `rusty-metal` and a carved shader ball against the reference.
5. Docs, the export check, tuning the shell and factor.

## Deferred

- Several named displacements read by one material.
- A rest point, `(rest-position)`, so `noise` and `texture` stick to moving parts too.
- Whether the seed may turn a volume or only move it (a turn hides tiling better, but turns a field's direction).
