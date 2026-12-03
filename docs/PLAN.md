# Plan: shape authoring for outsiders

Goal: someone new to the engine (a person, or an LLM given one file) writes a good shape from one document,
`docs/AUTHORING.md`: the guideline, then a reference of every primitive, profile, operation and modifier, generated
from the Slang sources so it never drifts. The API it documents is smaller and more regular than today's.

`docs/example/urn.slang` is `content/objects/urn/shapes/urn.slang` rewritten in the proposed API, and
`docs/example/reference-sample.md` shows what the generator writes for a few entries. Neither compiles or runs yet.

## What gets in the way today

- **Everything is exported.** `import sdf;` brings in `Pose`, `BoneMatrix`, `MaterialSet`, `SdfSample`'s fields,
  `bindPose`, `smoothMin`, `sdBox`, `sdRoundCone`, `diagonal`, `signOf`, the lattice hashes: what the generated
  scene module needs, beside what an author needs. An author can't tell which is which.
- **Operations are static members of the value type.** `R.opUnion(R.opUnion(R.opUnion(a, b), c), d)`: 351 call
  sites, nested two at a time.
- **Sizes are half sizes**, except where they're not: `sdfBox` takes a half size but the C++ `Primitives::Box` a full
  one; `sdfCapsule`'s `halfLength` leaves out the caps but `Capsule`'s `height` counts them; `onion(r, t)` makes a
  shell `2 * t` thick; `sdfBoxFrame`'s `edge` is half the bar.
- **Argument order varies.** `sdfCone(p, halfHeight, bottom, top)` but `sdfRoundCone(p, bottom, top, halfHeight)`
  and `sdfCylinder(p, radius, halfHeight)`.
- **Factors are the author's job.** `twisted`, `bent`, `withNoise` and `withNoise3` take a `factor` that must come
  from a matching `twistFactor(...)` / `bendFactor(...)` / `noiseFactor(...)` call; a wrong one breaks the march
  quietly. `displaced` already has a form that works it out.
- **The reference is hand-written**, in `content/GUIDELINE.md` and again in `README.md` and in comments in
  `slang/sdf.slang`, three copies that have to be kept in step with the code by hand.

## Proposed API

### 1. Two modules: what authors use, and what the engine uses

`import sdf;` exports only the authoring API. Everything else moves to `slang/sdf/engine.slang` (`Pose`,
`BoneMatrix`, `bindPose`, `MaterialSet`, `SdfSample`, `smoothMin`, `sdBox`, the noise lattice), which the generated
scene module (`src/core/SceneModule.cpp`) imports beside `sdf`. Authors keep `R`, `ISdfValue`, `R.leaf` /
`R.leafUv` / `withDistance` (for their own math), `SurfaceUv`, `Aabb`, `Bone`, `Frame` and the three shape
interfaces.

Files, one per reference section:

| File | Holds |
|---|---|
| `sdf/shape.slang` | `IShape`, `IShapeParts`, `IShadowShape`, `Aabb`, `Bone`, `ISdfValue`, `SurfaceUv`, the math overrides (`length`, `floor`...) |
| `sdf/primitives.slang` | 3D leaves (unchanged location) |
| `sdf/profiles.slang` | 2D leaves (unchanged location) |
| `sdf/operations.slang` | new: the free operations, `opXor`, `sdfNone`, `reaches` |
| `sdf/modifiers.slang` | `Frame`, `Extrusion`, `BonePoint` and the modifiers |
| `sdf/engine.slang` | new: engine only, not exported by `sdf` |

### 2. Free-function operations, several operands

```slang
R r = opUnion(base, column, rim, bowl);                 // was R.opUnion(R.opUnion(R.opUnion(base, column), rim), bowl)
R bush = opSmoothUnion(a, b, c, 0.15);                  // k stays last
R cup = opSubtract(outer, inner, notch);                // outer minus the others
```

`opUnion`, `opIntersect`, `opSubtract` and the three smooth forms, each with 2 to 6 operands (overloads; `R` is
inferred from the operands, so there is no `<R>`). They fold left, which is what the nested calls do now, so results
are unchanged. `R.opUnion(...)` stays available, so own-math code keeps working, but the docs show only the free
form.

### 3. Full sizes, one argument order

Every size is a whole extent, as in C++ `Primitives::` and the viewer: `size`, `height`, `width`, `thickness`,
`aperture`. Only `radius` / `radii` are radii. Arguments go: point; ends (`a`, `b`) if any; radii, bottom before top;
lengths; `rounding`; slot.

| Today | Proposed |
|---|---|
| `sdfBox(p, halfSize, rounding, slot)` | `sdfBox(p, size, rounding, slot)` |
| `sdfBoxFrame(p, halfSize, edge, slot)` | `sdfBoxFrame(p, size, thickness, slot)` |
| `sdfCapsule(p, radius, halfLength, slot)` | `sdfCapsule(p, radius, height, slot)`: caps included |
| `sdfCylinder(p, radius, halfHeight, rounding, slot)` | `sdfCylinder(p, radius, height, rounding, slot)` |
| `sdfCone(p, halfHeight, bottomRadius, topRadius, slot)` | `sdfCone(p, bottomRadius, topRadius, height, slot)` |
| `sdfRoundCone(p, bottomRadius, topRadius, halfHeight, slot)` | `sdfRoundCone(p, bottomRadius, topRadius, height, slot)` |
| `sdfCappedTorus(p, major, minor, halfAperture, slot)` | `sdfCappedTorus(p, majorRadius, minorRadius, aperture, slot)` |
| `sdfHexPrism(p, radius, halfHeight, slot)` | `sdfHexPrism(p, radius, height, slot)` |
| `sdfPyramid(p, halfBase, halfHeight, slot)` | `sdfPyramid(p, base, height, slot)` |
| `sdfRectangle(p, halfSize, rounding, slot)` | `sdfRectangle(p, size, rounding, slot)` |
| `sdfArc(p, radius, aperture, halfWidth, slot)` | `sdfArc(p, radius, aperture, width, slot)` |
| `sdfIsoscelesTrapezoid(p, bottomHalfWidth, topHalfWidth, halfHeight, slot)` | `sdfTrapezoid(p, bottomWidth, topWidth, height, slot)` |
| `sdfUnevenCapsule(p, bottom, top, halfHeight, slot)` | `sdfUnevenCapsule(p, bottomRadius, topRadius, height, slot)` |
| `extruded(p, halfHeight)` | `extruded(p, depth)` |
| `elongated(p, halfLength)` | `elongated(p, length)` |
| `onion(r, thickness)`: shell `2 * thickness` | `onion(r, thickness)`: shell `thickness` |

The ends forms (`sdfCapsule(p, a, b, ...)` and so on) and the radius-only leaves don't change.

### 4. No factors to compute

`twisted(p, degreesPerMeter, reach)` and `bent(p, degreesPerMeter, reach)` take the part's largest distance from the
axis and work out the factor themselves; `withNoise` / `withNoise3` get the short form `displaced` has. The
`*Factor` functions move to the engine module.

The noise and displacement long forms stay, with the factor as an override: the slime passes 0.78 where
`noise3Factor` gives 0.45, which marches faster and overshoots too little to see. The docs show the short form
first and say what the override trades.

### Not changed

- `<R>` on leaves: Slang can't infer a return-only generic, and dropping `R` (one concrete value type for marching
  and shading) would put material work on the march path.
- `Frame` / `f.apply(...)`: two lines per moved part, but it's what keeps motion vectors and stretched distances
  right, and without lambdas there is no shorter correct form.
- The `sdf` and `op` prefixes: they keep `sdfBox` from clashing with locals named `box`, which shape files use a lot.
- The slot as the last argument of every leaf.

## Generated reference

`docs/gen_docs.py` (Python 3, standard library only) reads `slang/sdf/{shape,primitives,profiles,operations,modifiers}.slang`
and writes `docs/AUTHORING.md`:

1. `docs/GUIDELINE.md`, copied as is: today's `content/GUIDELINE.md`, moved, with its API tables removed.
2. The reference: a section per file, in that order, each starting with the file's leading `///` comment. Then an
   entry per public name, in file order, with all its overloads' signatures and the `///` comment above the first.
   Signatures are cleaned for reading: no `[Differentiable]`, `public`, `no_diff`, and `<R : ISdfValue>` shown as
   `<R>`.

Doc comments are `///` lines directly above a declaration; `//` comments stay internal. The script fails, naming the
file and line, if an exported function or type in those files has no `///` comment, so a new primitive can't be added
undocumented. `python docs/gen_docs.py` regenerates the file; `--check` exits non-zero if the committed one is out of
date. It runs by hand; the output is committed.

`README.md`'s list of library functions and `slang/sdf.slang`'s comment shrink to a pointer to `docs/AUTHORING.md`.

## Steps

One commit each. Each step compiles every example and object (precompile) and compares pictures with the step
before it.

1. **Split the modules** (1). No author-visible change except what disappears from `import sdf`. Pictures identical.
2. **Free operations** (2). Migrate the 351 call sites with a script, by hand where it can't parse. Pictures
   identical: same fold order.
3. **Sizes and order** (3, 4). Migrate the 50 shape files with a script: literal arguments are doubled or reordered,
   expressions become `2.0 * (...)`, and I read every changed line. Pictures nearly identical (rounding).
4. **Doc comments and the generator.** `///` comments on everything exported, `gen_docs.py`, `docs/GUIDELINE.md`,
   `docs/AUTHORING.md`; `content/GUIDELINE.md` is deleted.
5. **README and comments** point at `docs/AUTHORING.md`.

Steps 1 to 3 are compile-time only: all of it inlines, so no frame time should change; I measure `hello` and
`lookdev` before and after to confirm.

## Decisions

1. Full sizes: yes.
2. Smooth operations' `k` last (`opSmoothUnion(a, b, c, k)`): yes.
3. `sdfIsoscelesTrapezoid` renamed `sdfTrapezoid`: yes.

## Open questions

4. `R.opUnion(...)` and the other members of `ISdfValue` can't go: they are what the free functions call, and
   `float` and `SdfSample` implement them differently. The question is whether the docs show them. Recommended: no,
   so a reader sees one way to write a union and doesn't mix the two in one file. `ISdfValue`'s entry in the
   reference would say the free functions are the way to combine values.

`docs/example/today-vs-proposed.md` shows shapes written today beside the same shapes in the proposed API.
