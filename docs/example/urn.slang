// A stone urn 0.75 m tall with a bush of flowers rising out of it, 1.25 m tall in all. Origin on the floor under its
// center. Slot 0 is the stone, slot 1 the bush, slot 2 the flowers. Other files use it as a part: urn, which paints
// with firstSlot and the two after it.
//
// PROPOSED API (docs/PLAN.md): content/objects/urn/shapes/urn.slang rewritten. Does not compile yet.
// Changes from the current file:
//   - free operations with several operands: opUnion(a, b, c) for R.opUnion(R.opUnion(a, b), c)
//   - full sizes: the foot's cylinder 0.08 tall (was half height 0.04), the cut box 1 x 0.5 x 1 (was half 0.5, 0.25)
//   - one argument order: sdfCone(p, bottomRadius, topRadius, height) (was halfHeight first)
import sdf;

public Aabb urnBounds() { return Aabb(float3(-0.45, 0, -0.45), float3(0.45, 1.3, 0.45)); }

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

public struct Urn : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return urnBounds(); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return urn<R>(p, 0); }
}
