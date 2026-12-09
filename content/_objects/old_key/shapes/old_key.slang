// Generated from old_key.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "iron" (0 unused).
import sdf;

public struct SlimeOldKey : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.017), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.003), float3(b0.hi.xy, 0.003));
        Aabb b2 = b1.moved(float3(-0.04, 0.0, 0.0));
        Aabb b3 = Aabb.around(float3(-0.024, 0.0, 0.0), float3(0.065, 0.0, 0.0), 0.0035);
        Aabb b4 = Aabb.around(float3(-0.02, 0.0, 0.0), float3(-0.014, 0.0, 0.0), 0.005);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.01, 0.009, 0.002));
        Aabb b6 = b5.moved(float3(0.055, -0.011, 0.0));
        Aabb b7 = b2.join(b3);
        Aabb b8 = b7.join(b4);
        Aabb b9 = b8.join(b6);
        Aabb b10 = b9.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b11 = b10.moved(float3(0.0, 0.005, 0.0));
        return b11;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.005, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        float3 p2 = f1.p - float3(-0.04, 0.0, 0.0);
        Extrusion e3 = extruded(p2, 0.003);
        R v4 = sdfCircle<R>(e3.p, 0.017, 1u);
        float3 p5 = e3.p - float3(float2(0.005, 0.0), 0.0);
        R v6 = sdfCircle<R>(p5, 0.005, 1u);
        float3 p7 = e3.p - float3(float2(-0.004, 0.005), 0.0);
        R v8 = sdfCircle<R>(p7, 0.005, 1u);
        float3 p9 = e3.p - float3(float2(-0.004, -0.005), 0.0);
        R v10 = sdfCircle<R>(p9, 0.005, 1u);
        R v11 = R.opUnion(v6, v8);
        R v12 = R.opUnion(v11, v10);
        R v13 = R.opSubtract(v4, v12);
        R v14 = e3.apply(v13);
        R v15 = sdfCylinder<R>(f1.p, float3(-0.024, 0.0, 0.0), float3(0.065, 0.0, 0.0), 0.0035, 0.0, 1u);
        R v16 = sdfCylinder<R>(f1.p, float3(-0.02, 0.0, 0.0), float3(-0.014, 0.0, 0.0), 0.005, 0.001, 1u);
        float3 p17 = f1.p - float3(0.055, -0.011, 0.0);
        R v18 = sdfBox<R>(p17, float3(0.01, 0.009, 0.002), 0.0, 1u);
        float3 p19 = p17 - float3(0.002, -0.004, 0.0);
        R v20 = sdfBox<R>(p19, float3(0.0025, 0.006, 0.005), 0.0, 1u);
        float3 p21 = p17 - float3(-0.006, -0.007, 0.0);
        R v22 = sdfBox<R>(p21, float3(0.002, 0.004, 0.005), 0.0, 1u);
        R v23 = R.opSubtract(v18, v20);
        R v24 = R.opSubtract(v23, v22);
        R v25 = R.opUnion(v14, v15);
        R v26 = R.opUnion(v25, v16);
        R v27 = R.opUnion(v26, v24);
        R v28 = f1.apply(v27);
        return v28;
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
