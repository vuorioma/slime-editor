// Generated from tablet.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stand" 2 "screen" 3 "body" 4 "camera" (0 unused).
import sdf;

public struct SlimeTablet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(float3(float2(-0.035, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.028, 0.11), 0.0)), max(max(float3(float2(-0.035, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.028, 0.11), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.06), float3(b0.hi.xy, 0.06));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(float2(0.125, 0.085), 0.0));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.0035), float3(b3.hi.xy, 0.0035));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.002));
        Aabb b7 = b6.moved(float3(0.0, 0.079, 0.0035));
        Aabb b8 = b5.join(b7);
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), -30.0));
        Aabb b10 = b9.moved(float3(0.0, 0.078, 0.0));
        Aabb b11 = b2.join(b10);
        return b11;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e1 = extruded(f0.p, 0.06);
        float2 corners2[3] = { float2(-0.035, 0.0), float2(0.07, 0.0), float2(0.028, 0.11) };
        R v3 = sdfPolygon<R, 3>(e1.p, corners2, 1u);
        R v4 = e1.apply(v3);
        R v5 = f0.apply(v4);
        float3 p6 = p - float3(0.0, 0.078, 0.0);
        Frame f7 = rotated(p6, float3(1.0, 0.0, 0.0), -30.0);
        Frame f8 = rotated(f7.p, float3(1.0, 0.0, 0.0), 0.0);
        Extrusion e9 = extruded(f8.p, 0.0035);
        R v10 = sdfSquircle<R>(e9.p, float2(0.125, 0.085), 8.0, 3u);
        R v11 = e9.apply(v10);
        R v12 = f8.apply(v11);
        float3 p13 = f7.p - float3(0.0, 0.0, 0.004);
        float v14 = sdfBox<float>(p13, float3(0.1175, 0.0775, 0.001), 0.0, 0u);
        R v15 = v14 < 0.0 ? v12.withSlot(2u) : v12;
        float3 p16 = f7.p - float3(0.0, 0.079, 0.0035);
        R v17 = sdfSphere<R>(p16, 0.002, 4u);
        R v18 = R.opUnion(v15, v17);
        R v19 = f7.apply(v18);
        R v20 = R.opUnion(v5, v19);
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
