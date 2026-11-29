// The knight's tabard, belt and gorget, both sides, with the chest, the back and the buckle (Knight.eval).
import sdf;
import knight;

public struct KnightBody : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.21, 0.38, -0.28), float3(0.21, 1.62, 0.22)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f = mirrored(p, true, false, false);
        R r = Knight.tabard<R>(f.p);
        r = R.opUnion(r, Knight.belt<R>(f.p));
        r = f.apply(R.opUnion(r, Knight.gorget<R>(f.p)));
        if (reaches(p, Aabb(float3(-0.13, 1.14, -0.13), float3(0.13, 1.52, 0.16)), r)) {
            float region = max(abs(p.x) - 0.12, abs(p.y - 1.33) - 0.175);
            r = R.opUnion(r, R.leafUv(max(Knight.torso<float>(p) - 0.001, region), p.z > 0.0 ? Knight.kChest : Knight.kBack, SurfaceUv.planar(p.xy)));
        }
        if (reaches(p, Aabb(float3(-0.05, 1.12, 0.11), float3(0.08, 1.18, 0.15)), r)) {
            r = R.opUnion(r, sdfBoxFrame<R>(p - float3(-0.01, 1.15, 0.134), float3(0.03, 0.024, 0.004), 0.005, Knight.kTrim));
            r = R.opUnion(r, sdfCapsule<R>(p, float3(-0.035, 1.15, 0.137), float3(0.005, 1.15, 0.137), 0.003, Knight.kTrim));
            r = R.opUnion(r, sdfBox<R>(p - float3(0.045, 1.15, 0.132), float3(0.03, 0.018, 0.004), 0.002, Knight.kLeather));
        }
        return r;
    }
}
