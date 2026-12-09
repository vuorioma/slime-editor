// Generated from onion_bulb.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "skin" 2 "root" (0 unused).
import sdf;

public struct SlimeOnionBulb : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-0.05, -0.05, 0.0), float3(0.05, 1.7320508 * (0.05 - 0.01) + 0.01, 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.05, 0.0));
        Aabb b4 = Aabb.around(float3(0.0, 0.12, 0.0), float3(0.006, 0.142, 0.0), max(0.008, 0.001));
        Aabb b5 = b3.join(b4);
        Aabb b6 = Aabb.around(float3(0.0, 0.006, 0.0), float3(0.014, 0.0012, 0.0), 0.0012);
        Aabb b7 = Aabb.around(float3(0.0, 0.006, 0.0), float3(0.008734315, 0.0012, 0.010941287), 0.0012);
        Aabb b8 = Aabb.around(float3(0.0, 0.006, 0.0), float3(-0.003101679, 0.0012, 0.013652091), 0.0012);
        Aabb b9 = Aabb.around(float3(0.0, 0.006, 0.0), float3(-0.012604463, 0.0012, 0.006093235), 0.0012);
        Aabb b10 = Aabb.around(float3(0.0, 0.006, 0.0), float3(-0.012625655, 0.0012, -0.0060492004), 0.0012);
        Aabb b11 = Aabb.around(float3(0.0, 0.006, 0.0), float3(-0.0031493148, 0.0012, -0.0136411805), 0.0012);
        Aabb b12 = Aabb.around(float3(0.0, 0.006, 0.0), float3(0.008696069, 0.0012, -0.010971708), 0.0012);
        Aabb b13 = b6.join(b7);
        Aabb b14 = b13.join(b8);
        Aabb b15 = b14.join(b9);
        Aabb b16 = b15.join(b10);
        Aabb b17 = b16.join(b11);
        Aabb b18 = b17.join(b12);
        Aabb b19 = b5.join(b18);
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        Frame f1 = revolved(p0, 0.0);
        R v2 = sdfEgg<R>(f1.p, 0.05, 0.01, 1u);
        R v3 = f1.apply(v2);
        R v4 = sdfCone<R>(p, float3(0.0, 0.12, 0.0), float3(0.006, 0.142, 0.0), 0.008, 0.001, 1u);
        R v5 = R.opUnion(v3, v4);
        R v6 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(0.014, 0.0012, 0.0), 0.0012, 2u);
        R v7 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(0.008734315, 0.0012, 0.010941287), 0.0012, 2u);
        R v8 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(-0.003101679, 0.0012, 0.013652091), 0.0012, 2u);
        R v9 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(-0.012604463, 0.0012, 0.006093235), 0.0012, 2u);
        R v10 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(-0.012625655, 0.0012, -0.0060492004), 0.0012, 2u);
        R v11 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(-0.0031493148, 0.0012, -0.0136411805), 0.0012, 2u);
        R v12 = sdfCapsule<R>(p, float3(0.0, 0.006, 0.0), float3(0.008696069, 0.0012, -0.010971708), 0.0012, 2u);
        R v13 = R.opUnion(v6, v7);
        R v14 = R.opUnion(v13, v8);
        R v15 = R.opUnion(v14, v9);
        R v16 = R.opUnion(v15, v10);
        R v17 = R.opUnion(v16, v11);
        R v18 = R.opUnion(v17, v12);
        R v19 = R.opUnion(v5, v18);
        return v19;
    }

    // Copies on a grid, counts along each axis centered on the origin; an axis with one copy or no spacing is left
    // alone.
    [Differentiable]
    static float3 repeatCentered(float3 p, no_diff float3 spacing, no_diff float3 counts) {
        bool3 on = bool3(spacing.x > 0.0 && counts.x > 1.0, spacing.y > 0.0 && counts.y > 1.0, spacing.z > 0.0 && counts.z > 1.0);
        float3 s = select(on, spacing, float3(1.0));
        float3 middle = (counts - 1.0) * 0.5;
        float3 cell = clamp(round(p / s + middle), 0.0, counts - 1.0);
        return select(on, p - s * (cell - middle), p);
    }

    // The turn of the motion of a point mirrored across the plane facing n: the reflection, on the far side.
    static float3x3 mirrorTurn(float d, float3 n) {
        float3x3 identity = float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);
        return d < 0.0 ? identity - 2.0 * float3x3(n.x * n, n.y * n, n.z * n) : identity;
    }

    // A part and its mirror image across the plane through the origin facing n, modeled on the side n points to.
    [Differentiable]
    static Frame mirrorAcross(float3 p, no_diff float3 n) {
        float d = dot(p, n);
        return Frame(p - 2.0 * min(d, 0.0) * n, no_diff(mirrorTurn(d, n)), 1.0);
    }

    // A part scaled by k per axis: the distance by the smallest, so it stays an underestimate.
    [Differentiable]
    static Frame scaledUneven(float3 p, no_diff float3 k) {
        return Frame(p / k, float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1), min(k.x, min(k.y, k.z)));
    }

    // The box of a part on a bone, where the bone is now; at rest without a pose.
    static Aabb boneBox(Bone bone, Aabb box) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return box;
        BoneMatrix m = pose.bone(bone.index);
        return box.turned(m.linear()).moved(m.translation());
    }

    // The box of a part in the box overlap of two.
    static Aabb overlap(Aabb a, Aabb b) { return Aabb(max(a.lo, b.lo), min(a.hi, b.hi)); }
}
