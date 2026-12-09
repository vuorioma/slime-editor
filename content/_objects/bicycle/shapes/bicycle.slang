// Generated from bicycle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "tire" 2 "steel" 3 "frame" 4 "black" (0 unused).
import sdf;

public struct SlimeBicycle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.33 + 0.02, 0.02, 0.33 + 0.02));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.31 + 0.006, 0.006, 0.31 + 0.006));
        Aabb b2 = Aabb.around(float3(0.02, 0.0, 0.0), float3(0.305, 0.0, 0.0), 0.0015);
        Aabb b3 = b2.aroundY();
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.02, 0.035, 0.02));
        Aabb b5 = b1.join(b3);
        Aabb b6 = b5.join(b4);
        Aabb b7 = b0.join(b6);
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(-0.52, 0.35, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.33 + 0.02, 0.02, 0.33 + 0.02));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.31 + 0.006, 0.006, 0.31 + 0.006));
        Aabb b12 = Aabb.around(float3(0.02, 0.0, 0.0), float3(0.305, 0.0, 0.0), 0.0015);
        Aabb b13 = b12.aroundY();
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.02, 0.035, 0.02));
        Aabb b15 = b11.join(b13);
        Aabb b16 = b15.join(b14);
        Aabb b17 = b10.join(b16);
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b19 = b18.moved(float3(0.55, 0.35, 0.0));
        Aabb b20 = Aabb.around(float3(0.0, 0.3, 0.0), float3(-0.13, 0.82, 0.0), 0.017);
        Aabb b21 = Aabb.around(float3(0.0, 0.3, 0.0), float3(0.42, 0.68, 0.0), 0.02);
        Aabb b22 = Aabb.around(float3(-0.13, 0.82, 0.0), float3(0.38, 0.82, 0.0), 0.016);
        Aabb b23 = Aabb.around(float3(0.42, 0.68, 0.0), float3(0.38, 0.82, 0.0), 0.02);
        Aabb b24 = Aabb.around(float3(0.0, 0.3, 0.0), float3(-0.52, 0.35, 0.05), 0.01);
        Aabb b25 = Aabb.around(float3(-0.13, 0.82, 0.0), float3(-0.52, 0.35, 0.05), 0.009);
        Aabb b26 = Aabb.around(float3(0.42, 0.68, 0.0), float3(0.55, 0.35, 0.05), 0.011);
        Aabb b27 = b24.join(b25);
        Aabb b28 = b27.join(b26);
        Aabb b29 = b28.mirrored(false, false, true);
        Aabb b30 = b20.join(b21);
        Aabb b31 = b30.join(b22);
        Aabb b32 = b31.join(b23);
        Aabb b33 = b32.join(b29);
        Aabb b34 = Aabb.around(float3(0.38, 0.82, 0.0), float3(0.36, 0.93, 0.0), 0.012);
        Aabb b35 = Aabb.around(float3(0.36, 0.93, -0.25), float3(0.36, 0.93, 0.25), 0.011);
        Aabb b36 = Aabb.around(float3(-0.13, 0.82, 0.0), float3(-0.16, 0.92, 0.0), 0.01);
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.09 + 0.004, 0.004, 0.09 + 0.004));
        Aabb b38 = b37.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b39 = Aabb.around(float3(0.0, 0.0, -0.06), float3(0.0, 0.0, 0.06), 0.008);
        Aabb b40 = Aabb.around(float3(0.0, 0.0, 0.06), float3(0.05, -0.15, 0.07), 0.008);
        Aabb b41 = Aabb.around(float3(0.0, 0.0, -0.06), float3(-0.05, 0.15, -0.07), 0.008);
        Aabb b42 = b38.join(b39);
        Aabb b43 = b42.join(b40);
        Aabb b44 = b43.join(b41);
        Aabb b45 = b44.moved(float3(0.0, 0.3, 0.0));
        Aabb b46 = b34.join(b35);
        Aabb b47 = b46.join(b36);
        Aabb b48 = b47.join(b45);
        Aabb b49 = Aabb.around(float3(0.36, 0.93, 0.15), float3(0.36, 0.93, 0.26), 0.016);
        Aabb b50 = b49.mirrored(false, false, true);
        Aabb b51 = Aabb.centered(float3(0.0), float3(0.13));
        Aabb b52 = Aabb(min(b51.lo * float3(1.0, 0.35, 0.55), b51.hi * float3(1.0, 0.35, 0.55)), max(b51.lo * float3(1.0, 0.35, 0.55), b51.hi * float3(1.0, 0.35, 0.55)));
        Aabb b53 = b52.moved(float3(-0.17, 0.94, 0.0));
        Aabb b54 = Aabb.centered(float3(0.0), float3(0.05, 0.01, 0.035));
        Aabb b55 = b54.moved(float3(0.05, -0.15, 0.09));
        Aabb b56 = Aabb.centered(float3(0.0), float3(0.05, 0.01, 0.035));
        Aabb b57 = b56.moved(float3(-0.05, 0.15, -0.09));
        Aabb b58 = b55.join(b57);
        Aabb b59 = b58.moved(float3(0.0, 0.3, 0.0));
        Aabb b60 = b50.join(b53);
        Aabb b61 = b60.join(b59);
        Aabb b62 = b9.join(b19);
        Aabb b63 = b62.join(b33);
        Aabb b64 = b63.join(b48);
        Aabb b65 = b64.join(b61);
        return b65;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.52, 0.35, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        R v2 = sdfTorus<R>(f1.p, 0.33, 0.02, 1u);
        R v3 = sdfTorus<R>(f1.p, 0.31, 0.006, 2u);
        Frame f4 = repeatedPolar(f1.p, 18);
        R v5 = sdfCylinder<R>(f4.p, float3(0.02, 0.0, 0.0), float3(0.305, 0.0, 0.0), 0.0015, 0.0, 2u);
        R v6 = f4.apply(v5);
        R v7 = sdfCylinder<R>(f1.p, 0.02, 0.035, 0.0, 2u);
        R v8 = R.opUnion(v3, v6);
        R v9 = R.opUnion(v8, v7);
        R v10 = R.opUnion(v2, v9);
        R v11 = f1.apply(v10);
        float3 p12 = p - float3(0.55, 0.35, 0.0);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), 90.0);
        R v14 = sdfTorus<R>(f13.p, 0.33, 0.02, 1u);
        R v15 = sdfTorus<R>(f13.p, 0.31, 0.006, 2u);
        Frame f16 = repeatedPolar(f13.p, 18);
        R v17 = sdfCylinder<R>(f16.p, float3(0.02, 0.0, 0.0), float3(0.305, 0.0, 0.0), 0.0015, 0.0, 2u);
        R v18 = f16.apply(v17);
        R v19 = sdfCylinder<R>(f13.p, 0.02, 0.035, 0.0, 2u);
        R v20 = R.opUnion(v15, v18);
        R v21 = R.opUnion(v20, v19);
        R v22 = R.opUnion(v14, v21);
        R v23 = f13.apply(v22);
        R v24 = sdfCylinder<R>(p, float3(0.0, 0.3, 0.0), float3(-0.13, 0.82, 0.0), 0.017, 0.0, 3u);
        R v25 = sdfCylinder<R>(p, float3(0.0, 0.3, 0.0), float3(0.42, 0.68, 0.0), 0.02, 0.0, 3u);
        R v26 = sdfCylinder<R>(p, float3(-0.13, 0.82, 0.0), float3(0.38, 0.82, 0.0), 0.016, 0.0, 3u);
        R v27 = sdfCylinder<R>(p, float3(0.42, 0.68, 0.0), float3(0.38, 0.82, 0.0), 0.02, 0.0, 3u);
        Frame f28 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v29 = sdfCylinder<R>(f28.p, float3(0.0, 0.3, 0.0), float3(-0.52, 0.35, 0.05), 0.01, 0.0, 3u);
        R v30 = sdfCylinder<R>(f28.p, float3(-0.13, 0.82, 0.0), float3(-0.52, 0.35, 0.05), 0.009, 0.0, 3u);
        R v31 = sdfCylinder<R>(f28.p, float3(0.42, 0.68, 0.0), float3(0.55, 0.35, 0.05), 0.011, 0.0, 3u);
        R v32 = R.opUnion(v29, v30);
        R v33 = R.opUnion(v32, v31);
        R v34 = f28.apply(v33);
        R v35 = R.opUnion(v24, v25);
        R v36 = R.opUnion(v35, v26);
        R v37 = R.opUnion(v36, v27);
        R v38 = R.opUnion(v37, v34);
        R v39 = sdfCylinder<R>(p, float3(0.38, 0.82, 0.0), float3(0.36, 0.93, 0.0), 0.012, 0.0, 2u);
        R v40 = sdfCylinder<R>(p, float3(0.36, 0.93, -0.25), float3(0.36, 0.93, 0.25), 0.011, 0.0, 2u);
        R v41 = sdfCylinder<R>(p, float3(-0.13, 0.82, 0.0), float3(-0.16, 0.92, 0.0), 0.01, 0.0, 2u);
        float3 p42 = p - float3(0.0, 0.3, 0.0);
        Frame f43 = rotated(p42, float3(1.0, 0.0, 0.0), 90.0);
        R v44 = sdfTorus<R>(f43.p, 0.09, 0.004, 2u);
        R v45 = f43.apply(v44);
        R v46 = sdfCylinder<R>(p42, float3(0.0, 0.0, -0.06), float3(0.0, 0.0, 0.06), 0.008, 0.0, 2u);
        R v47 = sdfCylinder<R>(p42, float3(0.0, 0.0, 0.06), float3(0.05, -0.15, 0.07), 0.008, 0.0, 2u);
        R v48 = sdfCylinder<R>(p42, float3(0.0, 0.0, -0.06), float3(-0.05, 0.15, -0.07), 0.008, 0.0, 2u);
        R v49 = R.opUnion(v45, v46);
        R v50 = R.opUnion(v49, v47);
        R v51 = R.opUnion(v50, v48);
        R v52 = R.opUnion(v39, v40);
        R v53 = R.opUnion(v52, v41);
        R v54 = R.opUnion(v53, v51);
        Frame f55 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v56 = sdfCylinder<R>(f55.p, float3(0.36, 0.93, 0.15), float3(0.36, 0.93, 0.26), 0.016, 0.006, 4u);
        R v57 = f55.apply(v56);
        float3 p58 = p - float3(-0.17, 0.94, 0.0);
        Frame f59 = scaledUneven(p58, float3(1.0, 0.35, 0.55));
        R v60 = sdfSphere<R>(f59.p, 0.13, 4u);
        R v61 = f59.apply(v60);
        float3 p62 = p - float3(0.0, 0.3, 0.0);
        float3 p63 = p62 - float3(0.05, -0.15, 0.09);
        R v64 = sdfBox<R>(p63, float3(0.05, 0.01, 0.035), 0.004, 4u);
        float3 p65 = p62 - float3(-0.05, 0.15, -0.09);
        R v66 = sdfBox<R>(p65, float3(0.05, 0.01, 0.035), 0.004, 4u);
        R v67 = R.opUnion(v64, v66);
        R v68 = R.opUnion(v57, v61);
        R v69 = R.opUnion(v68, v67);
        R v70 = R.opUnion(v11, v23);
        R v71 = R.opUnion(v70, v38);
        R v72 = R.opUnion(v71, v54);
        R v73 = R.opUnion(v72, v69);
        return v73;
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
