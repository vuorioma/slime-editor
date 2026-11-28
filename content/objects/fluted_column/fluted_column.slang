// A classical column: square base and capital, and a shaft with grooves carved around it. Origin on the floor at
// its center; height includes base and capital. Slot 0. Other files use it as a part: flutedColumn.
import sdf;

static const float kPlinth = 0.12;

public Aabb flutedColumnBounds(float radius, float height) {
    return Aabb(float3(-1.3 * radius, 0, -1.3 * radius), float3(1.3 * radius, height, 1.3 * radius));
}

[Differentiable]
public R flutedColumn<R : ISdfValue>(float3 p, float radius, float height, float flutes, uint slot) {
    float shaftHeight = height - 2.0 * kPlinth;
    float3 q = p - float3(0, kPlinth + shaftHeight * 0.5, 0);
    Frame flute = repeatedPolar(q, flutes);
    R groove = flute.apply(sdfCylinder<R>(flute.p - float3(radius * 1.02, 0, 0), radius * 0.12, (shaftHeight - 0.1) * 0.5, 0, slot));
    R r = R.opSmoothSubtract(sdfCylinder<R>(q, radius, shaftHeight * 0.5, 0, slot), groove, 0.01);

    float3 block = float3(radius * 1.3, kPlinth * 0.5, radius * 1.3);
    // The base and the capital are the same, one at each end: so are the rings where they meet the shaft.
    Frame end = mirrored(p - float3(0, height * 0.5, 0), false, true, false);
    R caps = sdfBox<R>(end.p - float3(0, height * 0.5 - kPlinth * 0.5, 0), block, 0.015, slot);
    caps = R.opUnion(caps, sdfTorus<R>(end.p - float3(0, height * 0.5 - kPlinth - 0.03, 0), radius * 1.02, 0.035, slot));
    return R.opUnion(r, end.apply(caps));
}

public struct FlutedColumn : IShape {
    public struct Params {
        public float radius;
        public float height;
        public float flutes;  // how many grooves
    }

    public static Aabb bounds(Params prm) { return flutedColumnBounds(prm.radius, prm.height); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return flutedColumn<R>(p, prm.radius, prm.height, prm.flutes, 0); }
}
