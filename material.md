# Slime materials: outline

Status: design sketch, nothing built yet.

## Idea

A material is what it is today, a dictionary of surface values, except that each value may also be a *function of
the surface point*, not only a constant. Textures are the primitives, and textures compose with operations and Slime's
math, the way shapes compose into distance functions. The material's result is implicit: each key evaluated at the
point being shaded.

```clojure
(def bricks {:color (texture "bricks.jpg" :scale 1.2) :roughness 0.8})
(def grime  {:color (texture "grime.jpg" :scale 0.5) :roughness 0.95})
(def grime-mask (* (cavity) (noise :scale 0.3)))
(def grimey-bricks (mix :factor grime-mask bricks grime))

(paint grimey-bricks (box :size [2 1 0.3]))
```

Today's materials keep working unchanged: they are the case where every value is a constant.

## Keys

All optional; a key left out takes its default.

| Key | Value | Default |
|---|---|---|
| `:color` | color | `[1 1 1]` |
| `:roughness`, `:metal`, `:occlusion` | number; overrides that part of `:orm` | from `:orm` |
| `:emission` | color | `[0 0 0]` |
| `:normal` | normal map texture | the shape's normal |
| `:alpha` | number (constant) | `1` |

## Values

Three kinds, freely mixed: **numbers** (masks, roughness), **colors**, and **materials** (whole dictionaries). Any
constant may be replaced by a point-dependent value.

## Primitives

- **Textures:** `(texture "file.jpg" :scale m)`, projected triplanar in the shape's own space by default (the shape's
  UV where a primitive has one).
- **Procedural:** `(noise :scale m)`, and later cells, stripes, checker and gradients.
- **Surface inputs**, read from the distance field:
  - `(cavity)`: 0 on open faces, toward 1 in corners, crevices and under overhangs (where dirt collects)
  - `(edge)`: toward 1 on convex edges (where paint wears)
  - `(height)`: world height above the floor
  - `(normal)`, `(position)`: for custom masks

## Operations

- **Math:** Slime's arithmetic and functions (`+ - * / min max clamp ...`) work on point-dependent values, building
  expressions evaluated per point, as main-shape parameters already "spread".
- **`(mix :factor f a b)`:** `a` at 0, `b` at 1, `f` clamped to 0-1. Works on numbers, colors and whole materials;
  materials mix key by key, a missing key taking its default.
- **`(remap x lo hi)`:** 0 below `lo`, 1 above `hi`, smooth between: noise into patches with controllable edges.
- Later: `warp` (offset the point a texture sees), more blend modes.

## Space and variation

- Textures and noise are evaluated in the shape's local space, so a pattern moves with its object.

## Evaluation

- **Renderer:** material expressions compile into each part's material callable, like shape code (a part's materials
  are compiled with it). Only the inputs a material uses are computed: cavity costs a few extra distance samples;
  edge, facing and height are nearly free.
- **Debug views:** cavity, edge, and a chosen mask.

## Export (Do this Later)

1. **Vertex colors:** color and ORM per vertex. Quick; coarse on simplified meshes.
2. **Texture bake:** UV-unwrap each simplified mesh into an atlas (xatlas), evaluate the material at each texel's point
   on the true surface, and write base color, ORM and normal textures. The normal map carries the full-detail surface
   onto the simplified mesh. One material per mesh.

## Scope 

- **In:** point-wise evaluation, a small set of primitives and operations, surface inputs, baking.
- **Out:** image-space filters (blur, slope blur, flood fill), hand painting, decals. These are for an outside tool
  (Blender, Substance) on the baked textures.

## Open questions

- Material library: one shared file per scene (e.g. `materials.slime`) that shapes import, or definitions per shape?
Answer: Declare materials inside the shape's .slime code, just like before. No import system.

- Do `seed` and `wear` belong in the scene file (per Object) or in shapes' parameters?
Answer: The seed belongs in a parameter.

- Texture budget for the bake: a fixed size, or by mesh size (1024² for big pieces, 256-512² for props)?
Answer: Decide this later