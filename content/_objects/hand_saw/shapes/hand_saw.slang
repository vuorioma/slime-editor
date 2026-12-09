// Generated from hand_saw.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "wood" 3 "brass" (0 unused).
import sdf;

public struct SlimeHandSaw : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(float3(float2(-0.17, -0.06), 0.0), float3(float2(0.22, -0.06), 0.0)), float3(float2(0.22, -0.03), 0.0)), float3(float2(-0.17, 0.06), 0.0)), max(max(max(float3(float2(-0.17, -0.06), 0.0), float3(float2(0.22, -0.06), 0.0)), float3(float2(0.22, -0.03), 0.0)), float3(float2(-0.17, 0.06), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -6e-04), float3(b0.hi.xy, 6e-04));
        Aabb b2 = Aabb(min(min(float3(float2(-0.003, 0.0), 0.0), float3(float2(0.003, 0.0), 0.0)), float3(float2(0.0, -0.005), 0.0)), max(max(float3(float2(-0.003, 0.0), 0.0), float3(float2(0.003, 0.0), 0.0)), float3(float2(0.0, -0.005), 0.0)));
        Aabb b3 = Aabb(float3(b2.lo.xy, -6e-04), float3(b2.hi.xy, 6e-04));
        Aabb b4 = b3.grown(float3(0.006, 0.0, 0.0) * (float3(64.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b5 = b4.moved(float3(0.025, -0.06, 0.0));
        Aabb b6 = b1.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(float2(0.05, 0.065), 0.0));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.0125), float3(b7.hi.xy, 0.0125));
        Aabb b9 = b8.moved(float3(-0.21, 0.0, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.005, 0.015, 0.005));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b12 = b11.moved(float3(-0.165, 0.035, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.005, 0.015, 0.005));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.moved(float3(-0.165, -0.035, 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = b6.join(b9);
        Aabb b18 = b17.join(b16);
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b20 = b19.moved(float3(0.0, 0.0125, 0.0));
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0125, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 6e-04);
        float2 corners3[4] = { float2(-0.17, -0.06), float2(0.22, -0.06), float2(0.22, -0.03), float2(-0.17, 0.06) };
        R v4 = sdfPolygon<R, 4>(e2.p, corners3, 1u);
        R v5 = e2.apply(v4);
        float3 p6 = f1.p - float3(0.025, -0.06, 0.0);
        float3 p7 = repeatCentered(p6, float3(0.006, 0.0, 0.0), float3(64.0, 1.0, 1.0));
        Extrusion e8 = extruded(p7, 6e-04);
        R v9 = sdfTriangle<R>(e8.p, float2(-0.003, 0.0), float2(0.003, 0.0), float2(0.0, -0.005), 1u);
        R v10 = e8.apply(v9);
        R v11 = R.opUnion(v5, v10);
        float3 p12 = f1.p - float3(-0.21, 0.0, 0.0);
        Extrusion e13 = extruded(p12, 0.0125);
        R v14 = sdfRectangle<R>(e13.p, float2(0.05, 0.065), 0.02, 2u);
        float3 p15 = e13.p - float3(float2(0.005, 0.0), 0.0);
        R v16 = sdfRectangle<R>(p15, float2(0.0275, 0.03), 0.015, 2u);
        R v17 = R.opSubtract(v14, v16);
        R v18 = e13.apply(v17);
        float3 p19 = f1.p - float3(-0.165, 0.035, 0.0);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 90.0);
        R v21 = sdfCylinder<R>(f20.p, 0.005, 0.015, 0.0, 3u);
        R v22 = f20.apply(v21);
        float3 p23 = f1.p - float3(-0.165, -0.035, 0.0);
        Frame f24 = rotated(p23, float3(1.0, 0.0, 0.0), 90.0);
        R v25 = sdfCylinder<R>(f24.p, 0.005, 0.015, 0.0, 3u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v22, v26);
        R v28 = R.opUnion(v11, v18);
        R v29 = R.opUnion(v28, v27);
        R v30 = f1.apply(v29);
        return v30;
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
