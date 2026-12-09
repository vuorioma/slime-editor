// Generated from signpost.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "stone" (0 unused).
import sdf;

public struct SlimeSignpost : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.05, 1.1, 0.05));
        Aabb b1 = b0.moved(float3(0.0, 1.1, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.06, 0.04, 0.06));
        Aabb b3 = b2.moved(float3(0.0, 2.23, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(float2(0.26, 0.07), 0.0));
        Aabb b5 = Aabb(min(min(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)), max(max(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b7 = b6.moved(float3(float2(0.29, 0.0), 0.0));
        Aabb b8 = b4.join(b7);
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.015), float3(b8.hi.xy, 0.015));
        Aabb b10 = b9.moved(float3(0.33, 1.95, 0.0));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(float2(0.26, 0.07), 0.0));
        Aabb b13 = Aabb(min(min(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)), max(max(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b15 = b14.moved(float3(float2(0.29, 0.0), 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = Aabb(float3(b16.lo.xy, -0.015), float3(b16.hi.xy, 0.015));
        Aabb b18 = b17.moved(float3(0.33, 1.75, 0.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 130.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(float2(0.26, 0.07), 0.0));
        Aabb b21 = Aabb(min(min(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)), max(max(float3(float2(-0.09, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.0, 0.08), 0.0)));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b23 = b22.moved(float3(float2(0.29, 0.0), 0.0));
        Aabb b24 = b20.join(b23);
        Aabb b25 = Aabb(float3(b24.lo.xy, -0.015), float3(b24.hi.xy, 0.015));
        Aabb b26 = b25.moved(float3(0.33, 1.55, 0.0));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 1.0, 0.0), -60.0));
        Aabb b28 = b1.join(b3);
        Aabb b29 = b28.join(b11);
        Aabb b30 = b29.join(b19);
        Aabb b31 = b30.join(b27);
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.18, 0.1, 0.15));
        Aabb b33 = b32.grown(float3(abs(0.015)));
        Aabb b34 = b33.moved(float3(0.12, 0.08, 0.08));
        Aabb b35 = b31.join(b34);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.1, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.05, 1.1, 0.05), 0.01, 1u);
        float3 p2 = p - float3(0.0, 2.23, 0.0);
        R v3 = sdfPyramid<R>(p2, 0.06, 0.04, 1u);
        Frame f4 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        float3 p5 = f4.p - float3(0.33, 1.95, 0.0);
        Extrusion e6 = extruded(p5, 0.015);
        R v7 = sdfRectangle<R>(e6.p, float2(0.26, 0.07), 0.01, 1u);
        float3 p8 = e6.p - float3(float2(0.29, 0.0), 0.0);
        Frame f9 = rotatedZ(p8, -90.0);
        R v10 = sdfTriangle<R>(f9.p, float2(-0.09, 0.0), float2(0.09, 0.0), float2(0.0, 0.08), 1u);
        R v11 = f9.apply(v10);
        R v12 = R.opUnion(v7, v11);
        R v13 = e6.apply(v12);
        R v14 = f4.apply(v13);
        Frame f15 = rotated(p, float3(0.0, 1.0, 0.0), 130.0);
        float3 p16 = f15.p - float3(0.33, 1.75, 0.0);
        Extrusion e17 = extruded(p16, 0.015);
        R v18 = sdfRectangle<R>(e17.p, float2(0.26, 0.07), 0.01, 1u);
        float3 p19 = e17.p - float3(float2(0.29, 0.0), 0.0);
        Frame f20 = rotatedZ(p19, -90.0);
        R v21 = sdfTriangle<R>(f20.p, float2(-0.09, 0.0), float2(0.09, 0.0), float2(0.0, 0.08), 1u);
        R v22 = f20.apply(v21);
        R v23 = R.opUnion(v18, v22);
        R v24 = e17.apply(v23);
        R v25 = f15.apply(v24);
        Frame f26 = rotated(p, float3(0.0, 1.0, 0.0), -60.0);
        float3 p27 = f26.p - float3(0.33, 1.55, 0.0);
        Extrusion e28 = extruded(p27, 0.015);
        R v29 = sdfRectangle<R>(e28.p, float2(0.26, 0.07), 0.01, 1u);
        float3 p30 = e28.p - float3(float2(0.29, 0.0), 0.0);
        Frame f31 = rotatedZ(p30, -90.0);
        R v32 = sdfTriangle<R>(f31.p, float2(-0.09, 0.0), float2(0.09, 0.0), float2(0.0, 0.08), 1u);
        R v33 = f31.apply(v32);
        R v34 = R.opUnion(v29, v33);
        R v35 = e28.apply(v34);
        R v36 = f26.apply(v35);
        R v37 = R.opUnion(v1, v3);
        R v38 = R.opUnion(v37, v14);
        R v39 = R.opUnion(v38, v25);
        R v40 = R.opUnion(v39, v36);
        float3 p41 = p - float3(0.12, 0.08, 0.08);
        R v42 = sdfEllipsoid<R>(p41, float3(0.18, 0.1, 0.15), 2u);
        R v43 = withNoise3(v42, p41, 0.015, 8.0, 2, noise3Factor(0.015, 8.0, 2));
        R v44 = R.opUnion(v40, v43);
        return v44;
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
