# Sample: what gen_docs.py writes

Proposed (docs/PLAN.md). The source comments are `///` lines above each declaration; this is what three of them
become in `docs/AUTHORING.md`, after the guideline.

## Source

```slang
/// Primitives: the 3D leaves. Each is centered on its origin, upright along Y where it has an axis, and painted with
/// the material slot given last. Sizes are whole extents; only radii are radii. Each gives its surface a UV in meters,
/// so textures keep their scale.

...

/// A cylinder standing on Y, `height` tall, its rims rounded by `rounding` inside the size. The ends form runs its
/// axis from `a` to `b`. UV: the side wraps around, the caps are planar.
[Differentiable]
public R sdfCylinder<R : ISdfValue>(float3 p, float radius, float height, float rounding, uint slot) { ... }

[Differentiable]
public R sdfCylinder<R : ISdfValue>(float3 p, float3 a, float3 b, float radius, float rounding, uint slot) { ... }
```

```slang
/// Operations: what combines parts. Each takes 2 to 6 operands of the same value type and folds them left.

...

/// Both parts, blended over `k` meters where they meet. Where they blend, their materials blend too.
[Differentiable]
public R opSmoothUnion<R : ISdfValue>(R a, R b, float k) { ... }
```

```slang
/// `count` copies of a part turned evenly about Y. Model the first copy on +X, and evaluate it at the Frame's point.
[Differentiable]
public Frame repeatedPolar(float3 p, no_diff float count) { ... }
```

## Output

---

## Primitives

*`slang/sdf/primitives.slang`*

Primitives: the 3D leaves. Each is centered on its origin, upright along Y where it has an axis, and painted with the
material slot given last. Sizes are whole extents; only radii are radii. Each gives its surface a UV in meters, so
textures keep their scale.

### sdfCylinder

```slang
R sdfCylinder<R>(float3 p, float radius, float height, float rounding, uint slot)
R sdfCylinder<R>(float3 p, float3 a, float3 b, float radius, float rounding, uint slot)
```

A cylinder standing on Y, `height` tall, its rims rounded by `rounding` inside the size. The ends form runs its axis
from `a` to `b`. UV: the side wraps around, the caps are planar.

## Operations

*`slang/sdf/operations.slang`*

Operations: what combines parts. Each takes 2 to 6 operands of the same value type and folds them left.

### opSmoothUnion

```slang
R opSmoothUnion<R>(R a, R b, float k)
R opSmoothUnion<R>(R a, R b, R c, float k)
...                                          // up to 6 operands
```

Both parts, blended over `k` meters where they meet. Where they blend, their materials blend too.

## Modifiers

*`slang/sdf/modifiers.slang`*

### repeatedPolar

```slang
Frame repeatedPolar(float3 p, float count)
```

`count` copies of a part turned evenly about Y. Model the first copy on +X, and evaluate it at the Frame's point.
