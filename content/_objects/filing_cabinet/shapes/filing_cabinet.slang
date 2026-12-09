// Generated from filing_cabinet.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "chrome" (0 unused).
import sdf;

public struct SlimeFilingCabinet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.235, 0.66, 0.31));
        Aabb b1 = b0.moved(float3(0.0, 0.66, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.225, 0.15, 0.006));
        Aabb b3 = b2.grown(float3(0.0, 0.32, 0.0) * (float3(1.0, 4.0, 1.0) - 1.0) * 0.5);
        Aabb b4 = b3.moved(float3(0.0, 0.66, 0.31));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.035, 0.0175, 0.001));
        Aabb b6 = b5.grown(float3(0.0, 0.32, 0.0) * (float3(1.0, 4.0, 1.0) - 1.0) * 0.5);
        Aabb b7 = b6.moved(float3(0.0, 0.73, 0.318));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.01, 0.003, 0.01));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.moved(float3(0.18, 1.27, 0.312));
        Aabb b11 = b7.join(b10);
        Aabb b12 = b1.join(b4);
        Aabb b13 = b12.join(b11);
        return b13;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.66, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.235, 0.66, 0.31), 0.006, 1u);
        float3 p2 = p - float3(0.0, 0.66, 0.31);
        float3 p3 = repeatCentered(p2, float3(0.0, 0.32, 0.0), float3(1.0, 4.0, 1.0));
        R v4 = sdfBox<R>(p3, float3(0.225, 0.15, 0.006), 0.003, 1u);
        float3 p5 = p3 - float3(0.0, 0.04, 0.006);
        R v6 = sdfBox<R>(p5, float3(0.07, 0.015, 0.006), 0.005, 1u);
        R v7 = R.opSubtract(v4, v6);
        float3 p8 = p - float3(0.0, 0.73, 0.318);
        float3 p9 = repeatCentered(p8, float3(0.0, 0.32, 0.0), float3(1.0, 4.0, 1.0));
        R v10 = sdfBox<R>(p9, float3(0.035, 0.0175, 0.001), 0.001, 2u);
        float3 p11 = p - float3(0.18, 1.27, 0.312);
        Frame f12 = rotated(p11, float3(1.0, 0.0, 0.0), 90.0);
        R v13 = sdfCylinder<R>(f12.p, 0.01, 0.003, 0.0, 2u);
        R v14 = f12.apply(v13);
        R v15 = R.opUnion(v10, v14);
        R v16 = R.opUnion(v1, v7);
        R v17 = R.opUnion(v16, v15);
        return v17;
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
