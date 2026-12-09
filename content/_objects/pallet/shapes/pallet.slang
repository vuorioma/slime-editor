// Generated from pallet.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" (0 unused).
import sdf;

public struct SlimePallet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.6, 0.011, 0.05));
        Aabb b1 = b0.grown(float3(0.0, 0.0, 0.36) * (float3(1.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b2 = b1.moved(float3(0.0, 0.011, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.05, 0.038, 0.05));
        Aabb b4 = b3.grown(float3(0.55, 0.0, 0.36) * (float3(3.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b5 = b4.moved(float3(0.0, 0.06, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.6, 0.011, 0.05));
        Aabb b7 = b6.grown(float3(0.0, 0.0, 0.36) * (float3(1.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b8 = b7.moved(float3(0.0, 0.109, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.07, 0.011, 0.4));
        Aabb b10 = b9.grown(float3(0.27, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b11 = b10.moved(float3(0.0, 0.131, 0.0));
        Aabb b12 = b2.join(b5);
        Aabb b13 = b12.join(b8);
        Aabb b14 = b13.join(b11);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.011, 0.0);
        float3 p1 = repeatCentered(p0, float3(0.0, 0.0, 0.36), float3(1.0, 1.0, 3.0));
        R v2 = sdfBox<R>(p1, float3(0.6, 0.011, 0.05), 0.003, 1u);
        float3 p3 = p - float3(0.0, 0.06, 0.0);
        float3 p4 = repeatCentered(p3, float3(0.55, 0.0, 0.36), float3(3.0, 1.0, 3.0));
        R v5 = sdfBox<R>(p4, float3(0.05, 0.038, 0.05), 0.004, 1u);
        float3 p6 = p - float3(0.0, 0.109, 0.0);
        float3 p7 = repeatCentered(p6, float3(0.0, 0.0, 0.36), float3(1.0, 1.0, 3.0));
        R v8 = sdfBox<R>(p7, float3(0.6, 0.011, 0.05), 0.003, 1u);
        float3 p9 = p - float3(0.0, 0.131, 0.0);
        float3 p10 = repeatCentered(p9, float3(0.27, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        R v11 = sdfBox<R>(p10, float3(0.07, 0.011, 0.4), 0.003, 1u);
        R v12 = R.opUnion(v2, v5);
        R v13 = R.opUnion(v12, v8);
        R v14 = R.opUnion(v13, v11);
        return v14;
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
