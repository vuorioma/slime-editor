// Generated from picket_fence.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" (0 unused).
import sdf;

public struct SlimePicketFence : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.05, 0.55, 0.05));
        Aabb b1 = b0.moved(float3(1.15, 0.55, 0.0));
        Aabb b2 = b1.mirrored(true, false, false);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.05, 0.03, 0.05));
        Aabb b4 = b3.moved(float3(1.15, 1.1, 0.0));
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = Aabb.centered(float3(0.0), float3(1.1, 0.04, 0.015));
        Aabb b7 = b6.moved(float3(0.0, 0.25, -0.01));
        Aabb b8 = Aabb.centered(float3(0.0), float3(1.1, 0.04, 0.015));
        Aabb b9 = b8.moved(float3(0.0, 0.75, -0.01));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.045, 0.45, 0.01));
        Aabb b11 = b10.moved(float3(0.0, 0.45, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.0318, 0.0318, 0.01));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 0.0, 1.0), 45.0));
        Aabb b14 = b13.moved(float3(0.0, 0.9, 0.0));
        Aabb b15 = b11.join(b14);
        Aabb b16 = b15.grown(float3(0.18, 0.0, 0.0) * (float3(12.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b17 = b16.moved(float3(0.0, 0.0, 0.015));
        Aabb b18 = b2.join(b5);
        Aabb b19 = b18.join(b7);
        Aabb b20 = b19.join(b9);
        Aabb b21 = b20.join(b17);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(1.15, 0.55, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.05, 0.55, 0.05), 0.01, 1u);
        R v3 = f0.apply(v2);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(1.15, 1.1, 0.0);
        R v6 = sdfPyramid<R>(p5, 0.05, 0.03, 1u);
        R v7 = f4.apply(v6);
        float3 p8 = p - float3(0.0, 0.25, -0.01);
        R v9 = sdfBox<R>(p8, float3(1.1, 0.04, 0.015), 0.0, 1u);
        float3 p10 = p - float3(0.0, 0.75, -0.01);
        R v11 = sdfBox<R>(p10, float3(1.1, 0.04, 0.015), 0.0, 1u);
        float3 p12 = p - float3(0.0, 0.0, 0.015);
        float3 p13 = repeatCentered(p12, float3(0.18, 0.0, 0.0), float3(12.0, 1.0, 1.0));
        float3 p14 = p13 - float3(0.0, 0.45, 0.0);
        R v15 = sdfBox<R>(p14, float3(0.045, 0.45, 0.01), 0.0, 1u);
        float3 p16 = p13 - float3(0.0, 0.9, 0.0);
        Frame f17 = rotated(p16, float3(0.0, 0.0, 1.0), 45.0);
        R v18 = sdfBox<R>(f17.p, float3(0.0318, 0.0318, 0.01), 0.0, 1u);
        R v19 = f17.apply(v18);
        R v20 = R.opUnion(v15, v19);
        R v21 = R.opUnion(v3, v7);
        R v22 = R.opUnion(v21, v9);
        R v23 = R.opUnion(v22, v11);
        R v24 = R.opUnion(v23, v20);
        return v24;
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
