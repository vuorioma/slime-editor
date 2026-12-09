// Generated from stapler.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "steel" (0 unused).
import sdf;

public struct SlimeStapler : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.085, 0.008, 0.02));
        Aabb b1 = b0.moved(float3(0.0, 0.008, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.085, 0.015), 0.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.018), float3(b2.hi.xy, 0.018));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = b4.moved(float3(0.0, 0.045, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.01, 0.021, 0.01));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.moved(float3(-0.075, 0.026, 0.0));
        Aabb b9 = b1.join(b5);
        Aabb b10 = b9.join(b8);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.015, 0.001, 0.011));
        Aabb b12 = b11.moved(float3(0.065, 0.017, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.08, 0.006, 0.015));
        Aabb b14 = b13.moved(float3(0.0, 0.028, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.003, 0.025, 0.003));
        Aabb b16 = b15.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b17 = b16.moved(float3(-0.075, 0.026, 0.0));
        Aabb b18 = b12.join(b14);
        Aabb b19 = b18.join(b17);
        Aabb b20 = b10.join(b19);
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.008, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.085, 0.008, 0.02), 0.006, 1u);
        float3 p2 = p - float3(0.0, 0.045, 0.0);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e4 = extruded(f3.p, 0.018);
        R v5 = sdfSquircle<R>(e4.p, float2(0.085, 0.015), 5.0, 1u);
        R v6 = e4.apply(v5);
        R v7 = f3.apply(v6);
        float3 p8 = p - float3(-0.075, 0.026, 0.0);
        Frame f9 = rotated(p8, float3(1.0, 0.0, 0.0), 90.0);
        R v10 = sdfCylinder<R>(f9.p, 0.01, 0.021, 0.0, 1u);
        R v11 = f9.apply(v10);
        R v12 = R.opUnion(v1, v7);
        R v13 = R.opUnion(v12, v11);
        float3 p14 = p - float3(0.065, 0.017, 0.0);
        R v15 = sdfBox<R>(p14, float3(0.015, 0.001, 0.011), 8e-04, 2u);
        float3 p16 = p - float3(0.0, 0.028, 0.0);
        R v17 = sdfBox<R>(p16, float3(0.08, 0.006, 0.015), 0.002, 2u);
        float3 p18 = p - float3(-0.075, 0.026, 0.0);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), 90.0);
        R v20 = sdfCylinder<R>(f19.p, 0.003, 0.025, 0.0, 2u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v15, v17);
        R v23 = R.opUnion(v22, v21);
        R v24 = R.opUnion(v13, v23);
        return v24;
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
