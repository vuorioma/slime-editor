// Generated from calculator.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "display" 3 "solar" 4 "key" 5 "orange" (0 unused).
import sdf;

public struct SlimeCalculator : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(float3(float2(-0.08, 0.0), 0.0), float3(float2(0.08, 0.0), 0.0)), float3(float2(0.08, 0.012), 0.0)), float3(float2(-0.08, 0.02), 0.0)), max(max(max(float3(float2(-0.08, 0.0), 0.0), float3(float2(0.08, 0.0), 0.0)), float3(float2(0.08, 0.012), 0.0)), float3(float2(-0.08, 0.02), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.05), float3(b0.hi.xy, 0.05));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.0375, 0.001, 0.014));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 3.0));
        Aabb b6 = b5.moved(float3(0.0, 0.0205, -0.056));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.0175, 0.001, 0.004));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 3.0));
        Aabb b9 = b8.moved(float3(0.02, 0.021, -0.074));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.0075, 0.002, 0.0065));
        Aabb b11 = b10.grown(float3(0.02, 0.0, 0.019) * (float3(4.0, 5.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 3.0));
        Aabb b13 = b12.moved(float3(0.0, 0.016, 0.015));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.0075, 0.0025, 0.0065));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), 3.0));
        Aabb b16 = b15.moved(float3(0.03, 0.015, 0.053));
        Aabb b17 = b3.join(b6);
        Aabb b18 = b17.join(b9);
        Aabb b19 = b18.join(b13);
        Aabb b20 = b19.join(b16);
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), 90.0);
        Frame f1 = rotated(f0.p, float3(0.0, 0.0, 1.0), 0.0);
        Extrusion e2 = extruded(f1.p, 0.05);
        float2 corners3[4] = { float2(-0.08, 0.0), float2(0.08, 0.0), float2(0.08, 0.012), float2(-0.08, 0.02) };
        R v4 = sdfPolygon<R, 4>(e2.p, corners3, 1u);
        R v5 = e2.apply(v4);
        R v6 = f1.apply(v5);
        R v7 = f0.apply(v6);
        float3 p8 = p - float3(0.0, 0.0205, -0.056);
        Frame f9 = rotated(p8, float3(1.0, 0.0, 0.0), 3.0);
        R v10 = sdfBox<R>(f9.p, float3(0.0375, 0.001, 0.014), 0.0, 2u);
        R v11 = f9.apply(v10);
        float3 p12 = p - float3(0.02, 0.021, -0.074);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), 3.0);
        R v14 = sdfBox<R>(f13.p, float3(0.0175, 0.001, 0.004), 0.0, 3u);
        R v15 = f13.apply(v14);
        float3 p16 = p - float3(0.0, 0.016, 0.015);
        Frame f17 = rotated(p16, float3(1.0, 0.0, 0.0), 3.0);
        float3 p18 = repeatCentered(f17.p, float3(0.02, 0.0, 0.019), float3(4.0, 5.0, 1.0));
        R v19 = sdfBox<R>(p18, float3(0.0075, 0.002, 0.0065), 0.0015, 4u);
        R v20 = f17.apply(v19);
        float3 p21 = p - float3(0.03, 0.015, 0.053);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 3.0);
        R v23 = sdfBox<R>(f22.p, float3(0.0075, 0.0025, 0.0065), 0.0015, 5u);
        R v24 = f22.apply(v23);
        R v25 = R.opUnion(v7, v11);
        R v26 = R.opUnion(v25, v15);
        R v27 = R.opUnion(v26, v20);
        R v28 = R.opUnion(v27, v24);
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
