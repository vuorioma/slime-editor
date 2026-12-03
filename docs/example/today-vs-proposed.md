# Today vs proposed

The same shapes in today's Slang API and in the one `docs/PLAN.md` proposes. The proposed versions don't compile
yet.

## A chair: whole sizes, several-operand union

`content/objects/chair/shapes/chair.slang`. The sizes become what you'd measure on the chair: a seat 0.44 m wide and
0.08 m thick, legs 0.42 m tall.

**Today**

```slang
[Differentiable]
public static R eval<R : ISdfValue>(float3 p, Params prm) {
    R seat = sdfBox<R>(p - float3(0, 0.45, 0), float3(0.22, 0.04, 0.22), 0.01, 0);
    R back = sdfBox<R>(p - float3(0, 0.75, 0.19), float3(0.22, 0.28, 0.03), 0.01, 0);
    Frame corner = mirrored(p, true, false, true);
    R legs = corner.apply(sdfCylinder<R>(corner.p - float3(0.18, 0.21, 0.18), 0.03, 0.21, 0, 0));
    return R.opUnion(R.opUnion(seat, back), legs);
}
```

**Proposed**

```slang
[Differentiable]
public static R eval<R : ISdfValue>(float3 p, Params prm) {
    R seat = sdfBox<R>(p - float3(0, 0.45, 0), float3(0.44, 0.08, 0.44), 0.01, 0);
    R back = sdfBox<R>(p - float3(0, 0.75, 0.19), float3(0.44, 0.56, 0.06), 0.01, 0);
    Frame corner = mirrored(p, true, false, true);
    R legs = corner.apply(sdfCylinder<R>(corner.p - float3(0.18, 0.21, 0.18), 0.03, 0.42, 0, 0));
    return opUnion(seat, back, legs);
}
```

## An urn: operations, cone argument order

`content/objects/urn/shapes/urn.slang`. The cone's arguments go radii first, then height, as the cylinder's and
round cone's do. A union of five parts is one call instead of five nested ones.

**Today**

```slang
[Differentiable]
public R urn<R : ISdfValue>(float3 p, uint firstSlot) {
    uint stone = firstSlot, leaves = firstSlot + 1, petals = firstSlot + 2;
    R r = sdfCylinder<R>(p - float3(0, 0.04, 0), 0.22, 0.04, 0.01, stone);
    r = R.opUnion(r, sdfCone<R>(p - float3(0, 0.19, 0), 0.11, 0.12, 0.07, stone));
    // The bowl: an ellipsoid with its top cut off, hollowed out, under a rim.
    R bowl = sdfEllipsoid<R>(p - float3(0, 0.55, 0), float3(0.38, 0.34, 0.38), stone);
    bowl = R.opSubtract(bowl, sdfBox<R>(p - float3(0, 0.95, 0), float3(0.5, 0.25, 0.5), 0, stone));
    bowl = R.opSubtract(bowl, sdfCylinder<R>(p - float3(0, 0.8, 0), 0.27, 0.2, 0, stone));
    r = R.opUnion(r, bowl);
    r = R.opUnion(r, sdfTorus<R>(p - float3(0, 0.7, 0), 0.3, 0.045, stone));

    R bush = sdfSphere<R>(p - float3(0, 0.85, 0), 0.32, leaves);
    bush = R.opSmoothUnion(bush, sdfSphere<R>(p - float3(0.12, 1.0, 0.08), 0.22, leaves), 0.15);
    bush = R.opSmoothUnion(bush, sdfSphere<R>(p - float3(-0.1, 1.02, -0.1), 0.2, leaves), 0.15);
    r = R.opUnion(r, displaced(bush, p, 0.025, 18));

    Frame lower = repeatedPolar(p, 9);
    R flowers = lower.apply(sdfSphere<R>(lower.p - float3(0.3, 0.9, 0), 0.05, petals));
    Frame upper = repeatedPolar(p, 5);
    flowers = R.opUnion(flowers, upper.apply(sdfSphere<R>(upper.p - float3(0.16, 1.15, 0), 0.05, petals)));
    flowers = R.opUnion(flowers, sdfSphere<R>(p - float3(0, 1.2, 0), 0.05, petals));
    return R.opUnion(r, flowers);
}
```

**Proposed**

```slang
[Differentiable]
public R urn<R : ISdfValue>(float3 p, uint firstSlot) {
    uint stone = firstSlot, leaves = firstSlot + 1, petals = firstSlot + 2;

    // A disc on the floor and a cone narrowing up to the bowl.
    R foot = opUnion(sdfCylinder<R>(p - float3(0, 0.04, 0), 0.22, 0.08, 0.01, stone),
                     sdfCone<R>(p - float3(0, 0.19, 0), 0.12, 0.07, 0.22, stone));

    // The bowl: an ellipsoid with its top cut off, hollowed out, under a rim.
    R bowl = opSubtract(sdfEllipsoid<R>(p - float3(0, 0.55, 0), float3(0.38, 0.34, 0.38), stone),
                        sdfBox<R>(p - float3(0, 0.95, 0), float3(1.0, 0.5, 1.0), 0, stone),
                        sdfCylinder<R>(p - float3(0, 0.8, 0), 0.27, 0.4, 0, stone));
    R rim = sdfTorus<R>(p - float3(0, 0.7, 0), 0.3, 0.045, stone);

    R bush = opSmoothUnion(sdfSphere<R>(p - float3(0, 0.85, 0), 0.32, leaves),
                           sdfSphere<R>(p - float3(0.12, 1.0, 0.08), 0.22, leaves),
                           sdfSphere<R>(p - float3(-0.1, 1.02, -0.1), 0.2, leaves), 0.15);

    // Nine flowers in a ring low on the bush, five higher up, and one on top.
    Frame lower = repeatedPolar(p, 9);
    Frame upper = repeatedPolar(p, 5);
    R flowers = opUnion(lower.apply(sdfSphere<R>(lower.p - float3(0.3, 0.9, 0), 0.05, petals)),
                        upper.apply(sdfSphere<R>(upper.p - float3(0.16, 1.15, 0), 0.05, petals)),
                        sdfSphere<R>(p - float3(0, 1.2, 0), 0.05, petals));

    return opUnion(foot, bowl, rim, displaced(bush, p, 0.025, 18), flowers);
}
```

## Twist, bend, noise: no factor to work out

`examples/gallery/shapes/stations.slang`. Twist and bend take the part's reach (its farthest point from the axis),
and work out the factor from it; terrain noise works out its own.

**Today**

```slang
case 12: {
    // A pillar turned about Y, 150 degrees per meter. Its corners are 0.2121 m from the axis.
    Frame f = twisted(p, 150, twistFactor(150, 0.2121));
    return f.apply(sdfBox<R>(f.p, float3(0.15, 0.6, 0.15), 0, 0));
}
case 13: {
    // A bar bent in the XY plane, 90 degrees per meter. Its corners are 0.5196 m from the origin.
    Frame f = bent(p, 90, bendFactor(90, 0.5196));
    return f.apply(sdfBox<R>(f.p, float3(0.5, 0.1, 0.1), 0, 0));
}
case 15: return withNoise(sdfBox<R>(p, float3(0.6, 0.2, 0.6), 0, 0), p, 0.08, 3, 4, noiseFactor(0.08, 3, 4));
```

**Proposed**

```slang
case 12: {
    // A pillar turned about Y, 150 degrees per meter. Its corners are 0.2121 m from the axis.
    Frame f = twisted(p, 150, 0.2121);
    return f.apply(sdfBox<R>(f.p, float3(0.3, 1.2, 0.3), 0, 0));
}
case 13: {
    // A bar bent in the XY plane, 90 degrees per meter. Its corners are 0.5196 m from the origin.
    Frame f = bent(p, 90, 0.5196);
    return f.apply(sdfBox<R>(f.p, float3(1.0, 0.2, 0.2), 0, 0));
}
case 15: return withNoise(sdfBox<R>(p, float3(1.2, 0.4, 1.2), 0, 0), p, 0.08, 3, 4);
```

The slime keeps its explicit, looser factor (0.78 where the computed one is 0.45), through the long form, unchanged:

```slang
slime = withNoise3<R>(slime, p - float3(0, 0.04 * t, 0), kLumps, kLumpCells, 2, kLumpFactor);
```

## What doesn't change

- The shape struct: `IShape`, `Params`, `bounds`, `[Differentiable] eval<R>`, and `IShapeParts` / `IShadowShape`.
- `<R>` on every leaf, and the material slot last.
- `Frame f = ...; f.apply(... f.p ...)` for parts that are turned, mirrored, repeated around, scaled, twisted or bent.
- Radii: `sdfSphere`, `sdfTorus`, `sdfEllipsoid` and every `radius` argument read as before.
