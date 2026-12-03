// Generated from pitchfork.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" (0 unused).
import sdf;

public struct SealPitchfork : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.42, 0.0), float3(0.0, 1.5, 0.0), 0.015);
        Aabb b1 = Aabb.around(float3(0.0, 0.36, 0.0), float3(0.0, 0.45, 0.0), 0.018);
        Aabb b2 = Aabb(min(min(float3(0.0, 0.37, 0.0), float3(0.0, 0.33, 0.0)), float3(0.0, 0.3, 0.0)), max(max(float3(0.0, 0.37, 0.0), float3(0.0, 0.33, 0.0)), float3(0.0, 0.3, 0.0))).grown(float3(max(0.012, 0.01)));
        Aabb b3 = Aabb(min(min(float3(0.0, 0.31, 0.0), float3(-0.077, 0.27, 0.0)), float3(-0.07, 0.0, 0.02)), max(max(float3(0.0, 0.31, 0.0), float3(-0.077, 0.27, 0.0)), float3(-0.07, 0.0, 0.02))).grown(float3(max(0.006, 0.003)));
        Aabb b4 = Aabb(min(min(float3(0.0, 0.31, 0.0), float3(0.0, 0.27, 0.0)), float3(0.0, 0.0, 0.02)), max(max(float3(0.0, 0.31, 0.0), float3(0.0, 0.27, 0.0)), float3(0.0, 0.0, 0.02))).grown(float3(max(0.006, 0.003)));
        Aabb b5 = Aabb(min(min(float3(0.0, 0.31, 0.0), float3(0.077, 0.27, 0.0)), float3(0.07, 0.0, 0.02)), max(max(float3(0.0, 0.31, 0.0), float3(0.077, 0.27, 0.0)), float3(0.07, 0.0, 0.02))).grown(float3(max(0.006, 0.003)));
        Aabb b6 = b1.join(b2);
        Aabb b7 = b6.join(b3);
        Aabb b8 = b7.join(b4);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b0.join(b9);
        return b10;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(0.0, 0.42, 0.0), float3(0.0, 1.5, 0.0), 0.015, 0.005, 1u);
        R v1 = sdfCylinder<R>(p, float3(0.0, 0.36, 0.0), float3(0.0, 0.45, 0.0), 0.018, 0.003, 2u);
        R v2 = sdfCurve<R>(p, float3(0.0, 0.37, 0.0), float3(0.0, 0.33, 0.0), float3(0.0, 0.3, 0.0), 0.012, 0.01, 2u);
        R v3 = sdfCurve<R>(p, float3(0.0, 0.31, 0.0), float3(-0.077, 0.27, 0.0), float3(-0.07, 0.0, 0.02), 0.006, 0.003, 2u);
        R v4 = sdfCurve<R>(p, float3(0.0, 0.31, 0.0), float3(0.0, 0.27, 0.0), float3(0.0, 0.0, 0.02), 0.006, 0.003, 2u);
        R v5 = sdfCurve<R>(p, float3(0.0, 0.31, 0.0), float3(0.077, 0.27, 0.0), float3(0.07, 0.0, 0.02), 0.006, 0.003, 2u);
        R v6 = R.opUnion(v1, v2);
        R v7 = R.opUnion(v6, v3);
        R v8 = R.opUnion(v7, v4);
        R v9 = R.opUnion(v8, v5);
        R v10 = R.opUnion(v0, v9);
        return v10;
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
