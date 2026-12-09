// Generated from soccer_ball.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "black" 2 "white" (0 unused).
import sdf;

public struct SlimeSoccerBall : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11));
        Aabb b1 = b0.moved(float3(0.0, 0.11, 0.0));
        return b1;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.11, 0.0);
        R v1 = sdfSphere<R>(p0, 0.11, 2u);
        float3 p2 = p0 - float3(0.0, 0.057831302, 0.093571045);
        float v3 = sdfSphere<float>(p2, 0.042, 0u);
        float3 p4 = p0 - float3(0.0, -0.057831302, 0.093571045);
        float v5 = sdfSphere<float>(p4, 0.042, 0u);
        float3 p6 = p0 - float3(0.0, 0.057831302, -0.093571045);
        float v7 = sdfSphere<float>(p6, 0.042, 0u);
        float3 p8 = p0 - float3(0.0, -0.057831302, -0.093571045);
        float v9 = sdfSphere<float>(p8, 0.042, 0u);
        float3 p10 = p0 - float3(0.057831302, 0.093571045, 0.0);
        float v11 = sdfSphere<float>(p10, 0.042, 0u);
        float3 p12 = p0 - float3(-0.057831302, 0.093571045, 0.0);
        float v13 = sdfSphere<float>(p12, 0.042, 0u);
        float3 p14 = p0 - float3(0.057831302, -0.093571045, 0.0);
        float v15 = sdfSphere<float>(p14, 0.042, 0u);
        float3 p16 = p0 - float3(-0.057831302, -0.093571045, 0.0);
        float v17 = sdfSphere<float>(p16, 0.042, 0u);
        float3 p18 = p0 - float3(0.093571045, 0.0, 0.057831302);
        float v19 = sdfSphere<float>(p18, 0.042, 0u);
        float3 p20 = p0 - float3(-0.093571045, 0.0, 0.057831302);
        float v21 = sdfSphere<float>(p20, 0.042, 0u);
        float3 p22 = p0 - float3(0.093571045, 0.0, -0.057831302);
        float v23 = sdfSphere<float>(p22, 0.042, 0u);
        float3 p24 = p0 - float3(-0.093571045, 0.0, -0.057831302);
        float v25 = sdfSphere<float>(p24, 0.042, 0u);
        float v26 = float.opUnion(v3, v5);
        float v27 = float.opUnion(v26, v7);
        float v28 = float.opUnion(v27, v9);
        float v29 = float.opUnion(v28, v11);
        float v30 = float.opUnion(v29, v13);
        float v31 = float.opUnion(v30, v15);
        float v32 = float.opUnion(v31, v17);
        float v33 = float.opUnion(v32, v19);
        float v34 = float.opUnion(v33, v21);
        float v35 = float.opUnion(v34, v23);
        float v36 = float.opUnion(v35, v25);
        R v37 = v36 < 0.0 ? v1.withSlot(1u) : v1;
        return v37;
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
