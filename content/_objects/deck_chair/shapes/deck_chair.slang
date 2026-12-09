// Generated from deck_chair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "white" 3 "canvas" (0 unused).
import sdf;

public struct SlimeDeckChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.28, 0.0, -0.45), float3(0.28, 0.95, 0.05), length(float2(0.015, 0.025)));
        Aabb b1 = Aabb.around(float3(0.28, 0.0, 0.45), float3(0.28, 0.5, -0.15), length(float2(0.015, 0.02)));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.around(float3(-0.29, 0.9, 0.02), float3(0.29, 0.9, 0.02), 0.016);
        Aabb b5 = Aabb.around(float3(-0.29, 0.32, 0.4), float3(0.29, 0.32, 0.4), 0.016);
        Aabb b6 = Aabb.around(float3(-0.29, 0.1, -0.35), float3(0.29, 0.1, -0.35), 0.016);
        Aabb b7 = b3.join(b4);
        Aabb b8 = b7.join(b5);
        Aabb b9 = b8.join(b6);
        Aabb b10 = Aabb.around(float3(-0.26, 0.0, 0.0), float3(0.26, 0.0, 0.0), 0.95);
        Aabb b11 = b10.grown(float3(0.002));
        Aabb b12 = b11.moved(float3(0.0, 1.0, 0.85));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.3, 0.31, 0.21));
        Aabb b14 = b13.moved(float3(0.0, 0.58, 0.2));
        Aabb b15 = overlap(b12, b14);
        Aabb b16 = b9.join(b15);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfBeam<R>(f0.p, float3(0.28, 0.0, -0.45), float3(0.28, 0.95, 0.05), float2(0.015, 0.025), 0.006, 1u);
        R v2 = sdfBeam<R>(f0.p, float3(0.28, 0.0, 0.45), float3(0.28, 0.5, -0.15), float2(0.015, 0.02), 0.006, 1u);
        R v3 = R.opUnion(v1, v2);
        R v4 = f0.apply(v3);
        R v5 = sdfCylinder<R>(p, float3(-0.29, 0.9, 0.02), float3(0.29, 0.9, 0.02), 0.016, 0.0, 1u);
        R v6 = sdfCylinder<R>(p, float3(-0.29, 0.32, 0.4), float3(0.29, 0.32, 0.4), 0.016, 0.0, 1u);
        R v7 = sdfCylinder<R>(p, float3(-0.29, 0.1, -0.35), float3(0.29, 0.1, -0.35), 0.016, 0.0, 1u);
        R v8 = R.opUnion(v4, v5);
        R v9 = R.opUnion(v8, v6);
        R v10 = R.opUnion(v9, v7);
        float3 p11 = p - float3(0.0, 1.0, 0.85);
        R v12 = sdfCylinder<R>(p11, float3(-0.26, 0.0, 0.0), float3(0.26, 0.0, 0.0), 0.95, 0.0, 3u);
        R v13 = onion(v12, 0.002);
        float3 p14 = p - float3(0.0, 0.58, 0.2);
        R v15 = sdfBox<R>(p14, float3(0.3, 0.31, 0.21), 0.0, 3u);
        R v16 = R.opIntersect(v13, v15);
        float3 p17 = repeatCentered(p, float3(0.1, 0.0, 0.0), float3(6.0, 1.0, 1.0));
        float v18 = sdfBox<float>(p17, float3(0.025, 1.5, 1.5), 0.0, 0u);
        R v19 = v18 < 0.0 ? v16.withSlot(2u) : v16;
        R v20 = R.opUnion(v10, v19);
        return v20;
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
