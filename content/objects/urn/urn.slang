// A stone urn 0.75 m tall with a bush of flowers rising out of it, 1.25 m tall in all. Origin on the floor under its
// center. Slot 0 is the stone, slot 1 the bush, slot 2 the flowers. Other files use it as a part: urn, which paints
// with firstSlot and the two after it.
import sdf;

public Aabb urnBounds() { return Aabb(float3(-0.45, 0, -0.45), float3(0.45, 1.3, 0.45)); }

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

public struct Urn : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return urnBounds(); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return urn<R>(p, 0); }
}
