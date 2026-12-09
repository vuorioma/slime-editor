// Generated from hammer.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" (0 unused).
import sdf;

public struct SlimeHammer : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.014, 0.011), 0.0));
        Aabb b1 = b0.grown(float3(0.002));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.165), float3(b1.hi.xy, 0.165));
        Aabb b3 = b2.moved(float3(0.0, 0.014, 0.01));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.045, 0.015, 0.014));
        Aabb b5 = b4.moved(float3(0.0, 0.015, 0.165));
        Aabb b6 = Aabb.around(float3(-0.04, 0.015, 0.165), float3(-0.07, 0.015, 0.165), 0.016);
        Aabb b7 = Aabb.around(float3(0.04, 0.015, 0.165), float3(0.11, 0.015, 0.135), max(0.014, 0.004));
        Aabb b8 = b5.join(b6);
        Aabb b9 = b8.join(b7);
        Aabb b10 = b3.join(b9);
        return b10;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.014, 0.01);
        Extrusion e1 = extruded(p0, 0.165);
        R v2 = sdfEllipse<R>(e1.p, float2(0.014, 0.011), 1u);
        R v3 = rounded(v2, 0.002);
        R v4 = e1.apply(v3);
        float3 p5 = p - float3(0.0, 0.015, 0.165);
        R v6 = sdfBox<R>(p5, float3(0.045, 0.015, 0.014), 0.003, 2u);
        R v7 = sdfCylinder<R>(p, float3(-0.04, 0.015, 0.165), float3(-0.07, 0.015, 0.165), 0.016, 0.003, 2u);
        R v8 = sdfCone<R>(p, float3(0.04, 0.015, 0.165), float3(0.11, 0.015, 0.135), 0.014, 0.004, 2u);
        float3 p9 = p - float3(0.09, 0.015, 0.15);
        Frame f10 = rotated(p9, float3(0.0, 1.0, 0.0), -25.0);
        R v11 = sdfBox<R>(f10.p, float3(0.04, 0.0025, 0.006), 0.0, 2u);
        R v12 = f10.apply(v11);
        R v13 = R.opSubtract(v8, v12);
        R v14 = R.opUnion(v6, v7);
        R v15 = R.opUnion(v14, v13);
        R v16 = R.opUnion(v4, v15);
        return v16;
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
