// Generated from clothes_rack.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "chrome" 2 "rubber" 3 "white" 4 "wire" 5 "blue" 6 "red" 7 "green" 8 "yellow" (0 unused).
import sdf;

public struct SealClothesRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.6, 0.08, 0.0), float3(0.6, 1.6, 0.0), 0.014);
        Aabb b1 = Aabb.around(float3(0.6, 0.08, -0.25), float3(0.6, 0.08, 0.25), 0.014);
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.around(float3(-0.62, 1.6, 0.0), float3(0.62, 1.6, 0.0), 0.014);
        Aabb b5 = b3.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.035, 0.0125, 0.035));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.moved(float3(0.6, 0.035, 0.24));
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = b9.mirrored(false, false, true);
        Aabb b11 = Aabb.around(float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002);
        Aabb b12 = b11.join(Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002));
        Aabb b13 = b12.join(Aabb.around(float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b14 = b13.join(Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002));
        Aabb b15 = b14.join(Aabb.around(float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002));
        Aabb b16 = b15.join(Aabb.around(float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b18 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = b17.join(b19);
        Aabb b21 = b20.moved(float3(0.0, -0.36, 0.0));
        Aabb b22 = b16.join(b21);
        Aabb b23 = b22.moved(float3(-0.4, 0.0, 0.0));
        Aabb b24 = Aabb.around(float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002);
        Aabb b25 = b24.join(Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002));
        Aabb b26 = b25.join(Aabb.around(float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b27 = b26.join(Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002));
        Aabb b28 = b27.join(Aabb.around(float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002));
        Aabb b29 = b28.join(Aabb.around(float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b31 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b32 = b31.mirrored(false, false, true);
        Aabb b33 = b30.join(b32);
        Aabb b34 = b33.moved(float3(0.0, -0.36, 0.0));
        Aabb b35 = b29.join(b34);
        Aabb b36 = b35.moved(float3(-0.2, 0.0, 0.0));
        Aabb b37 = Aabb.around(float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002);
        Aabb b38 = b37.join(Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002));
        Aabb b39 = b38.join(Aabb.around(float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b40 = b39.join(Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002));
        Aabb b41 = b40.join(Aabb.around(float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002));
        Aabb b42 = b41.join(Aabb.around(float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b43 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b44 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b45 = b44.mirrored(false, false, true);
        Aabb b46 = b43.join(b45);
        Aabb b47 = b46.moved(float3(0.0, -0.36, 0.0));
        Aabb b48 = b42.join(b47);
        Aabb b49 = Aabb.around(float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002);
        Aabb b50 = b49.join(Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002));
        Aabb b51 = b50.join(Aabb.around(float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b52 = b51.join(Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002));
        Aabb b53 = b52.join(Aabb.around(float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002));
        Aabb b54 = b53.join(Aabb.around(float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b55 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b56 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b57 = b56.mirrored(false, false, true);
        Aabb b58 = b55.join(b57);
        Aabb b59 = b58.moved(float3(0.0, -0.36, 0.0));
        Aabb b60 = b54.join(b59);
        Aabb b61 = b60.moved(float3(0.2, 0.0, 0.0));
        Aabb b62 = Aabb.around(float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002);
        Aabb b63 = b62.join(Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002));
        Aabb b64 = b63.join(Aabb.around(float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b65 = b64.join(Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002));
        Aabb b66 = b65.join(Aabb.around(float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002));
        Aabb b67 = b66.join(Aabb.around(float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002));
        Aabb b68 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b69 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b70 = b69.mirrored(false, false, true);
        Aabb b71 = b68.join(b70);
        Aabb b72 = b71.moved(float3(0.0, -0.36, 0.0));
        Aabb b73 = b67.join(b72);
        Aabb b74 = b73.moved(float3(0.4, 0.0, 0.0));
        Aabb b75 = b23.join(b36);
        Aabb b76 = b75.join(b48);
        Aabb b77 = b76.join(b61);
        Aabb b78 = b77.join(b74);
        Aabb b79 = b78.moved(float3(0.0, 1.5, 0.0));
        Aabb b80 = b5.join(b10);
        Aabb b81 = b80.join(b79);
        return b81;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfCylinder<R>(f0.p, float3(0.6, 0.08, 0.0), float3(0.6, 1.6, 0.0), 0.014, 0.0, 1u);
        R v2 = sdfCylinder<R>(f0.p, float3(0.6, 0.08, -0.25), float3(0.6, 0.08, 0.25), 0.014, 0.0, 1u);
        R v3 = R.opUnion(v1, v2);
        R v4 = f0.apply(v3);
        R v5 = sdfCylinder<R>(p, float3(-0.62, 1.6, 0.0), float3(0.62, 1.6, 0.0), 0.014, 0.007, 1u);
        R v6 = R.opUnion(v4, v5);
        Frame f7 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f8 = mirrorAcross(f7.p, float3(0.0, 0.0, 1.0));
        float3 p9 = f8.p - float3(0.6, 0.035, 0.24);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v11 = sdfCylinder<R>(f10.p, 0.035, 0.0125, 0.008, 2u);
        R v12 = f10.apply(v11);
        R v13 = f8.apply(v12);
        R v14 = f7.apply(v13);
        float3 p15 = p - float3(0.0, 1.5, 0.0);
        float3 p16 = p15 - float3(-0.4, 0.0, 0.0);
        R v17 = sdfCapsule<R>(p16, float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002, 4u);
        R v18 = sdfCapsule<R>(p16, float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002, 4u);
        R v19 = sdfCapsule<R>(p16, float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v20 = sdfCapsule<R>(p16, float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002, 4u);
        R v21 = sdfCapsule<R>(p16, float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002, 4u);
        R v22 = sdfCapsule<R>(p16, float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v23 = R.opUnion(v17, v18);
        R v24 = R.opUnion(v23, v19);
        R v25 = R.opUnion(v24, v20);
        R v26 = R.opUnion(v25, v21);
        R v27 = R.opUnion(v26, v22);
        float3 p28 = p16 - float3(0.0, -0.36, 0.0);
        R v29 = sdfBox<R>(p28, float3(0.02, 0.33, 0.21), 0.018, 3u);
        Frame f30 = mirrorAcross(p28, float3(0.0, 0.0, 1.0));
        R v31 = sdfBeam<R>(f30.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 3u);
        R v32 = f30.apply(v31);
        R v33 = R.opUnion(v29, v32);
        R v34 = R.opUnion(v27, v33);
        float3 p35 = p15 - float3(-0.2, 0.0, 0.0);
        R v36 = sdfCapsule<R>(p35, float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002, 4u);
        R v37 = sdfCapsule<R>(p35, float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002, 4u);
        R v38 = sdfCapsule<R>(p35, float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v39 = sdfCapsule<R>(p35, float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002, 4u);
        R v40 = sdfCapsule<R>(p35, float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002, 4u);
        R v41 = sdfCapsule<R>(p35, float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v42 = R.opUnion(v36, v37);
        R v43 = R.opUnion(v42, v38);
        R v44 = R.opUnion(v43, v39);
        R v45 = R.opUnion(v44, v40);
        R v46 = R.opUnion(v45, v41);
        float3 p47 = p35 - float3(0.0, -0.36, 0.0);
        R v48 = sdfBox<R>(p47, float3(0.02, 0.33, 0.21), 0.018, 5u);
        Frame f49 = mirrorAcross(p47, float3(0.0, 0.0, 1.0));
        R v50 = sdfBeam<R>(f49.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 5u);
        R v51 = f49.apply(v50);
        R v52 = R.opUnion(v48, v51);
        R v53 = R.opUnion(v46, v52);
        R v54 = sdfCapsule<R>(p15, float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002, 4u);
        R v55 = sdfCapsule<R>(p15, float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002, 4u);
        R v56 = sdfCapsule<R>(p15, float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v57 = sdfCapsule<R>(p15, float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002, 4u);
        R v58 = sdfCapsule<R>(p15, float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002, 4u);
        R v59 = sdfCapsule<R>(p15, float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v60 = R.opUnion(v54, v55);
        R v61 = R.opUnion(v60, v56);
        R v62 = R.opUnion(v61, v57);
        R v63 = R.opUnion(v62, v58);
        R v64 = R.opUnion(v63, v59);
        float3 p65 = p15 - float3(0.0, -0.36, 0.0);
        R v66 = sdfBox<R>(p65, float3(0.02, 0.33, 0.21), 0.018, 6u);
        Frame f67 = mirrorAcross(p65, float3(0.0, 0.0, 1.0));
        R v68 = sdfBeam<R>(f67.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 6u);
        R v69 = f67.apply(v68);
        R v70 = R.opUnion(v66, v69);
        R v71 = R.opUnion(v64, v70);
        float3 p72 = p15 - float3(0.2, 0.0, 0.0);
        R v73 = sdfCapsule<R>(p72, float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002, 4u);
        R v74 = sdfCapsule<R>(p72, float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002, 4u);
        R v75 = sdfCapsule<R>(p72, float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v76 = sdfCapsule<R>(p72, float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002, 4u);
        R v77 = sdfCapsule<R>(p72, float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002, 4u);
        R v78 = sdfCapsule<R>(p72, float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v79 = R.opUnion(v73, v74);
        R v80 = R.opUnion(v79, v75);
        R v81 = R.opUnion(v80, v76);
        R v82 = R.opUnion(v81, v77);
        R v83 = R.opUnion(v82, v78);
        float3 p84 = p72 - float3(0.0, -0.36, 0.0);
        R v85 = sdfBox<R>(p84, float3(0.02, 0.33, 0.21), 0.018, 7u);
        Frame f86 = mirrorAcross(p84, float3(0.0, 0.0, 1.0));
        R v87 = sdfBeam<R>(f86.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 7u);
        R v88 = f86.apply(v87);
        R v89 = R.opUnion(v85, v88);
        R v90 = R.opUnion(v83, v89);
        float3 p91 = p15 - float3(0.4, 0.0, 0.0);
        R v92 = sdfCapsule<R>(p91, float3(0.0, 0.07, 0.0), float3(0.0, 0.1, 0.0), 0.002, 4u);
        R v93 = sdfCapsule<R>(p91, float3(0.0, 0.1, 0.0), float3(0.0, 0.1, 0.03), 0.002, 4u);
        R v94 = sdfCapsule<R>(p91, float3(0.0, 0.1, 0.03), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v95 = sdfCapsule<R>(p91, float3(0.0, 0.02, 0.0), float3(0.0, -0.03, 0.2), 0.002, 4u);
        R v96 = sdfCapsule<R>(p91, float3(0.0, -0.03, 0.2), float3(0.0, -0.03, -0.2), 0.002, 4u);
        R v97 = sdfCapsule<R>(p91, float3(0.0, -0.03, -0.2), float3(0.0, 0.02, 0.0), 0.002, 4u);
        R v98 = R.opUnion(v92, v93);
        R v99 = R.opUnion(v98, v94);
        R v100 = R.opUnion(v99, v95);
        R v101 = R.opUnion(v100, v96);
        R v102 = R.opUnion(v101, v97);
        float3 p103 = p91 - float3(0.0, -0.36, 0.0);
        R v104 = sdfBox<R>(p103, float3(0.02, 0.33, 0.21), 0.018, 8u);
        Frame f105 = mirrorAcross(p103, float3(0.0, 0.0, 1.0));
        R v106 = sdfBeam<R>(f105.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 8u);
        R v107 = f105.apply(v106);
        R v108 = R.opUnion(v104, v107);
        R v109 = R.opUnion(v102, v108);
        R v110 = R.opUnion(v34, v53);
        R v111 = R.opUnion(v110, v71);
        R v112 = R.opUnion(v111, v90);
        R v113 = R.opUnion(v112, v109);
        R v114 = R.opUnion(v6, v14);
        R v115 = R.opUnion(v114, v113);
        return v115;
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
