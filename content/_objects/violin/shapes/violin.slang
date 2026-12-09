// Generated from violin.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "ebony" 3 "bridge" 4 "string" 5 "hair" (0 unused).
import sdf;

public struct SlimeViolin : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.1, 0.085), 0.0));
        Aabb b1 = b0.moved(float3(float2(0.0, -0.09), 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.083, 0.075), 0.0));
        Aabb b3 = b2.moved(float3(float2(0.0, 0.09), 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(float2(0.055, 0.05), 0.0));
        Aabb b5 = b1.join(b3);
        Aabb b6 = b5.join(b4);
        Aabb b7 = b6.grown(float3(0.02 * 0.25));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.0225), float3(b7.hi.xy, 0.0225));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.0225, 0.135, 0.006));
        Aabb b10 = b9.moved(float3(0.0, 0.21, 0.03));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.02, 0.05, 0.005));
        Aabb b12 = b11.moved(float3(0.0, -0.15, 0.028));
        Aabb b13 = Aabb.around(float3(0.0, 0.0, -0.02), float3(0.0, 0.0, 0.02), 0.006);
        Aabb b14 = b13.moved(float3(0.0, -0.2, 0.0));
        Aabb b15 = b10.join(b12);
        Aabb b16 = b15.join(b14);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.015, 0.04, 0.014));
        Aabb b18 = b17.moved(float3(0.0, 0.36, 0.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.016 + 0.008, 0.008, 0.016 + 0.008));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.41, 0.0));
        Aabb b22 = Aabb.around(float3(0.0, 0.345, 0.0), float3(0.035, 0.345, 0.0), 0.004);
        Aabb b23 = b22.grown(float3(0.0, 0.03, 0.0) * (float3(1.0, 2.0, 1.0) - 1.0) * 0.5);
        Aabb b24 = b23.mirrored(true, false, false);
        Aabb b25 = b18.join(b21);
        Aabb b26 = b25.join(b24);
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.0225, 0.002, 0.0125));
        Aabb b28 = b27.moved(float3(0.0, -0.04, 0.04));
        Aabb b29 = Aabb.centered(float3(0.0), float3(4e-04, 0.24, 4e-04));
        Aabb b30 = b29.grown(float3(0.008, 0.0, 0.0) * (float3(4.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b31 = b30.moved(float3(0.0, 0.07, 0.045));
        Aabb b32 = b8.join(b16);
        Aabb b33 = b32.join(b26);
        Aabb b34 = b33.join(b28);
        Aabb b35 = b34.join(b31);
        Aabb b36 = b35.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b37 = b36.moved(float3(0.0, 0.025, 0.1));
        Aabb b38 = Aabb.around(float3(0.15, 0.006, -0.38), float3(0.15, 0.006, 0.36), 0.004);
        Aabb b39 = Aabb.centered(float3(0.0), float3(0.007, 0.012, 0.02));
        Aabb b40 = b39.moved(float3(0.15, 0.012, 0.33));
        Aabb b41 = Aabb.around(float3(0.155, 0.004, -0.37), float3(0.155, 0.004, 0.33), 0.002);
        Aabb b42 = b37.join(b38);
        Aabb b43 = b42.join(b40);
        Aabb b44 = b43.join(b41);
        return b44;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.1);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e2 = extruded(f1.p, 0.0225);
        float3 p3 = e2.p - float3(float2(0.0, -0.09), 0.0);
        R v4 = sdfEllipse<R>(p3, float2(0.1, 0.085), 1u);
        float3 p5 = e2.p - float3(float2(0.0, 0.09), 0.0);
        R v6 = sdfEllipse<R>(p5, float2(0.083, 0.075), 1u);
        R v7 = sdfRectangle<R>(e2.p, float2(0.055, 0.05), 0.0, 1u);
        R v8 = R.opSmoothUnion(v4, v6, 0.02);
        R v9 = R.opSmoothUnion(v8, v7, 0.02);
        R v10 = e2.apply(v9);
        Frame f11 = mirrorAcross(f1.p, float3(1.0, 0.0, 0.0));
        float3 p12 = f11.p - float3(0.035, 0.0, 0.02);
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), 10.0);
        R v14 = sdfBox<R>(f13.p, float3(0.003, 0.03, 0.01), 0.0, 1u);
        R v15 = f13.apply(v14);
        R v16 = f11.apply(v15);
        Frame f17 = mirrorAcross(f1.p, float3(1.0, 0.0, 0.0));
        float3 p18 = f17.p - float3(0.115, 0.0, 0.0);
        R v19 = sdfCylinder<R>(p18, float3(0.0, 0.0, -0.1), float3(0.0, 0.0, 0.1), 0.04, 0.0, 1u);
        R v20 = f17.apply(v19);
        R v21 = R.opSubtract(v10, v16);
        R v22 = R.opSubtract(v21, v20);
        float3 p23 = f1.p - float3(0.0, 0.21, 0.03);
        R v24 = sdfBox<R>(p23, float3(0.0225, 0.135, 0.006), 0.004, 2u);
        float3 p25 = f1.p - float3(0.0, -0.15, 0.028);
        R v26 = sdfBox<R>(p25, float3(0.02, 0.05, 0.005), 0.005, 2u);
        float3 p27 = f1.p - float3(0.0, -0.2, 0.0);
        R v28 = sdfCylinder<R>(p27, float3(0.0, 0.0, -0.02), float3(0.0, 0.0, 0.02), 0.006, 0.0, 2u);
        R v29 = R.opUnion(v24, v26);
        R v30 = R.opUnion(v29, v28);
        float3 p31 = f1.p - float3(0.0, 0.36, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.015, 0.04, 0.014), 0.006, 1u);
        float3 p33 = f1.p - float3(0.0, 0.41, 0.0);
        Frame f34 = rotated(p33, float3(0.0, 1.0, 0.0), 90.0);
        R v35 = sdfTorus<R>(f34.p, 0.016, 0.008, 1u);
        R v36 = f34.apply(v35);
        Frame f37 = mirrorAcross(f1.p, float3(1.0, 0.0, 0.0));
        float3 p38 = repeatCentered(f37.p, float3(0.0, 0.03, 0.0), float3(1.0, 2.0, 1.0));
        R v39 = sdfCylinder<R>(p38, float3(0.0, 0.345, 0.0), float3(0.035, 0.345, 0.0), 0.004, 0.0, 1u);
        R v40 = f37.apply(v39);
        R v41 = R.opUnion(v32, v36);
        R v42 = R.opUnion(v41, v40);
        float3 p43 = f1.p - float3(0.0, -0.04, 0.04);
        R v44 = sdfBox<R>(p43, float3(0.0225, 0.002, 0.0125), 0.001, 3u);
        float3 p45 = f1.p - float3(0.0, 0.07, 0.045);
        float3 p46 = repeatCentered(p45, float3(0.008, 0.0, 0.0), float3(4.0, 1.0, 1.0));
        R v47 = sdfBox<R>(p46, float3(4e-04, 0.24, 4e-04), 0.0, 4u);
        R v48 = R.opUnion(v22, v30);
        R v49 = R.opUnion(v48, v42);
        R v50 = R.opUnion(v49, v44);
        R v51 = R.opUnion(v50, v47);
        R v52 = f1.apply(v51);
        R v53 = sdfCylinder<R>(p, float3(0.15, 0.006, -0.38), float3(0.15, 0.006, 0.36), 0.004, 0.0, 1u);
        float3 p54 = p - float3(0.15, 0.012, 0.33);
        R v55 = sdfBox<R>(p54, float3(0.007, 0.012, 0.02), 0.004, 2u);
        R v56 = sdfCylinder<R>(p, float3(0.155, 0.004, -0.37), float3(0.155, 0.004, 0.33), 0.002, 0.0, 5u);
        R v57 = R.opUnion(v52, v53);
        R v58 = R.opUnion(v57, v55);
        R v59 = R.opUnion(v58, v56);
        return v59;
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
