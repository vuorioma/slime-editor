# 3D volumes

Planned and built 2026-12-11. A volume is a tileable 3D texture of a continuous field. A shape moves its surface by
one, `(displace :volume ...)`, and the material at a hit reads how much it moved there, `(displacement)`: rust eats
into or crusts over a surface exactly where it is colored, also on moving and deforming parts. A material can paint by
a volume itself, `(volume ...)`, where nothing is displaced. Scratches, brushing and grain stay 2D textures in
materials.

## Goals

- Relief and paint agree by construction: no UVs, no projection, no seams.
- The pattern sticks to moving and deforming parts, and under rigs.
- A small library of volumes serves every shape, varied per object by scale, seed and coverage.
- Materials stay compiled apart; shape edits compile as fast as now.
- The distance stays exact or an underestimate.
- Nothing costs anything for shapes and materials that read no volume.

## The language

- `(displace :volume name :amplitude 0.001 :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 shapes...)`: out along the
  normal by `amplitude` times the mask; below 0 it carves in. The mask is the field thresholded so that `coverage` of
  the surface is in it, rising over `softness` of the field's values. `:volume` is a constant name, `:scale` meters per
  repeat, `:seed` turns and moves the read point within the tile (0 neither). All but the name may be parameters.
- It reads the point as it stands: put it inside what moves (`rotate`, `bend`, `twist`, a bone) and the relief sticks
  to the part. Nested ones add; `(displacement)` is the innermost one's.
- `ripple` is the sine-wave `displace` of before; `displace` with `:frequency` is an error that says so.
- In materials: `(displacement)`, 0 to 1, 0 where nothing is displaced; and `(volume name :coverage :softness :scale
  :seed :at)`, read with mips at `(position)` (it swims on moving parts, as `noise` does). Its `:coverage` and
  `:softness` may depend on the surface, `(* 0.8 (cavity))`.
- Library shapes and materials: `shader_ball` has `rust`, `rust-depth`, `rust-scale` and `seed` (a crust raised from
  `rust_spread`); `rusty_metal` paints rust where `(displacement)` says. Test shape: `examples/lookdev/shapes/
  displaced_ball.slime`, with its own `smooth` and `checker` volumes.

## The volumes

- `content/volumes/<name>.dds` (or a shape's or scene's `volumes/`): one channel, R16_UNORM, a DX10 header, each side a
  power of two, tileable, as `grunge ... --3d --tileable` writes. The library: `rust_spread` (domain-warped fBm, 256³)
  and `dents` (fractal clouds, 256³), from `H:\tools\grunge\samples\3d`.
- Loading does what the plan put in the build, so a new volume needs no build (`src/Volume.cpp`):
  - evens the values out (each its rank), so `:coverage` is the share covered whatever the field;
  - box-filtered mips, for `(volume)` in materials;
  - blocks of 8³ texels, each with the field's least, most and steepest slope over itself and its neighbours
    (`GpuVolumeBlock`, a structured buffer beside the texture).
- A shape reads a volume through a field of its Params, `Volume volume_<name>` (texture and blocks), which C++ binds by
  name as it binds a Bone (`Volumes::Bind`, `PackParams`): adding or changing a volume compiles nothing. A material's
  volumes are in its texture list, after its textures (`kVolumeBase`).

## The modifier (`slang/sdf/volume.slang`)

- The field is the 4×4×4 texels about the point blended by a cubic B-spline, from the finest level always: value and
  gradient smooth across texels (trilinear showed every texel as a facet up close). 64 loads, only in the shell.
- The volume is read only in a shell about the band the surface can be in (half the amplitude wider each side);
  outside it the distance is the distance to that band. `SdfSample` (once per hit, for the material) reads the mask
  wherever the hit is, so the paint stays at any distance.
- Outside the surface the distance is a strict underestimate: g = d − amplitude·mask over 1 + |amplitude| times the
  most the mask's slope can be within reach (the block's slope × 1.5 / softness, 0 where the block's range misses the
  threshold band), capped at that reach (6 texels), or the distance to the band, whichever is larger. Full speed over
  bare metal and pit floors, slowed by the field's own steepness near walls.
- Bounds grow by `max(amplitude, 0)`.

## The engine

- Near steep relief the strict distance is far below the true distance, so "below a pixel" is not a hit there. Objects
  of a shape that reads a volume have `GpuObject.refineHits` (the struct grew to 112 bytes): the march steps on by the
  tolerance and takes the hit where the sign changes, by bisection; soft shadows take only its sign (its relief casts
  hard shadows and does not darken what passes near it).
- A part that displaces by a volume has its analytic gradient compiled in dev runs too (`ShapeCalls`): the march asks
  for it first and falls back to finite differences for parts without one. Its distance has creases a finite
  difference would see.
- The hit's displacement goes through the callable payload (`ShapeCall.displacement`) to `SurfaceInput.displacement`.

## How it departed from the plan

- **The slope**: the plan's global factor assumed a field slope of about 4 per repeat; the real fields' steepest is
  about 150 (evened out). A global bound scaled the distance a hundredfold: hits were taken on the band, so a carving
  showed nothing and a raising grew the ball. A first-order estimate overshot on pit floors; a step cap gave zero
  gradients. The per-block bound with sign refinement is strict and fast.
- **The build steps** (mips, slope) moved to load time; a block buffer replaced the single slope.
- **Tricubic** replaced trilinear for the displace.
- **Analytic normals and sign-only shadows** for displacing parts, which the plan did not foresee.
- **AO** reads the strict distance as is: its samples start about 3 cm out, past the shell of all but deep relief.
  On 15 mm pits it darkens 1.3% on average, in the deep corners, which is fair; it needs no sign treatment.

## Tests

- `slime_tests`: arguments, generated code, `:frequency`, names, material volumes after textures.
- `tests/VolumeTests.cpp`: evening out, mips, a small volume loaded, lookup order, a missing volume, the march never
  past the first crossing and every hit on the surface (tight and at a pixel's tolerance, carved and raised), the
  gradient against finite differences, `(displacement)` equal to the carved depth, a `rotate` turning the pattern with
  the part, and the export's probe meshing a displaced shape.

## Deferred

- Several named displacements read by one material.
- A rest point, `(rest-position)`, so `noise` and `texture` stick to moving parts too.
- BC4 volumes, if the library grows.
- Softness in meters or a slope limit, so deep relief has sloped walls rather than cliffs.
