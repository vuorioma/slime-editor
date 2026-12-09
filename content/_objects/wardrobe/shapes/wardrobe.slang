// Generated from wardrobe.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "brass" (0 unused).
import sdf;

public struct SlimeWardrobe : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.48, 0.04, 0.28));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.5, 0.96, 0.3));
        Aabb b3 = b2.moved(float3(0.0, 1.04, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.53, 0.03, 0.32));
        Aabb b5 = b4.moved(float3(0.0, 2.03, 0.01));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.48, 0.93, 0.0125));
        Aabb b7 = b6.moved(float3(0.0, 1.04, 0.31));
        Aabb b8 = b1.join(b3);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b9.join(b7);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.007, 0.15, 0.007));
        Aabb b12 = b11.moved(float3(0.04, 1.1, 0.335));
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = b10.join(b13);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.48, 0.04, 0.28), 0.004, 1u);
        float3 p2 = p - float3(0.0, 1.04, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.5, 0.96, 0.3), 0.006, 1u);
        float3 p4 = p - float3(0.0, 2.03, 0.01);
        R v5 = sdfBox<R>(p4, float3(0.53, 0.03, 0.32), 0.01, 1u);
        float3 p6 = p - float3(0.0, 1.04, 0.31);
        R v7 = sdfBox<R>(p6, float3(0.48, 0.93, 0.0125), 0.004, 1u);
        float3 p8 = p - float3(0.0, 1.04, 0.31);
        R v9 = sdfBox<R>(p8, float3(0.003, 0.95, 0.02), 0.0, 1u);
        float3 p10 = p - float3(0.0, 1.04, 0.325);
        float3 p11 = repeatCentered(p10, float3(0.48, 0.0, 0.0), float3(2.0, 1.0, 1.0));
        R v12 = sdfBox<R>(p11, float3(0.18, 0.8, 0.006), 0.005, 1u);
        R v13 = R.opSubtract(v7, v9);
        R v14 = R.opSubtract(v13, v12);
        R v15 = R.opUnion(v1, v3);
        R v16 = R.opUnion(v15, v5);
        R v17 = R.opUnion(v16, v14);
        Frame f18 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p19 = f18.p - float3(0.04, 1.1, 0.335);
        R v20 = sdfCylinder<R>(p19, 0.007, 0.15, 0.003, 2u);
        R v21 = f18.apply(v20);
        R v22 = R.opUnion(v17, v21);
        return v22;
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
