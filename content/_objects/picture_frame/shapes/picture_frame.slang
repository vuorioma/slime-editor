// Generated from picture_frame.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "gilt" 2 "sun" 3 "sea" 4 "boat" 5 "sky" (0 unused).
import sdf;

public struct SlimePictureFrame : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.3, 0.225, 0.02));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.25, 0.175, 0.005));
        Aabb b2 = b1.moved(float3(0.0, 0.0, 0.004));
        Aabb b3 = b0.join(b2);
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b5 = b4.moved(float3(0.0, 0.23, 0.0));
        Aabb b6 = Aabb.around(float3(0.0, 0.33, -0.06), float3(0.0, 0.0, -0.2), length(float2(0.015, 0.005)));
        Aabb b7 = b5.join(b6);
        return b7;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.23, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), -12.0);
        R v2 = sdfBox<R>(f1.p, float3(0.3, 0.225, 0.02), 0.01, 1u);
        float3 p3 = f1.p - float3(0.0, 0.0, 0.02);
        R v4 = sdfBox<R>(p3, float3(0.25, 0.175, 0.015), 0.0, 1u);
        R v5 = R.opSubtract(v2, v4);
        float3 p6 = f1.p - float3(0.0, 0.0, 0.004);
        R v7 = sdfBox<R>(p6, float3(0.25, 0.175, 0.005), 0.0, 5u);
        float3 p8 = f1.p - float3(-0.08, -0.02, 0.01);
        Extrusion e9 = extruded(p8, 0.02);
        float v10 = sdfTriangle<float>(e9.p, float2(0.0, 0.0), float2(0.06, 0.0), float2(0.0, 0.08), 0u);
        float v11 = e9.apply(v10);
        R v12 = v11 < 0.0 ? v7.withSlot(4u) : v7;
        float3 p13 = f1.p - float3(0.0, -0.1, 0.01);
        float v14 = sdfBox<float>(p13, float3(0.26, 0.1, 0.02), 0.0, 0u);
        R v15 = v14 < 0.0 ? v12.withSlot(3u) : v12;
        float3 p16 = f1.p - float3(0.1, 0.04, 0.01);
        float v17 = sdfSphere<float>(p16, 0.04, 0u);
        R v18 = v17 < 0.0 ? v15.withSlot(2u) : v15;
        R v19 = R.opUnion(v5, v18);
        R v20 = f1.apply(v19);
        R v21 = sdfBeam<R>(p, float3(0.0, 0.33, -0.06), float3(0.0, 0.0, -0.2), float2(0.015, 0.005), 0.0, 1u);
        R v22 = R.opUnion(v20, v21);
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
