// Generated from moon_lamp.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "brass" 3 "glow" (0 unused).
import sdf;

public struct SlimeMoonLamp : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.08, 0.015, 0.08));
        Aabb b1 = b0.moved(float3(0.0, 0.015, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, 0.03, 0.0), float3(0.0, 0.1, 0.0), 0.005);
        Aabb b3 = Aabb.around(float3(0.07, 0.26, 0.0), float3(0.07, 0.2, 0.0), 0.0012);
        Aabb b4 = b2.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.11), 0.0));
        Aabb b6 = b5.grown(float3(0.006));
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.0175), float3(b6.hi.xy, 0.0175));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 30.0));
        Aabb b9 = b8.moved(float3(-0.02, 0.2, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(float2(0.016), 0.0));
        Aabb b11 = b10.grown(float3(0.002));
        Aabb b12 = Aabb(float3(b11.lo.xy, -0.004), float3(b11.hi.xy, 0.004));
        Aabb b13 = b12.moved(float3(0.07, 0.19, 0.0));
        Aabb b14 = b9.join(b13);
        Aabb b15 = b1.join(b4);
        Aabb b16 = b15.join(b14);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.08, 0.015, 0.008, 1u);
        R v2 = sdfCylinder<R>(p, float3(0.0, 0.03, 0.0), float3(0.0, 0.1, 0.0), 0.005, 0.0, 2u);
        R v3 = sdfCylinder<R>(p, float3(0.07, 0.26, 0.0), float3(0.07, 0.2, 0.0), 0.0012, 0.0, 2u);
        R v4 = R.opUnion(v2, v3);
        float3 p5 = p - float3(-0.02, 0.2, 0.0);
        Frame f6 = rotated(p5, float3(0.0, 0.0, 1.0), 30.0);
        Extrusion e7 = extruded(f6.p, 0.0175);
        R v8 = sdfMoon<R>(e7.p, 0.11, 0.09, 0.06, 3u);
        R v9 = rounded(v8, 0.006);
        R v10 = e7.apply(v9);
        R v11 = f6.apply(v10);
        float3 p12 = p - float3(0.07, 0.19, 0.0);
        Extrusion e13 = extruded(p12, 0.004);
        R v14 = sdfStar<R>(e13.p, 0.016, 0.007, uint(5), 3u);
        R v15 = rounded(v14, 0.002);
        R v16 = e13.apply(v15);
        R v17 = R.opUnion(v11, v16);
        R v18 = R.opUnion(v1, v4);
        R v19 = R.opUnion(v18, v17);
        return v19;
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
