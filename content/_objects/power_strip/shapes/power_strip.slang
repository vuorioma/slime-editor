// Generated from power_strip.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "plastic" 2 "socket" 3 "switch" 4 "cable" (0 unused).
import sdf;

public struct SlimePowerStrip : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.15, 0.018), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.0275), float3(b0.hi.xy, 0.0275));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.018, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.018, 0.002, 0.018));
        Aabb b5 = b4.grown(float3(0.06, 0.0, 0.0) * (float3(4.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b6 = b5.moved(float3(0.02, 0.03, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.015, 0.004, 0.01));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 8.0));
        Aabb b9 = b8.moved(float3(-0.12, 0.037, 0.0));
        float3 c10 = float3(-0.15, 0.015, 0.0);
        float3 c11 = float3(-0.2, 0.004, 0.0);
        float3 c12 = float3(-0.25, 0.004, 0.06);
        float3 c13 = float3(-0.3, 0.004, 0.02);
        float3 c14 = float3(-0.36, 0.004, -0.04);
        Aabb b15 = Aabb.around(c10, c11, 0.0).join(Aabb.around(c11, c12, 0.0)).join(Aabb.around(c12, c13, 0.0)).join(Aabb.around(c13, c14, 0.0));
        Aabb b16 = b15.grown(float3((0.003 * max(1.0, 1.0))));
        Aabb b17 = b3.join(b6);
        Aabb b18 = b17.join(b9);
        Aabb b19 = b18.join(b16);
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.018, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.0275);
        R v3 = sdfSquircle<R>(e2.p, float2(0.15, 0.018), 6.0, 1u);
        R v4 = e2.apply(v3);
        R v5 = f1.apply(v4);
        float3 p6 = p - float3(0.02, 0.036, 0.0);
        float3 p7 = repeatCentered(p6, float3(0.06, 0.0, 0.0), float3(4.0, 1.0, 1.0));
        R v8 = sdfCylinder<R>(p7, 0.018, 0.006, 0.0, 1u);
        R v9 = R.opSubtract(v5, v8);
        float3 p10 = p - float3(0.02, 0.03, 0.0);
        float3 p11 = repeatCentered(p10, float3(0.06, 0.0, 0.0), float3(4.0, 1.0, 1.0));
        R v12 = sdfCylinder<R>(p11, 0.018, 0.002, 0.0, 2u);
        Frame f13 = mirrorAcross(p11, float3(1.0, 0.0, 0.0));
        float3 p14 = f13.p - float3(0.009, 0.0, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.0025, 0.01, 0.0, 2u);
        R v16 = f13.apply(v15);
        R v17 = R.opSubtract(v12, v16);
        float3 p18 = p - float3(-0.12, 0.037, 0.0);
        Frame f19 = rotated(p18, float3(0.0, 0.0, 1.0), 8.0);
        R v20 = sdfBox<R>(f19.p, float3(0.015, 0.004, 0.01), 0.003, 3u);
        R v21 = f19.apply(v20);
        float3 q22 = p;
        float3 c23 = float3(-0.15, 0.015, 0.0);
        float3 c24 = float3(-0.2, 0.004, 0.0);
        float3 c25 = float3(-0.25, 0.004, 0.06);
        float3 c26 = float3(-0.3, 0.004, 0.02);
        float3 c27 = float3(-0.36, 0.004, -0.04);
        CurveHit h28 = CurveHit.start();
        h28 = no_diff(curveLine(h28, q22, c23, c24));
        h28 = no_diff(curveLine(h28, q22, c24, c25));
        h28 = no_diff(curveLine(h28, q22, c25, c26));
        h28 = no_diff(curveLine(h28, q22, c26, c27));
        R v29 = sdfWire<R>(q22, h28, 0.003, 0.003 * 1.0, 4u);
        R v30 = R.opUnion(v9, v17);
        R v31 = R.opUnion(v30, v21);
        R v32 = R.opUnion(v31, v29);
        return v32;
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
