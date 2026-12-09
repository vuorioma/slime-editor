// Generated from easel.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "linen" 3 "sky" 4 "sun" 5 "hills" (0 unused).
import sdf;

public struct SlimeEasel : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.32, 0.0, 0.1), float3(0.04, 1.75, 0.0), length(float2(0.02, 0.0125)));
        Aabb b1 = b0.mirrored(true, false, false);
        Aabb b2 = Aabb.around(float3(0.0, 1.6, -0.02), float3(0.0, 0.0, -0.6), length(float2(0.02, 0.0125)));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.31, 0.015, 0.035));
        Aabb b4 = b3.moved(float3(0.0, 0.72, 0.06));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.06, 0.02, 0.03));
        Aabb b6 = b5.moved(float3(0.0, 1.33, 0.05));
        Aabb b7 = Aabb.around(float3(0.0, 1.2, 0.0), float3(0.0, 1.7, 0.0), length(float2(0.02, 0.01)));
        Aabb b8 = b1.join(b2);
        Aabb b9 = b8.join(b4);
        Aabb b10 = b9.join(b6);
        Aabb b11 = b10.join(b7);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.3, 0.3, 0.0125));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.29, 0.29, 5e-04));
        Aabb b14 = b13.moved(float3(0.0, 0.0, 0.0127));
        Aabb b15 = b12.join(b14);
        Aabb b16 = b15.turned(rotationAbout(float3(1.0, 0.0, 0.0), -4.0));
        Aabb b17 = b16.moved(float3(0.0, 1.03, 0.08));
        Aabb b18 = b11.join(b17);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfBeam<R>(f0.p, float3(0.32, 0.0, 0.1), float3(0.04, 1.75, 0.0), float2(0.02, 0.0125), 0.005, 1u);
        R v2 = f0.apply(v1);
        R v3 = sdfBeam<R>(p, float3(0.0, 1.6, -0.02), float3(0.0, 0.0, -0.6), float2(0.02, 0.0125), 0.005, 1u);
        float3 p4 = p - float3(0.0, 0.72, 0.06);
        R v5 = sdfBox<R>(p4, float3(0.31, 0.015, 0.035), 0.006, 1u);
        float3 p6 = p - float3(0.0, 1.33, 0.05);
        R v7 = sdfBox<R>(p6, float3(0.06, 0.02, 0.03), 0.006, 1u);
        R v8 = sdfBeam<R>(p, float3(0.0, 1.2, 0.0), float3(0.0, 1.7, 0.0), float2(0.02, 0.01), 0.0, 1u);
        R v9 = R.opUnion(v2, v3);
        R v10 = R.opUnion(v9, v5);
        R v11 = R.opUnion(v10, v7);
        R v12 = R.opUnion(v11, v8);
        float3 p13 = p - float3(0.0, 1.03, 0.08);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), -4.0);
        R v15 = sdfBox<R>(f14.p, float3(0.3, 0.3, 0.0125), 0.004, 2u);
        float3 p16 = f14.p - float3(0.0, 0.0, 0.0127);
        R v17 = sdfBox<R>(p16, float3(0.29, 0.29, 5e-04), 0.0, 5u);
        float3 p18 = f14.p - float3(0.16, 0.16, 0.02);
        float v19 = sdfSphere<float>(p18, 0.06, 0u);
        R v20 = v19 < 0.0 ? v17.withSlot(4u) : v17;
        float3 p21 = f14.p - float3(0.0, 0.12, 0.02);
        float v22 = sdfBox<float>(p21, float3(0.31, 0.18, 0.01), 0.0, 0u);
        R v23 = v22 < 0.0 ? v20.withSlot(3u) : v20;
        R v24 = R.opUnion(v15, v23);
        R v25 = f14.apply(v24);
        R v26 = R.opUnion(v12, v25);
        return v26;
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
