// Generated from spice_rack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "glass" 3 "paprika" 4 "cap" 5 "turmeric" 6 "pepper" 7 "herbs" 8 "salt" (0 unused).
import sdf;

public struct SlimeSpiceRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.01, 0.17, 0.05));
        Aabb b1 = b0.moved(float3(0.2, 0.17, 0.0));
        Aabb b2 = b1.mirrored(true, false, false);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.19, 0.17, 0.005));
        Aabb b4 = b3.moved(float3(0.0, 0.17, -0.045));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.19, 0.01, 0.05));
        Aabb b6 = b5.moved(float3(0.0, 0.01, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.19, 0.01, 0.05));
        Aabb b8 = b7.moved(float3(0.0, 0.18, 0.0));
        Aabb b9 = Aabb.around(float3(-0.19, 0.0, 0.0), float3(0.19, 0.0, 0.0), 0.005);
        Aabb b10 = b9.moved(float3(0.0, 0.06, 0.045));
        Aabb b11 = Aabb.around(float3(-0.19, 0.0, 0.0), float3(0.19, 0.0, 0.0), 0.005);
        Aabb b12 = b11.moved(float3(0.0, 0.23, 0.045));
        Aabb b13 = b2.join(b4);
        Aabb b14 = b13.join(b6);
        Aabb b15 = b14.join(b8);
        Aabb b16 = b15.join(b10);
        Aabb b17 = b16.join(b12);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b19 = b18.moved(float3(0.0, 0.04, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b21 = b20.moved(float3(0.0, 0.035, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b23 = b22.moved(float3(0.0, 0.085, 0.0));
        Aabb b24 = b19.join(b21);
        Aabb b25 = b24.join(b23);
        Aabb b26 = b25.moved(float3(-0.14, 0.0, 0.0));
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b28 = b27.moved(float3(0.0, 0.04, 0.0));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b30 = b29.moved(float3(0.0, 0.035, 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b32 = b31.moved(float3(0.0, 0.085, 0.0));
        Aabb b33 = b28.join(b30);
        Aabb b34 = b33.join(b32);
        Aabb b35 = b34.moved(float3(-0.07, 0.0, 0.0));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b37 = b36.moved(float3(0.0, 0.04, 0.0));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b39 = b38.moved(float3(0.0, 0.035, 0.0));
        Aabb b40 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b41 = b40.moved(float3(0.0, 0.085, 0.0));
        Aabb b42 = b37.join(b39);
        Aabb b43 = b42.join(b41);
        Aabb b44 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b45 = b44.moved(float3(0.0, 0.04, 0.0));
        Aabb b46 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b47 = b46.moved(float3(0.0, 0.035, 0.0));
        Aabb b48 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b49 = b48.moved(float3(0.0, 0.085, 0.0));
        Aabb b50 = b45.join(b47);
        Aabb b51 = b50.join(b49);
        Aabb b52 = b51.moved(float3(0.07, 0.0, 0.0));
        Aabb b53 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b54 = b53.moved(float3(0.0, 0.04, 0.0));
        Aabb b55 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b56 = b55.moved(float3(0.0, 0.035, 0.0));
        Aabb b57 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b58 = b57.moved(float3(0.0, 0.085, 0.0));
        Aabb b59 = b54.join(b56);
        Aabb b60 = b59.join(b58);
        Aabb b61 = b60.moved(float3(0.14, 0.0, 0.0));
        Aabb b62 = b26.join(b35);
        Aabb b63 = b62.join(b43);
        Aabb b64 = b63.join(b52);
        Aabb b65 = b64.join(b61);
        Aabb b66 = b65.moved(float3(0.0, 0.02, 0.0));
        Aabb b67 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b68 = b67.moved(float3(0.0, 0.04, 0.0));
        Aabb b69 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b70 = b69.moved(float3(0.0, 0.035, 0.0));
        Aabb b71 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b72 = b71.moved(float3(0.0, 0.085, 0.0));
        Aabb b73 = b68.join(b70);
        Aabb b74 = b73.join(b72);
        Aabb b75 = b74.moved(float3(-0.14, 0.0, 0.0));
        Aabb b76 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b77 = b76.moved(float3(0.0, 0.04, 0.0));
        Aabb b78 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b79 = b78.moved(float3(0.0, 0.035, 0.0));
        Aabb b80 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b81 = b80.moved(float3(0.0, 0.085, 0.0));
        Aabb b82 = b77.join(b79);
        Aabb b83 = b82.join(b81);
        Aabb b84 = b83.moved(float3(-0.07, 0.0, 0.0));
        Aabb b85 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b86 = b85.moved(float3(0.0, 0.04, 0.0));
        Aabb b87 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b88 = b87.moved(float3(0.0, 0.035, 0.0));
        Aabb b89 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b90 = b89.moved(float3(0.0, 0.085, 0.0));
        Aabb b91 = b86.join(b88);
        Aabb b92 = b91.join(b90);
        Aabb b93 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b94 = b93.moved(float3(0.0, 0.04, 0.0));
        Aabb b95 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b96 = b95.moved(float3(0.0, 0.035, 0.0));
        Aabb b97 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b98 = b97.moved(float3(0.0, 0.085, 0.0));
        Aabb b99 = b94.join(b96);
        Aabb b100 = b99.join(b98);
        Aabb b101 = b100.moved(float3(0.07, 0.0, 0.0));
        Aabb b102 = Aabb.centered(float3(0.0), float3(0.023, 0.04, 0.023));
        Aabb b103 = b102.moved(float3(0.0, 0.04, 0.0));
        Aabb b104 = Aabb.centered(float3(0.0), float3(0.0205, 0.03, 0.0205));
        Aabb b105 = b104.moved(float3(0.0, 0.035, 0.0));
        Aabb b106 = Aabb.centered(float3(0.0), float3(0.024, 0.007, 0.024));
        Aabb b107 = b106.moved(float3(0.0, 0.085, 0.0));
        Aabb b108 = b103.join(b105);
        Aabb b109 = b108.join(b107);
        Aabb b110 = b109.moved(float3(0.14, 0.0, 0.0));
        Aabb b111 = b75.join(b84);
        Aabb b112 = b111.join(b92);
        Aabb b113 = b112.join(b101);
        Aabb b114 = b113.join(b110);
        Aabb b115 = b114.moved(float3(0.0, 0.19, 0.0));
        Aabb b116 = b17.join(b66);
        Aabb b117 = b116.join(b115);
        return b117;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.2, 0.17, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.01, 0.17, 0.05), 0.003, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.17, -0.045);
        R v5 = sdfBox<R>(p4, float3(0.19, 0.17, 0.005), 0.0, 1u);
        float3 p6 = p - float3(0.0, 0.01, 0.0);
        R v7 = sdfBox<R>(p6, float3(0.19, 0.01, 0.05), 0.0, 1u);
        float3 p8 = p - float3(0.0, 0.18, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.19, 0.01, 0.05), 0.0, 1u);
        float3 p10 = p - float3(0.0, 0.06, 0.045);
        R v11 = sdfCylinder<R>(p10, float3(-0.19, 0.0, 0.0), float3(0.19, 0.0, 0.0), 0.005, 0.0, 1u);
        float3 p12 = p - float3(0.0, 0.23, 0.045);
        R v13 = sdfCylinder<R>(p12, float3(-0.19, 0.0, 0.0), float3(0.19, 0.0, 0.0), 0.005, 0.0, 1u);
        R v14 = R.opUnion(v3, v5);
        R v15 = R.opUnion(v14, v7);
        R v16 = R.opUnion(v15, v9);
        R v17 = R.opUnion(v16, v11);
        R v18 = R.opUnion(v17, v13);
        float3 p19 = p - float3(0.0, 0.02, 0.0);
        float3 p20 = p19 - float3(-0.14, 0.0, 0.0);
        float3 p21 = p20 - float3(0.0, 0.04, 0.0);
        R v22 = sdfCylinder<R>(p21, 0.023, 0.04, 0.004, 2u);
        float3 p23 = p20 - float3(0.0, 0.045, 0.0);
        R v24 = sdfCylinder<R>(p23, 0.02, 0.04, 0.0, 2u);
        R v25 = R.opSubtract(v22, v24);
        float3 p26 = p20 - float3(0.0, 0.035, 0.0);
        R v27 = sdfCylinder<R>(p26, 0.0205, 0.03, 0.003, 3u);
        float3 p28 = p20 - float3(0.0, 0.085, 0.0);
        R v29 = sdfCylinder<R>(p28, 0.024, 0.007, 0.003, 4u);
        R v30 = R.opUnion(v25, v27);
        R v31 = R.opUnion(v30, v29);
        float3 p32 = p19 - float3(-0.07, 0.0, 0.0);
        float3 p33 = p32 - float3(0.0, 0.04, 0.0);
        R v34 = sdfCylinder<R>(p33, 0.023, 0.04, 0.004, 2u);
        float3 p35 = p32 - float3(0.0, 0.045, 0.0);
        R v36 = sdfCylinder<R>(p35, 0.02, 0.04, 0.0, 2u);
        R v37 = R.opSubtract(v34, v36);
        float3 p38 = p32 - float3(0.0, 0.035, 0.0);
        R v39 = sdfCylinder<R>(p38, 0.0205, 0.03, 0.003, 5u);
        float3 p40 = p32 - float3(0.0, 0.085, 0.0);
        R v41 = sdfCylinder<R>(p40, 0.024, 0.007, 0.003, 4u);
        R v42 = R.opUnion(v37, v39);
        R v43 = R.opUnion(v42, v41);
        float3 p44 = p19 - float3(0.0, 0.04, 0.0);
        R v45 = sdfCylinder<R>(p44, 0.023, 0.04, 0.004, 2u);
        float3 p46 = p19 - float3(0.0, 0.045, 0.0);
        R v47 = sdfCylinder<R>(p46, 0.02, 0.04, 0.0, 2u);
        R v48 = R.opSubtract(v45, v47);
        float3 p49 = p19 - float3(0.0, 0.035, 0.0);
        R v50 = sdfCylinder<R>(p49, 0.0205, 0.03, 0.003, 6u);
        float3 p51 = p19 - float3(0.0, 0.085, 0.0);
        R v52 = sdfCylinder<R>(p51, 0.024, 0.007, 0.003, 4u);
        R v53 = R.opUnion(v48, v50);
        R v54 = R.opUnion(v53, v52);
        float3 p55 = p19 - float3(0.07, 0.0, 0.0);
        float3 p56 = p55 - float3(0.0, 0.04, 0.0);
        R v57 = sdfCylinder<R>(p56, 0.023, 0.04, 0.004, 2u);
        float3 p58 = p55 - float3(0.0, 0.045, 0.0);
        R v59 = sdfCylinder<R>(p58, 0.02, 0.04, 0.0, 2u);
        R v60 = R.opSubtract(v57, v59);
        float3 p61 = p55 - float3(0.0, 0.035, 0.0);
        R v62 = sdfCylinder<R>(p61, 0.0205, 0.03, 0.003, 7u);
        float3 p63 = p55 - float3(0.0, 0.085, 0.0);
        R v64 = sdfCylinder<R>(p63, 0.024, 0.007, 0.003, 4u);
        R v65 = R.opUnion(v60, v62);
        R v66 = R.opUnion(v65, v64);
        float3 p67 = p19 - float3(0.14, 0.0, 0.0);
        float3 p68 = p67 - float3(0.0, 0.04, 0.0);
        R v69 = sdfCylinder<R>(p68, 0.023, 0.04, 0.004, 2u);
        float3 p70 = p67 - float3(0.0, 0.045, 0.0);
        R v71 = sdfCylinder<R>(p70, 0.02, 0.04, 0.0, 2u);
        R v72 = R.opSubtract(v69, v71);
        float3 p73 = p67 - float3(0.0, 0.035, 0.0);
        R v74 = sdfCylinder<R>(p73, 0.0205, 0.03, 0.003, 8u);
        float3 p75 = p67 - float3(0.0, 0.085, 0.0);
        R v76 = sdfCylinder<R>(p75, 0.024, 0.007, 0.003, 4u);
        R v77 = R.opUnion(v72, v74);
        R v78 = R.opUnion(v77, v76);
        R v79 = R.opUnion(v31, v43);
        R v80 = R.opUnion(v79, v54);
        R v81 = R.opUnion(v80, v66);
        R v82 = R.opUnion(v81, v78);
        float3 p83 = p - float3(0.0, 0.19, 0.0);
        float3 p84 = p83 - float3(-0.14, 0.0, 0.0);
        float3 p85 = p84 - float3(0.0, 0.04, 0.0);
        R v86 = sdfCylinder<R>(p85, 0.023, 0.04, 0.004, 2u);
        float3 p87 = p84 - float3(0.0, 0.045, 0.0);
        R v88 = sdfCylinder<R>(p87, 0.02, 0.04, 0.0, 2u);
        R v89 = R.opSubtract(v86, v88);
        float3 p90 = p84 - float3(0.0, 0.035, 0.0);
        R v91 = sdfCylinder<R>(p90, 0.0205, 0.03, 0.003, 7u);
        float3 p92 = p84 - float3(0.0, 0.085, 0.0);
        R v93 = sdfCylinder<R>(p92, 0.024, 0.007, 0.003, 4u);
        R v94 = R.opUnion(v89, v91);
        R v95 = R.opUnion(v94, v93);
        float3 p96 = p83 - float3(-0.07, 0.0, 0.0);
        float3 p97 = p96 - float3(0.0, 0.04, 0.0);
        R v98 = sdfCylinder<R>(p97, 0.023, 0.04, 0.004, 2u);
        float3 p99 = p96 - float3(0.0, 0.045, 0.0);
        R v100 = sdfCylinder<R>(p99, 0.02, 0.04, 0.0, 2u);
        R v101 = R.opSubtract(v98, v100);
        float3 p102 = p96 - float3(0.0, 0.035, 0.0);
        R v103 = sdfCylinder<R>(p102, 0.0205, 0.03, 0.003, 8u);
        float3 p104 = p96 - float3(0.0, 0.085, 0.0);
        R v105 = sdfCylinder<R>(p104, 0.024, 0.007, 0.003, 4u);
        R v106 = R.opUnion(v101, v103);
        R v107 = R.opUnion(v106, v105);
        float3 p108 = p83 - float3(0.0, 0.04, 0.0);
        R v109 = sdfCylinder<R>(p108, 0.023, 0.04, 0.004, 2u);
        float3 p110 = p83 - float3(0.0, 0.045, 0.0);
        R v111 = sdfCylinder<R>(p110, 0.02, 0.04, 0.0, 2u);
        R v112 = R.opSubtract(v109, v111);
        float3 p113 = p83 - float3(0.0, 0.035, 0.0);
        R v114 = sdfCylinder<R>(p113, 0.0205, 0.03, 0.003, 3u);
        float3 p115 = p83 - float3(0.0, 0.085, 0.0);
        R v116 = sdfCylinder<R>(p115, 0.024, 0.007, 0.003, 4u);
        R v117 = R.opUnion(v112, v114);
        R v118 = R.opUnion(v117, v116);
        float3 p119 = p83 - float3(0.07, 0.0, 0.0);
        float3 p120 = p119 - float3(0.0, 0.04, 0.0);
        R v121 = sdfCylinder<R>(p120, 0.023, 0.04, 0.004, 2u);
        float3 p122 = p119 - float3(0.0, 0.045, 0.0);
        R v123 = sdfCylinder<R>(p122, 0.02, 0.04, 0.0, 2u);
        R v124 = R.opSubtract(v121, v123);
        float3 p125 = p119 - float3(0.0, 0.035, 0.0);
        R v126 = sdfCylinder<R>(p125, 0.0205, 0.03, 0.003, 6u);
        float3 p127 = p119 - float3(0.0, 0.085, 0.0);
        R v128 = sdfCylinder<R>(p127, 0.024, 0.007, 0.003, 4u);
        R v129 = R.opUnion(v124, v126);
        R v130 = R.opUnion(v129, v128);
        float3 p131 = p83 - float3(0.14, 0.0, 0.0);
        float3 p132 = p131 - float3(0.0, 0.04, 0.0);
        R v133 = sdfCylinder<R>(p132, 0.023, 0.04, 0.004, 2u);
        float3 p134 = p131 - float3(0.0, 0.045, 0.0);
        R v135 = sdfCylinder<R>(p134, 0.02, 0.04, 0.0, 2u);
        R v136 = R.opSubtract(v133, v135);
        float3 p137 = p131 - float3(0.0, 0.035, 0.0);
        R v138 = sdfCylinder<R>(p137, 0.0205, 0.03, 0.003, 5u);
        float3 p139 = p131 - float3(0.0, 0.085, 0.0);
        R v140 = sdfCylinder<R>(p139, 0.024, 0.007, 0.003, 4u);
        R v141 = R.opUnion(v136, v138);
        R v142 = R.opUnion(v141, v140);
        R v143 = R.opUnion(v95, v107);
        R v144 = R.opUnion(v143, v118);
        R v145 = R.opUnion(v144, v130);
        R v146 = R.opUnion(v145, v142);
        R v147 = R.opUnion(v18, v82);
        R v148 = R.opUnion(v147, v146);
        return v148;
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
