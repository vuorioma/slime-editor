// Generated from wrench.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" (0 unused).
import sdf;

public struct SlimeWrench : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.075, 0.008), 0.0));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b2 = b1.moved(float3(float2(0.085, 0.0), 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(float2(0.018), 0.0));
        Aabb b4 = b3.moved(float3(float2(-0.085, 0.0), 0.0));
        Aabb b5 = b0.join(b2);
        Aabb b6 = b5.join(b4);
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.003), float3(b6.hi.xy, 0.003));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(0.0, 0.003, 0.0));
        return b9;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.003, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.003);
        R v3 = sdfRectangle<R>(e2.p, float2(0.075, 0.008), 0.004, 1u);
        float3 p4 = e2.p - float3(float2(0.085, 0.0), 0.0);
        R v5 = sdfCircle<R>(p4, 0.02, 1u);
        float3 p6 = p4 - float3(float2(0.014, 0.0), 0.0);
        R v7 = sdfRectangle<R>(p6, float2(0.016, 0.008), 0.0, 1u);
        R v8 = R.opSubtract(v5, v7);
        float3 p9 = e2.p - float3(float2(-0.085, 0.0), 0.0);
        R v10 = sdfCircle<R>(p9, 0.018, 1u);
        R v11 = sdfRegularPolygon<R>(p9, 0.011, uint(6), 1u);
        R v12 = R.opSubtract(v10, v11);
        R v13 = R.opUnion(v3, v8);
        R v14 = R.opUnion(v13, v12);
        R v15 = e2.apply(v14);
        R v16 = f1.apply(v15);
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
