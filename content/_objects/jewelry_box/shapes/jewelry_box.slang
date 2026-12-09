// Generated from jewelry_box.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "velvet" 3 "mirror" 4 "brass" 5 "pearl" (0 unused).
import sdf;

public struct SlimeJewelryBox : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.04, 0.07));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.07, 0.008));
        Aabb b3 = b2.moved(float3(0.0, 0.15, -0.078));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.102, 0.03, 0.062));
        Aabb b6 = b5.moved(float3(0.0, 0.03, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.009, 0.03, 0.009));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b9 = b8.grown(float3(0.04, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b10 = b9.moved(float3(0.0, 0.062, 0.03));
        Aabb b11 = b6.join(b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.09, 0.05, 0.001));
        Aabb b13 = b12.moved(float3(0.0, 0.15, -0.073));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.01, 0.0075, 0.002));
        Aabb b15 = b14.moved(float3(0.0, 0.07, 0.071));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b17 = b16.moved(float3(-0.1, 0.086, 0.06));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b19 = b18.moved(float3(-0.08888889, 0.07037168, 0.07389184));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b21 = b20.moved(float3(-0.07777778, 0.055218212, 0.08736159));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b23 = b22.moved(float3(-0.06666667, 0.041000035, 0.09999997));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b25 = b24.moved(float3(-0.055555556, 0.028149156, 0.11142297));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b27 = b26.moved(float3(-0.044444446, 0.017056042, 0.12128352));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b29 = b28.moved(float3(-0.033333335, 0.008057754, 0.129282));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b31 = b30.moved(float3(-0.022222223, 0.006, 0.13517538));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b33 = b32.moved(float3(-0.011111111, 0.006, 0.1387846));
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b35 = b34.moved(float3(0.0, 0.006, 0.14));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b37 = b36.moved(float3(0.011111111, 0.006, 0.13878465));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b39 = b38.moved(float3(0.022222223, 0.006, 0.13517545));
        Aabb b40 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b41 = b40.moved(float3(0.033333335, 0.008057634, 0.1292821));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b43 = b42.moved(float3(0.044444446, 0.01705589, 0.12128365));
        Aabb b44 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b45 = b44.moved(float3(0.055555556, 0.028148973, 0.111423135));
        Aabb b46 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b47 = b46.moved(float3(0.06666667, 0.040999826, 0.10000015));
        Aabb b48 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b49 = b48.moved(float3(0.07777778, 0.05521799, 0.08736179));
        Aabb b50 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b51 = b50.moved(float3(0.08888889, 0.07037144, 0.07389205));
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b53 = b52.moved(float3(0.1, 0.085999765, 0.06000021));
        Aabb b54 = b17.join(b19);
        Aabb b55 = b54.join(b21);
        Aabb b56 = b55.join(b23);
        Aabb b57 = b56.join(b25);
        Aabb b58 = b57.join(b27);
        Aabb b59 = b58.join(b29);
        Aabb b60 = b59.join(b31);
        Aabb b61 = b60.join(b33);
        Aabb b62 = b61.join(b35);
        Aabb b63 = b62.join(b37);
        Aabb b64 = b63.join(b39);
        Aabb b65 = b64.join(b41);
        Aabb b66 = b65.join(b43);
        Aabb b67 = b66.join(b45);
        Aabb b68 = b67.join(b47);
        Aabb b69 = b68.join(b49);
        Aabb b70 = b69.join(b51);
        Aabb b71 = b70.join(b53);
        Aabb b72 = b4.join(b11);
        Aabb b73 = b72.join(b13);
        Aabb b74 = b73.join(b15);
        Aabb b75 = b74.join(b71);
        return b75;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.11, 0.04, 0.07), 0.004, 1u);
        float3 p2 = p - float3(0.0, 0.06, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.102, 0.04, 0.062), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(0.0, 0.15, -0.078);
        R v6 = sdfBox<R>(p5, float3(0.11, 0.07, 0.008), 0.004, 1u);
        float3 p7 = p5 - float3(0.0, 0.0, 0.01);
        R v8 = sdfBox<R>(p7, float3(0.09, 0.05, 0.005), 0.0, 1u);
        R v9 = R.opSubtract(v6, v8);
        R v10 = R.opUnion(v4, v9);
        float3 p11 = p - float3(0.0, 0.03, 0.0);
        R v12 = sdfBox<R>(p11, float3(0.102, 0.03, 0.062), 0.0, 2u);
        float3 p13 = p - float3(0.0, 0.062, 0.03);
        float3 p14 = repeatCentered(p13, float3(0.04, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        Frame f15 = rotated(p14, float3(0.0, 0.0, 1.0), 90.0);
        R v16 = sdfCylinder<R>(f15.p, 0.009, 0.03, 0.0, 2u);
        R v17 = f15.apply(v16);
        R v18 = R.opUnion(v12, v17);
        float3 p19 = p - float3(0.0, 0.15, -0.073);
        R v20 = sdfBox<R>(p19, float3(0.09, 0.05, 0.001), 0.0, 3u);
        float3 p21 = p - float3(0.0, 0.07, 0.071);
        R v22 = sdfBox<R>(p21, float3(0.01, 0.0075, 0.002), 0.001, 4u);
        float3 p23 = p - float3(-0.1, 0.086, 0.06);
        R v24 = sdfSphere<R>(p23, 0.006, 5u);
        float3 p25 = p - float3(-0.08888889, 0.07037168, 0.07389184);
        R v26 = sdfSphere<R>(p25, 0.006, 5u);
        float3 p27 = p - float3(-0.07777778, 0.055218212, 0.08736159);
        R v28 = sdfSphere<R>(p27, 0.006, 5u);
        float3 p29 = p - float3(-0.06666667, 0.041000035, 0.09999997);
        R v30 = sdfSphere<R>(p29, 0.006, 5u);
        float3 p31 = p - float3(-0.055555556, 0.028149156, 0.11142297);
        R v32 = sdfSphere<R>(p31, 0.006, 5u);
        float3 p33 = p - float3(-0.044444446, 0.017056042, 0.12128352);
        R v34 = sdfSphere<R>(p33, 0.006, 5u);
        float3 p35 = p - float3(-0.033333335, 0.008057754, 0.129282);
        R v36 = sdfSphere<R>(p35, 0.006, 5u);
        float3 p37 = p - float3(-0.022222223, 0.006, 0.13517538);
        R v38 = sdfSphere<R>(p37, 0.006, 5u);
        float3 p39 = p - float3(-0.011111111, 0.006, 0.1387846);
        R v40 = sdfSphere<R>(p39, 0.006, 5u);
        float3 p41 = p - float3(0.0, 0.006, 0.14);
        R v42 = sdfSphere<R>(p41, 0.006, 5u);
        float3 p43 = p - float3(0.011111111, 0.006, 0.13878465);
        R v44 = sdfSphere<R>(p43, 0.006, 5u);
        float3 p45 = p - float3(0.022222223, 0.006, 0.13517545);
        R v46 = sdfSphere<R>(p45, 0.006, 5u);
        float3 p47 = p - float3(0.033333335, 0.008057634, 0.1292821);
        R v48 = sdfSphere<R>(p47, 0.006, 5u);
        float3 p49 = p - float3(0.044444446, 0.01705589, 0.12128365);
        R v50 = sdfSphere<R>(p49, 0.006, 5u);
        float3 p51 = p - float3(0.055555556, 0.028148973, 0.111423135);
        R v52 = sdfSphere<R>(p51, 0.006, 5u);
        float3 p53 = p - float3(0.06666667, 0.040999826, 0.10000015);
        R v54 = sdfSphere<R>(p53, 0.006, 5u);
        float3 p55 = p - float3(0.07777778, 0.05521799, 0.08736179);
        R v56 = sdfSphere<R>(p55, 0.006, 5u);
        float3 p57 = p - float3(0.08888889, 0.07037144, 0.07389205);
        R v58 = sdfSphere<R>(p57, 0.006, 5u);
        float3 p59 = p - float3(0.1, 0.085999765, 0.06000021);
        R v60 = sdfSphere<R>(p59, 0.006, 5u);
        R v61 = R.opUnion(v24, v26);
        R v62 = R.opUnion(v61, v28);
        R v63 = R.opUnion(v62, v30);
        R v64 = R.opUnion(v63, v32);
        R v65 = R.opUnion(v64, v34);
        R v66 = R.opUnion(v65, v36);
        R v67 = R.opUnion(v66, v38);
        R v68 = R.opUnion(v67, v40);
        R v69 = R.opUnion(v68, v42);
        R v70 = R.opUnion(v69, v44);
        R v71 = R.opUnion(v70, v46);
        R v72 = R.opUnion(v71, v48);
        R v73 = R.opUnion(v72, v50);
        R v74 = R.opUnion(v73, v52);
        R v75 = R.opUnion(v74, v54);
        R v76 = R.opUnion(v75, v56);
        R v77 = R.opUnion(v76, v58);
        R v78 = R.opUnion(v77, v60);
        R v79 = R.opUnion(v10, v18);
        R v80 = R.opUnion(v79, v20);
        R v81 = R.opUnion(v80, v22);
        R v82 = R.opUnion(v81, v78);
        return v82;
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
