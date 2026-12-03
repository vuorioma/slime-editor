// A saguaro cactus height meters tall: a ribbed trunk and up to three arms (arms, rounded down) that bend up from it,
// turned by seed. Its base is at y = 0. One slot.
import sdf;

public struct Saguaro : IShape {
    public struct Params {
        public float height;
        public float arms;
        public float seed;
    }

    static const float kRibs = 16.0;

    public static Aabb bounds(Params prm) {
        float reach = trunkRadius(prm.height) * 2.0 + 0.9;
        return Aabb(float3(-reach, -0.5, -reach), float3(reach, prm.height + 0.1, reach));
    }

    [Differentiable]
    static float trunkRadius(float height) { return 0.12 + 0.028 * height; }

    // Arm i: out from the trunk at a share of the height, then up.
    [Differentiable]
    static R arm<R : ISdfValue>(float3 p, Params prm, no_diff uint i, float rt) {
        Frame f = rotatedY(p, prm.seed * 360.0 + float(i) * 137.0);
        float at = prm.height * (0.36 + 0.13 * float(i));
        float side = rt + 0.45 + 0.1 * float(i);
        float up = prm.height * (0.22 + 0.06 * float(i));
        float ra = rt * 0.72;
        R elbow = sdfCapsule<R>(f.p, float3(0, at, 0), float3(side, at + 0.2, 0), ra, 0);
        R rise = sdfCapsule<R>(f.p, float3(side, at + 0.2, 0), float3(side, at + up, 0), ra, 0);
        return f.apply(R.opSmoothUnion(elbow, rise, 0.3));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float rt = trunkRadius(prm.height);
        R trunk = sdfRoundCone<R>(p, float3(0, -0.5, 0), float3(0, prm.height - rt, 0), rt * 1.05, rt * 0.9, 0);
        // The ribs: a ripple around the trunk, scaled down so that its slope keeps the distance a bound.
        float ribs = 0.25 * rt * 0.1 * cos(kRibs * atan2(p.z, p.x + 1e-5));
        trunk = trunk.withDistance((trunk.distance() + ribs) * 0.7);
        if (prm.arms >= 1.0) trunk = R.opSmoothUnion(trunk, arm<R>(p, prm, 0, rt), 0.15);
        if (prm.arms >= 2.0) trunk = R.opSmoothUnion(trunk, arm<R>(p, prm, 1, rt), 0.15);
        if (prm.arms >= 3.0) trunk = R.opSmoothUnion(trunk, arm<R>(p, prm, 2, rt), 0.15);
        return trunk;
    }
}
