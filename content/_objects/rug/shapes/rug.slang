// Generated from rug.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "medallion" 2 "blue" 3 "cream" 4 "red" (0 unused).
import sdf;

public struct SlimeRug : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.0, 0.006, 0.7));
        Aabb b1 = b0.moved(float3(0.0, 0.006, 0.0));
        Aabb b2 = Aabb.around(float3(-0.04, 0.0, 0.0), float3(0.04, 0.0, 0.0), 0.004);
        Aabb b3 = b2.grown(float3(0.0, 0.0, 0.04) * (float3(1.0, 1.0, 35.0) - 1.0) * 0.5);
        Aabb b4 = b3.moved(float3(1.04, 0.004, 0.0));
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = b1.join(b5);
        return b6;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.006, 0.0);
        R v1 = sdfBox<R>(p0, float3(1.0, 0.006, 0.7), 0.004, 4u);
        float v2 = sdfBox<float>(p, float3(1.05, 0.05, 0.75), 0.0, 0u);
        float v3 = sdfBox<float>(p, float3(0.92, 0.1, 0.62), 0.0, 0u);
        float v4 = float.opSubtract(v2, v3);
        R v5 = v4 < 0.0 ? v1.withSlot(3u) : v1;
        float v6 = sdfBox<float>(p, float3(0.9, 0.05, 0.6), 0.0, 0u);
        float v7 = sdfBox<float>(p, float3(0.8, 0.1, 0.5), 0.0, 0u);
        float v8 = float.opSubtract(v6, v7);
        R v9 = v8 < 0.0 ? v5.withSlot(2u) : v5;
        Frame f10 = rotated(p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e11 = extruded(f10.p, 0.05);
        float v12 = sdfRhombus<float>(e11.p, float2(0.4, 0.3), 0u);
        float v13 = e11.apply(v12);
        float v14 = f10.apply(v13);
        R v15 = v14 < 0.0 ? v9.withSlot(1u) : v9;
        Frame f16 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p17 = f16.p - float3(1.04, 0.004, 0.0);
        float3 p18 = repeatCentered(p17, float3(0.0, 0.0, 0.04), float3(1.0, 1.0, 35.0));
        R v19 = sdfCapsule<R>(p18, float3(-0.04, 0.0, 0.0), float3(0.04, 0.0, 0.0), 0.004, 3u);
        R v20 = f16.apply(v19);
        R v21 = R.opUnion(v15, v20);
        return v21;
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
