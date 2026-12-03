// Generated from gatehouse.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "glass" 3 "roof" 4 "urn-stone" 5 "bush" 6 "flowers" (0 unused).
import sdf;

public struct SealGatehouse : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(5.0, 8.5, 2.0));
        Aabb b1 = b0.moved(float3(0.0, 8.5, -6.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(5.0, 5.85, 2.0));
        Aabb b3 = b2.moved(float3(0.0, 11.15, -2.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(1.2, 1.6, 0.05));
        Aabb b6 = b5.moved(float3(0.0, 1.6, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(2.4, 0.05, 2.4));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(1.2, 3.2, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(2.4, 0.05, 2.4));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b12 = b11.moved(float3(-1.2, 3.2, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(1.2, 2.078461, 0.05));
        Aabb b14 = b13.moved(float3(0.0, 3.2, 0.0));
        Aabb b15 = overlap(b9, b12);
        Aabb b16 = overlap(b15, b14);
        Aabb b17 = b6.join(b16);
        Aabb b18 = b17.moved(float3(0.0, 8.0, -7.55));
        Aabb b19 = Aabb.centered(float3(0.0), float3(5.3, 2.5, 2.3));
        Aabb b20 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b21 = b20.mirrored(true, false, false);
        Aabb b22 = overlap(b19, b21);
        Aabb b23 = b22.moved(float3(0.0, 19.5, -6.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.45, 9.25, 0.45));
        Aabb b25 = b24.moved(float3(5.0, 9.25, -8.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(max(0.5, 0.0), 1.25, max(0.5, 0.0)));
        Aabb b27 = b26.moved(float3(5.0, 19.75, -8.0));
        Aabb b28 = b25.join(b27);
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.5, 0.3, 0.5));
        Aabb b30 = b29.moved(float3(0.0, 0.3, 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.22, 0.04, 0.22));
        Aabb b32 = b31.moved(float3(0.0, 0.04, 0.0));
        Aabb b33 = Aabb.centered(float3(0.0), float3(max(0.12, 0.07), 0.11, max(0.12, 0.07)));
        Aabb b34 = b33.moved(float3(0.0, 0.19, 0.0));
        Aabb b35 = Aabb.centered(float3(0.0), float3(0.38, 0.34, 0.38));
        Aabb b36 = b35.moved(float3(0.0, 0.55, 0.0));
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.3 + 0.045, 0.045, 0.3 + 0.045));
        Aabb b38 = b37.moved(float3(0.0, 0.7, 0.0));
        Aabb b39 = b32.join(b34);
        Aabb b40 = b39.join(b36);
        Aabb b41 = b40.join(b38);
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.32));
        Aabb b43 = b42.moved(float3(0.0, 0.85, 0.0));
        Aabb b44 = Aabb.centered(float3(0.0), float3(0.22));
        Aabb b45 = b44.moved(float3(0.12, 1.0, 0.08));
        Aabb b46 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b47 = b46.moved(float3(-0.1, 1.02, -0.1));
        Aabb b48 = b43.join(b45);
        Aabb b49 = b48.join(b47);
        Aabb b50 = b49.grown(float3(0.15 * 0.25));
        Aabb b51 = b50.grown(float3(abs(0.025)));
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b53 = b52.moved(float3(0.3, 0.9, 0.0));
        Aabb b54 = b53.aroundY();
        Aabb b55 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b56 = b55.moved(float3(0.16, 1.15, 0.0));
        Aabb b57 = b56.aroundY();
        Aabb b58 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b59 = b58.moved(float3(0.0, 1.2, 0.0));
        Aabb b60 = b54.join(b57);
        Aabb b61 = b60.join(b59);
        Aabb b62 = b41.join(b51);
        Aabb b63 = b62.join(b61);
        Aabb b64 = b63.scaled(0.8);
        Aabb b65 = b64.moved(float3(0.0, 0.6, 0.0));
        Aabb b66 = b30.join(b65);
        Aabb b67 = b66.moved(float3(4.65, 0.0, -10.65));
        Aabb b68 = b28.join(b67);
        Aabb b69 = b68.mirrored(true, false, false);
        Aabb b70 = Aabb.centered(float3(0.0), float3(3.8, 0.6, 1.0));
        Aabb b71 = b70.moved(float3(0.0, 0.6, -7.0));
        Aabb b72 = Aabb.centered(float3(0.0), float3(3.15, 0.525, 0.225));
        Aabb b73 = b72.moved(float3(0.0, 0.525, -8.225));
        Aabb b74 = Aabb.centered(float3(0.0), float3(3.8, 0.525, 0.125));
        Aabb b75 = b74.moved(float3(0.0, 0.525, -5.875));
        Aabb b76 = b73.join(b75);
        Aabb b77 = Aabb.centered(float3(0.0), float3(3.3, 0.45, 0.45));
        Aabb b78 = b77.moved(float3(0.0, 0.45, -8.45));
        Aabb b79 = Aabb.centered(float3(0.0), float3(3.8, 0.45, 0.125));
        Aabb b80 = b79.moved(float3(0.0, 0.45, -5.625));
        Aabb b81 = b78.join(b80);
        Aabb b82 = Aabb.centered(float3(0.0), float3(3.45, 0.375, 0.675));
        Aabb b83 = b82.moved(float3(0.0, 0.375, -8.675));
        Aabb b84 = Aabb.centered(float3(0.0), float3(3.8, 0.375, 0.125));
        Aabb b85 = b84.moved(float3(0.0, 0.375, -5.375));
        Aabb b86 = b83.join(b85);
        Aabb b87 = Aabb.centered(float3(0.0), float3(3.6, 0.3, 0.9));
        Aabb b88 = b87.moved(float3(0.0, 0.3, -8.9));
        Aabb b89 = Aabb.centered(float3(0.0), float3(3.8, 0.3, 0.125));
        Aabb b90 = b89.moved(float3(0.0, 0.3, -5.125));
        Aabb b91 = b88.join(b90);
        Aabb b92 = Aabb.centered(float3(0.0), float3(3.75, 0.225, 1.125));
        Aabb b93 = b92.moved(float3(0.0, 0.225, -9.125));
        Aabb b94 = Aabb.centered(float3(0.0), float3(3.8, 0.225, 0.125));
        Aabb b95 = b94.moved(float3(0.0, 0.225, -4.875));
        Aabb b96 = b93.join(b95);
        Aabb b97 = Aabb.centered(float3(0.0), float3(3.9, 0.15, 1.35));
        Aabb b98 = b97.moved(float3(0.0, 0.15, -9.35));
        Aabb b99 = Aabb.centered(float3(0.0), float3(3.8, 0.15, 0.125));
        Aabb b100 = b99.moved(float3(0.0, 0.15, -4.625));
        Aabb b101 = b98.join(b100);
        Aabb b102 = Aabb.centered(float3(0.0), float3(4.05, 0.075, 1.575));
        Aabb b103 = b102.moved(float3(0.0, 0.075, -9.575));
        Aabb b104 = Aabb.centered(float3(0.0), float3(3.8, 0.075, 0.125));
        Aabb b105 = b104.moved(float3(0.0, 0.075, -4.375));
        Aabb b106 = b103.join(b105);
        Aabb b107 = b71.join(b76);
        Aabb b108 = b107.join(b81);
        Aabb b109 = b108.join(b86);
        Aabb b110 = b109.join(b91);
        Aabb b111 = b110.join(b96);
        Aabb b112 = b111.join(b101);
        Aabb b113 = b112.join(b106);
        Aabb b114 = b4.join(b18);
        Aabb b115 = b114.join(b23);
        Aabb b116 = b115.join(b69);
        Aabb b117 = b116.join(b113);
        return b117;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 8.5, -6.0);
        R v1 = sdfBox<R>(p0, float3(5.0, 8.5, 2.0), 0.0, 1u);
        float3 p2 = p - float3(0.0, 11.15, -2.0);
        R v3 = sdfBox<R>(p2, float3(5.0, 5.85, 2.0), 0.0, 1u);
        R v4 = R.opUnion(v1, v3);
        float3 p5 = p - float3(0.0, 3.5, -5.55);
        R v6 = sdfBox<R>(p5, float3(3.8, 3.5, 1.65), 0.0, 1u);
        float3 p7 = p - float3(0.0, 0.0, -8.0);
        float3 p8 = p7 - float3(0.0, 1.7, 0.0);
        R v9 = sdfBox<R>(p8, float3(1.8, 1.7, 1.5), 0.0, 1u);
        float3 p10 = p7 - float3(1.8, 3.4, 0.0);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        R v12 = sdfCylinder<R>(f11.p, 3.6, 1.5, 0.0, 1u);
        R v13 = f11.apply(v12);
        float3 p14 = p7 - float3(-1.8, 3.4, 0.0);
        Frame f15 = rotated(p14, float3(1.0, 0.0, 0.0), 90.0);
        R v16 = sdfCylinder<R>(f15.p, 3.6, 1.5, 0.0, 1u);
        R v17 = f15.apply(v16);
        float3 p18 = p7 - float3(0.0, 3.4, 0.0);
        R v19 = sdfBox<R>(p18, float3(1.8, 3.1176915, 1.5), 0.0, 1u);
        R v20 = R.opIntersect(v13, v17);
        R v21 = R.opIntersect(v20, v19);
        R v22 = R.opUnion(v9, v21);
        float3 p23 = p - float3(0.0, 8.0, -8.0);
        float3 p24 = p23 - float3(0.0, 1.6, 0.0);
        R v25 = sdfBox<R>(p24, float3(1.2, 1.6, 0.5), 0.0, 1u);
        float3 p26 = p23 - float3(1.2, 3.2, 0.0);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfCylinder<R>(f27.p, 2.4, 0.5, 0.0, 1u);
        R v29 = f27.apply(v28);
        float3 p30 = p23 - float3(-1.2, 3.2, 0.0);
        Frame f31 = rotated(p30, float3(1.0, 0.0, 0.0), 90.0);
        R v32 = sdfCylinder<R>(f31.p, 2.4, 0.5, 0.0, 1u);
        R v33 = f31.apply(v32);
        float3 p34 = p23 - float3(0.0, 3.2, 0.0);
        R v35 = sdfBox<R>(p34, float3(1.2, 2.078461, 0.5), 0.0, 1u);
        R v36 = R.opIntersect(v29, v33);
        R v37 = R.opIntersect(v36, v35);
        R v38 = R.opUnion(v25, v37);
        R v39 = R.opUnion(v6, v22);
        R v40 = R.opUnion(v39, v38);
        R v41 = R.opSubtract(v4, v40);
        float3 p42 = p - float3(0.0, 8.0, -7.55);
        float3 p43 = p42 - float3(0.0, 1.6, 0.0);
        R v44 = sdfBox<R>(p43, float3(1.2, 1.6, 0.05), 0.0, 2u);
        float3 p45 = p42 - float3(1.2, 3.2, 0.0);
        Frame f46 = rotated(p45, float3(1.0, 0.0, 0.0), 90.0);
        R v47 = sdfCylinder<R>(f46.p, 2.4, 0.05, 0.0, 2u);
        R v48 = f46.apply(v47);
        float3 p49 = p42 - float3(-1.2, 3.2, 0.0);
        Frame f50 = rotated(p49, float3(1.0, 0.0, 0.0), 90.0);
        R v51 = sdfCylinder<R>(f50.p, 2.4, 0.05, 0.0, 2u);
        R v52 = f50.apply(v51);
        float3 p53 = p42 - float3(0.0, 3.2, 0.0);
        R v54 = sdfBox<R>(p53, float3(1.2, 2.078461, 0.05), 0.0, 2u);
        R v55 = R.opIntersect(v48, v52);
        R v56 = R.opIntersect(v55, v54);
        R v57 = R.opUnion(v44, v56);
        float3 p58 = p - float3(0.0, 19.5, -6.0);
        R v59 = sdfBox<R>(p58, float3(5.3, 2.5, 2.3), 0.0, 3u);
        Frame f60 = mirrorAcross(p58, float3(1.0, 0.0, 0.0));
        R v61 = sdfPlane<R>(f60.p, float3(0.6862204, 0.7273936, 0.0), 1.8184842, 3u);
        R v62 = f60.apply(v61);
        R v63 = R.opIntersect(v59, v62);
        Frame f64 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p65 = f64.p - float3(5.0, 9.25, -8.0);
        R v66 = sdfBox<R>(p65, float3(0.45, 9.25, 0.45), 0.0, 1u);
        float3 p67 = f64.p - float3(5.0, 19.75, -8.0);
        R v68 = sdfCone<R>(p67, 1.25, 0.5, 0.0, 1u);
        R v69 = R.opUnion(v66, v68);
        float3 p70 = f64.p - float3(4.65, 0.0, -10.65);
        float3 p71 = p70 - float3(0.0, 0.3, 0.0);
        R v72 = sdfBox<R>(p71, float3(0.5, 0.3, 0.5), 0.04, 4u);
        float3 p73 = p70 - float3(0.0, 0.6, 0.0);
        Frame f74 = scaled(p73, 0.8);
        float3 p75 = f74.p - float3(0.0, 0.04, 0.0);
        R v76 = sdfCylinder<R>(p75, 0.22, 0.04, 0.01, 4u);
        float3 p77 = f74.p - float3(0.0, 0.19, 0.0);
        R v78 = sdfCone<R>(p77, 0.11, 0.12, 0.07, 4u);
        float3 p79 = f74.p - float3(0.0, 0.55, 0.0);
        R v80 = sdfEllipsoid<R>(p79, float3(0.38, 0.34, 0.38), 4u);
        float3 p81 = f74.p - float3(0.0, 0.95, 0.0);
        R v82 = sdfBox<R>(p81, float3(0.5, 0.25, 0.5), 0.0, 4u);
        float3 p83 = f74.p - float3(0.0, 0.8, 0.0);
        R v84 = sdfCylinder<R>(p83, 0.27, 0.2, 0.0, 4u);
        R v85 = R.opSubtract(v80, v82);
        R v86 = R.opSubtract(v85, v84);
        float3 p87 = f74.p - float3(0.0, 0.7, 0.0);
        R v88 = sdfTorus<R>(p87, 0.3, 0.045, 4u);
        R v89 = R.opUnion(v76, v78);
        R v90 = R.opUnion(v89, v86);
        R v91 = R.opUnion(v90, v88);
        float3 p92 = f74.p - float3(0.0, 0.85, 0.0);
        R v93 = sdfSphere<R>(p92, 0.32, 5u);
        float3 p94 = f74.p - float3(0.12, 1.0, 0.08);
        R v95 = sdfSphere<R>(p94, 0.22, 5u);
        float3 p96 = f74.p - float3(-0.1, 1.02, -0.1);
        R v97 = sdfSphere<R>(p96, 0.2, 5u);
        R v98 = R.opSmoothUnion(v93, v95, 0.15);
        R v99 = R.opSmoothUnion(v98, v97, 0.15);
        R v100 = displaced(v99, f74.p, 0.025, 18.0);
        Frame f101 = repeatedPolar(f74.p, 9);
        float3 p102 = f101.p - float3(0.3, 0.9, 0.0);
        R v103 = sdfSphere<R>(p102, 0.05, 6u);
        R v104 = f101.apply(v103);
        Frame f105 = repeatedPolar(f74.p, 5);
        float3 p106 = f105.p - float3(0.16, 1.15, 0.0);
        R v107 = sdfSphere<R>(p106, 0.05, 6u);
        R v108 = f105.apply(v107);
        float3 p109 = f74.p - float3(0.0, 1.2, 0.0);
        R v110 = sdfSphere<R>(p109, 0.05, 6u);
        R v111 = R.opUnion(v104, v108);
        R v112 = R.opUnion(v111, v110);
        R v113 = R.opUnion(v91, v100);
        R v114 = R.opUnion(v113, v112);
        R v115 = f74.apply(v114);
        R v116 = R.opUnion(v72, v115);
        R v117 = R.opUnion(v69, v116);
        R v118 = f64.apply(v117);
        float3 p119 = p - float3(0.0, 0.6, -7.0);
        R v120 = sdfBox<R>(p119, float3(3.8, 0.6, 1.0), 0.0, 1u);
        float3 p121 = p - float3(0.0, 0.525, -8.225);
        R v122 = sdfBox<R>(p121, float3(3.15, 0.525, 0.225), 0.0, 1u);
        float3 p123 = p - float3(0.0, 0.525, -5.875);
        R v124 = sdfBox<R>(p123, float3(3.8, 0.525, 0.125), 0.0, 1u);
        R v125 = R.opUnion(v122, v124);
        float3 p126 = p - float3(0.0, 0.45, -8.45);
        R v127 = sdfBox<R>(p126, float3(3.3, 0.45, 0.45), 0.0, 1u);
        float3 p128 = p - float3(0.0, 0.45, -5.625);
        R v129 = sdfBox<R>(p128, float3(3.8, 0.45, 0.125), 0.0, 1u);
        R v130 = R.opUnion(v127, v129);
        float3 p131 = p - float3(0.0, 0.375, -8.675);
        R v132 = sdfBox<R>(p131, float3(3.45, 0.375, 0.675), 0.0, 1u);
        float3 p133 = p - float3(0.0, 0.375, -5.375);
        R v134 = sdfBox<R>(p133, float3(3.8, 0.375, 0.125), 0.0, 1u);
        R v135 = R.opUnion(v132, v134);
        float3 p136 = p - float3(0.0, 0.3, -8.9);
        R v137 = sdfBox<R>(p136, float3(3.6, 0.3, 0.9), 0.0, 1u);
        float3 p138 = p - float3(0.0, 0.3, -5.125);
        R v139 = sdfBox<R>(p138, float3(3.8, 0.3, 0.125), 0.0, 1u);
        R v140 = R.opUnion(v137, v139);
        float3 p141 = p - float3(0.0, 0.225, -9.125);
        R v142 = sdfBox<R>(p141, float3(3.75, 0.225, 1.125), 0.0, 1u);
        float3 p143 = p - float3(0.0, 0.225, -4.875);
        R v144 = sdfBox<R>(p143, float3(3.8, 0.225, 0.125), 0.0, 1u);
        R v145 = R.opUnion(v142, v144);
        float3 p146 = p - float3(0.0, 0.15, -9.35);
        R v147 = sdfBox<R>(p146, float3(3.9, 0.15, 1.35), 0.0, 1u);
        float3 p148 = p - float3(0.0, 0.15, -4.625);
        R v149 = sdfBox<R>(p148, float3(3.8, 0.15, 0.125), 0.0, 1u);
        R v150 = R.opUnion(v147, v149);
        float3 p151 = p - float3(0.0, 0.075, -9.575);
        R v152 = sdfBox<R>(p151, float3(4.05, 0.075, 1.575), 0.0, 1u);
        float3 p153 = p - float3(0.0, 0.075, -4.375);
        R v154 = sdfBox<R>(p153, float3(3.8, 0.075, 0.125), 0.0, 1u);
        R v155 = R.opUnion(v152, v154);
        R v156 = R.opUnion(v120, v125);
        R v157 = R.opUnion(v156, v130);
        R v158 = R.opUnion(v157, v135);
        R v159 = R.opUnion(v158, v140);
        R v160 = R.opUnion(v159, v145);
        R v161 = R.opUnion(v160, v150);
        R v162 = R.opUnion(v161, v155);
        R v163 = R.opUnion(v41, v57);
        R v164 = R.opUnion(v163, v63);
        R v165 = R.opUnion(v164, v118);
        R v166 = R.opUnion(v165, v162);
        return v166;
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
