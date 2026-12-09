// Generated from pencil_cup.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "cup" 2 "pencil" 3 "wood" 4 "lead" 5 "ferrule" 6 "eraser" (0 unused).
import sdf;

public struct SlimePencilCup : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.04, 0.003, 0.04));
        Aabb b1 = b0.moved(float3(0.0, 0.003, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.039 + 0.001, 0.05, 0.039 + 0.001));
        Aabb b3 = b2.moved(float3(0.0, 0.05, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.00375 * 1.15470054, 0.065, 0.00375));
        Aabb b6 = b5.moved(float3(0.0, 0.075, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(max(0.0075, 0.002), 0.01, max(0.0075, 0.002)));
        Aabb b8 = b7.moved(float3(0.0, 0.15, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(max(0.002, 0.0), 0.003, max(0.002, 0.0)));
        Aabb b10 = b9.moved(float3(0.0, 0.162, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.0078, 0.005, 0.0078));
        Aabb b12 = b11.moved(float3(0.0, 0.005, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.0072, 0.006, 0.0072));
        Aabb b14 = b13.moved(float3(0.0, -0.005, 0.0));
        Aabb b15 = b6.join(b8);
        Aabb b16 = b15.join(b10);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.join(b14);
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), -8.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.00375 * 1.15470054, 0.065, 0.00375));
        Aabb b22 = b21.moved(float3(0.0, 0.075, 0.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(max(0.0075, 0.002), 0.01, max(0.0075, 0.002)));
        Aabb b24 = b23.moved(float3(0.0, 0.15, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(max(0.002, 0.0), 0.003, max(0.002, 0.0)));
        Aabb b26 = b25.moved(float3(0.0, 0.162, 0.0));
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.0078, 0.005, 0.0078));
        Aabb b28 = b27.moved(float3(0.0, 0.005, 0.0));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.0072, 0.006, 0.0072));
        Aabb b30 = b29.moved(float3(0.0, -0.005, 0.0));
        Aabb b31 = b22.join(b24);
        Aabb b32 = b31.join(b26);
        Aabb b33 = b32.join(b28);
        Aabb b34 = b33.join(b30);
        Aabb b35 = b34.turned(rotationAbout(float3(0.0, 0.0, 1.0), -12.0));
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 1.0, 0.0), 100.0));
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.00375 * 1.15470054, 0.065, 0.00375));
        Aabb b38 = b37.moved(float3(0.0, 0.075, 0.0));
        Aabb b39 = Aabb.centered(float3(0.0), float3(max(0.0075, 0.002), 0.01, max(0.0075, 0.002)));
        Aabb b40 = b39.moved(float3(0.0, 0.15, 0.0));
        Aabb b41 = Aabb.centered(float3(0.0), float3(max(0.002, 0.0), 0.003, max(0.002, 0.0)));
        Aabb b42 = b41.moved(float3(0.0, 0.162, 0.0));
        Aabb b43 = Aabb.centered(float3(0.0), float3(0.0078, 0.005, 0.0078));
        Aabb b44 = b43.moved(float3(0.0, 0.005, 0.0));
        Aabb b45 = Aabb.centered(float3(0.0), float3(0.0072, 0.006, 0.0072));
        Aabb b46 = b45.moved(float3(0.0, -0.005, 0.0));
        Aabb b47 = b38.join(b40);
        Aabb b48 = b47.join(b42);
        Aabb b49 = b48.join(b44);
        Aabb b50 = b49.join(b46);
        Aabb b51 = b50.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b52 = b51.turned(rotationAbout(float3(0.0, 1.0, 0.0), 200.0));
        Aabb b53 = Aabb.centered(float3(0.0), float3(0.00375 * 1.15470054, 0.065, 0.00375));
        Aabb b54 = b53.moved(float3(0.0, 0.075, 0.0));
        Aabb b55 = Aabb.centered(float3(0.0), float3(max(0.0075, 0.002), 0.01, max(0.0075, 0.002)));
        Aabb b56 = b55.moved(float3(0.0, 0.15, 0.0));
        Aabb b57 = Aabb.centered(float3(0.0), float3(max(0.002, 0.0), 0.003, max(0.002, 0.0)));
        Aabb b58 = b57.moved(float3(0.0, 0.162, 0.0));
        Aabb b59 = Aabb.centered(float3(0.0), float3(0.0078, 0.005, 0.0078));
        Aabb b60 = b59.moved(float3(0.0, 0.005, 0.0));
        Aabb b61 = Aabb.centered(float3(0.0), float3(0.0072, 0.006, 0.0072));
        Aabb b62 = b61.moved(float3(0.0, -0.005, 0.0));
        Aabb b63 = b54.join(b56);
        Aabb b64 = b63.join(b58);
        Aabb b65 = b64.join(b60);
        Aabb b66 = b65.join(b62);
        Aabb b67 = b66.turned(rotationAbout(float3(0.0, 0.0, 1.0), -14.0));
        Aabb b68 = b67.turned(rotationAbout(float3(0.0, 1.0, 0.0), 290.0));
        Aabb b69 = b20.join(b36);
        Aabb b70 = b69.join(b52);
        Aabb b71 = b70.join(b68);
        Aabb b72 = b71.moved(float3(0.008, 0.02, 0.0));
        Aabb b73 = b4.join(b72);
        return b73;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.003, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.04, 0.003, 0.0, 1u);
        float3 p2 = p - float3(0.0, 0.05, 0.0);
        R v3 = sdfTube<R>(p2, 0.039, 0.001, 0.05, 1u);
        Frame f4 = repeatedPolar(p, 24);
        float3 p5 = f4.p - float3(0.04, 0.05, 0.0);
        float3 p6 = repeatCentered(p5, float3(0.0, 0.012, 0.0), float3(1.0, 6.0, 1.0));
        R v7 = sdfSphere<R>(p6, 0.0035, 1u);
        R v8 = f4.apply(v7);
        R v9 = R.opSubtract(v3, v8);
        R v10 = R.opUnion(v1, v9);
        float3 p11 = p - float3(0.008, 0.02, 0.0);
        Frame f12 = rotated(p11, float3(0.0, 1.0, 0.0), 0.0);
        Frame f13 = rotated(f12.p, float3(0.0, 0.0, 1.0), -8.0);
        float3 p14 = f13.p - float3(0.0, 0.075, 0.0);
        R v15 = sdfHexPrism<R>(p14, 0.00375, 0.065, 2u);
        float3 p16 = f13.p - float3(0.0, 0.15, 0.0);
        R v17 = sdfCone<R>(p16, 0.01, 0.0075, 0.002, 3u);
        float3 p18 = f13.p - float3(0.0, 0.162, 0.0);
        R v19 = sdfCone<R>(p18, 0.003, 0.002, 0.0, 4u);
        float3 p20 = f13.p - float3(0.0, 0.005, 0.0);
        R v21 = sdfCylinder<R>(p20, 0.0078, 0.005, 0.0, 5u);
        float3 p22 = f13.p - float3(0.0, -0.005, 0.0);
        R v23 = sdfCylinder<R>(p22, 0.0072, 0.006, 0.002, 6u);
        R v24 = R.opUnion(v15, v17);
        R v25 = R.opUnion(v24, v19);
        R v26 = R.opUnion(v25, v21);
        R v27 = R.opUnion(v26, v23);
        R v28 = f13.apply(v27);
        R v29 = f12.apply(v28);
        Frame f30 = rotated(p11, float3(0.0, 1.0, 0.0), 100.0);
        Frame f31 = rotated(f30.p, float3(0.0, 0.0, 1.0), -12.0);
        float3 p32 = f31.p - float3(0.0, 0.075, 0.0);
        R v33 = sdfHexPrism<R>(p32, 0.00375, 0.065, 2u);
        float3 p34 = f31.p - float3(0.0, 0.15, 0.0);
        R v35 = sdfCone<R>(p34, 0.01, 0.0075, 0.002, 3u);
        float3 p36 = f31.p - float3(0.0, 0.162, 0.0);
        R v37 = sdfCone<R>(p36, 0.003, 0.002, 0.0, 4u);
        float3 p38 = f31.p - float3(0.0, 0.005, 0.0);
        R v39 = sdfCylinder<R>(p38, 0.0078, 0.005, 0.0, 5u);
        float3 p40 = f31.p - float3(0.0, -0.005, 0.0);
        R v41 = sdfCylinder<R>(p40, 0.0072, 0.006, 0.002, 6u);
        R v42 = R.opUnion(v33, v35);
        R v43 = R.opUnion(v42, v37);
        R v44 = R.opUnion(v43, v39);
        R v45 = R.opUnion(v44, v41);
        R v46 = f31.apply(v45);
        R v47 = f30.apply(v46);
        Frame f48 = rotated(p11, float3(0.0, 1.0, 0.0), 200.0);
        Frame f49 = rotated(f48.p, float3(0.0, 0.0, 1.0), -6.0);
        float3 p50 = f49.p - float3(0.0, 0.075, 0.0);
        R v51 = sdfHexPrism<R>(p50, 0.00375, 0.065, 2u);
        float3 p52 = f49.p - float3(0.0, 0.15, 0.0);
        R v53 = sdfCone<R>(p52, 0.01, 0.0075, 0.002, 3u);
        float3 p54 = f49.p - float3(0.0, 0.162, 0.0);
        R v55 = sdfCone<R>(p54, 0.003, 0.002, 0.0, 4u);
        float3 p56 = f49.p - float3(0.0, 0.005, 0.0);
        R v57 = sdfCylinder<R>(p56, 0.0078, 0.005, 0.0, 5u);
        float3 p58 = f49.p - float3(0.0, -0.005, 0.0);
        R v59 = sdfCylinder<R>(p58, 0.0072, 0.006, 0.002, 6u);
        R v60 = R.opUnion(v51, v53);
        R v61 = R.opUnion(v60, v55);
        R v62 = R.opUnion(v61, v57);
        R v63 = R.opUnion(v62, v59);
        R v64 = f49.apply(v63);
        R v65 = f48.apply(v64);
        Frame f66 = rotated(p11, float3(0.0, 1.0, 0.0), 290.0);
        Frame f67 = rotated(f66.p, float3(0.0, 0.0, 1.0), -14.0);
        float3 p68 = f67.p - float3(0.0, 0.075, 0.0);
        R v69 = sdfHexPrism<R>(p68, 0.00375, 0.065, 2u);
        float3 p70 = f67.p - float3(0.0, 0.15, 0.0);
        R v71 = sdfCone<R>(p70, 0.01, 0.0075, 0.002, 3u);
        float3 p72 = f67.p - float3(0.0, 0.162, 0.0);
        R v73 = sdfCone<R>(p72, 0.003, 0.002, 0.0, 4u);
        float3 p74 = f67.p - float3(0.0, 0.005, 0.0);
        R v75 = sdfCylinder<R>(p74, 0.0078, 0.005, 0.0, 5u);
        float3 p76 = f67.p - float3(0.0, -0.005, 0.0);
        R v77 = sdfCylinder<R>(p76, 0.0072, 0.006, 0.002, 6u);
        R v78 = R.opUnion(v69, v71);
        R v79 = R.opUnion(v78, v73);
        R v80 = R.opUnion(v79, v75);
        R v81 = R.opUnion(v80, v77);
        R v82 = f67.apply(v81);
        R v83 = f66.apply(v82);
        R v84 = R.opUnion(v29, v47);
        R v85 = R.opUnion(v84, v65);
        R v86 = R.opUnion(v85, v83);
        R v87 = R.opUnion(v10, v86);
        return v87;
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
