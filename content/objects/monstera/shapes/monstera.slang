// Generated from monstera.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "pot" 2 "soil" 3 "leaf" (0 unused).
import sdf;

public struct SealMonstera : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.16, 0.14, 0.16));
        Aabb b1 = Aabb(float3(b0.lo.x * max(0.8, 1.0), b0.lo.y, b0.lo.z * max(0.8, 1.0)), float3(b0.hi.x * max(0.8, 1.0), b0.hi.y, b0.hi.z * max(0.8, 1.0)));
        Aabb b2 = b1.moved(float3(0.0, 0.14, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.145, 0.005, 0.145));
        Aabb b4 = b3.moved(float3(0.0, 0.26, 0.0));
        Aabb b5 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.68, 0.0)), float3(0.24, 0.85, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.68, 0.0)), float3(0.24, 0.85, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b6 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b7 = b6.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.003), float3(b7.hi.xy, 0.003));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), -60.0));
        Aabb b11 = b10.moved(float3(0.24, 0.85, 0.0));
        Aabb b12 = b5.join(b11);
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b14 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.84, 0.0)), float3(0.14, 1.05, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.84, 0.0)), float3(0.14, 1.05, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b15 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b16 = b15.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b17 = Aabb(float3(b16.lo.xy, -0.003), float3(b16.hi.xy, 0.003));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b20 = b19.moved(float3(0.14, 1.05, 0.0));
        Aabb b21 = b14.join(b20);
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 50.0));
        Aabb b23 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.6, 0.0)), float3(0.22, 0.75, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.6, 0.0)), float3(0.22, 0.75, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b24 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b25 = b24.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b26 = Aabb(float3(b25.lo.xy, -0.003), float3(b25.hi.xy, 0.003));
        Aabb b27 = b26.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 0.0, 1.0), -55.0));
        Aabb b29 = b28.moved(float3(0.22, 0.75, 0.0));
        Aabb b30 = b23.join(b29);
        Aabb b31 = b30.turned(rotationAbout(float3(0.0, 1.0, 0.0), 110.0));
        Aabb b32 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.76, 0.0)), float3(0.16, 0.95, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.76, 0.0)), float3(0.16, 0.95, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b33 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b34 = b33.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b35 = Aabb(float3(b34.lo.xy, -0.003), float3(b34.hi.xy, 0.003));
        Aabb b36 = b35.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 0.0, 1.0), -40.0));
        Aabb b38 = b37.moved(float3(0.16, 0.95, 0.0));
        Aabb b39 = b32.join(b38);
        Aabb b40 = b39.turned(rotationAbout(float3(0.0, 1.0, 0.0), 170.0));
        Aabb b41 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.56, 0.0)), float3(0.24, 0.7, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.56, 0.0)), float3(0.24, 0.7, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b42 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b43 = b42.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b44 = Aabb(float3(b43.lo.xy, -0.003), float3(b43.hi.xy, 0.003));
        Aabb b45 = b44.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b46 = b45.turned(rotationAbout(float3(0.0, 0.0, 1.0), -60.0));
        Aabb b47 = b46.moved(float3(0.24, 0.7, 0.0));
        Aabb b48 = b41.join(b47);
        Aabb b49 = b48.turned(rotationAbout(float3(0.0, 1.0, 0.0), 220.0));
        Aabb b50 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.8, 0.0)), float3(0.12, 1.0, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.8, 0.0)), float3(0.12, 1.0, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b51 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b52 = b51.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b53 = Aabb(float3(b52.lo.xy, -0.003), float3(b52.hi.xy, 0.003));
        Aabb b54 = b53.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b55 = b54.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b56 = b55.moved(float3(0.12, 1.0, 0.0));
        Aabb b57 = b50.join(b56);
        Aabb b58 = b57.turned(rotationAbout(float3(0.0, 1.0, 0.0), 280.0));
        Aabb b59 = Aabb(min(min(float3(0.0, 0.2, 0.0), float3(0.08, 0.64, 0.0)), float3(0.2, 0.8, 0.0)), max(max(float3(0.0, 0.2, 0.0), float3(0.08, 0.64, 0.0)), float3(0.2, 0.8, 0.0))).grown(float3(max(0.008, 0.006)));
        Aabb b60 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b61 = b60.moved(float3(float2(0.0, -0.2), 0.0));
        Aabb b62 = Aabb(float3(b61.lo.xy, -0.003), float3(b61.hi.xy, 0.003));
        Aabb b63 = b62.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b64 = b63.turned(rotationAbout(float3(0.0, 0.0, 1.0), -50.0));
        Aabb b65 = b64.moved(float3(0.2, 0.8, 0.0));
        Aabb b66 = b59.join(b65);
        Aabb b67 = b66.turned(rotationAbout(float3(0.0, 1.0, 0.0), 330.0));
        Aabb b68 = b13.join(b22);
        Aabb b69 = b68.join(b31);
        Aabb b70 = b69.join(b40);
        Aabb b71 = b70.join(b49);
        Aabb b72 = b71.join(b58);
        Aabb b73 = b72.join(b67);
        Aabb b74 = b2.join(b4);
        Aabb b75 = b74.join(b73);
        return b75;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.14, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.16, 0.14, 0.16));
        Frame f2 = tapered(p0, 0.8, 1.0, 0.14, no_diff(taperFactor(0.8, 1.0, 0.14, length(max(abs(b1.lo.xz), abs(b1.hi.xz))))));
        R v3 = sdfCylinder<R>(f2.p, 0.16, 0.14, 0.02, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p - float3(0.0, 0.3, 0.0);
        R v6 = sdfCylinder<R>(p5, 0.14, 0.05, 0.0, 1u);
        R v7 = R.opSubtract(v4, v6);
        float3 p8 = p - float3(0.0, 0.26, 0.0);
        R v9 = sdfCylinder<R>(p8, 0.145, 0.005, 0.0, 2u);
        Frame f10 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        R v11 = sdfCurve<R>(f10.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.68, 0.0), float3(0.24, 0.85, 0.0), 0.008, 0.006, 3u);
        float3 p12 = f10.p - float3(0.24, 0.85, 0.0);
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), -60.0);
        Frame f14 = rotated(f13.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e15 = extruded(f14.p, 0.003);
        float3 p16 = e15.p - float3(float2(0.0, -0.2), 0.0);
        R v17 = sdfHeart<R>(p16, 0.22, 3u);
        Frame f18 = mirrorAcross(e15.p, float3(float2(1.0, 0.0), 0.0));
        float3 p19 = f18.p - float3(float2(0.14, -0.09), 0.0);
        Frame f20 = rotatedZ(p19, 25.0);
        R v21 = sdfRectangle<R>(f20.p, float2(0.07, 0.007), 0.0, 3u);
        R v22 = f20.apply(v21);
        float3 p23 = f18.p - float3(float2(0.16, -0.01), 0.0);
        Frame f24 = rotatedZ(p23, 10.0);
        R v25 = sdfRectangle<R>(f24.p, float2(0.07, 0.007), 0.0, 3u);
        R v26 = f24.apply(v25);
        float3 p27 = f18.p - float3(float2(0.14, 0.06), 0.0);
        Frame f28 = rotatedZ(p27, -10.0);
        R v29 = sdfRectangle<R>(f28.p, float2(0.06, 0.007), 0.0, 3u);
        R v30 = f28.apply(v29);
        R v31 = R.opUnion(v22, v26);
        R v32 = R.opUnion(v31, v30);
        R v33 = f18.apply(v32);
        R v34 = R.opSubtract(v17, v33);
        R v35 = e15.apply(v34);
        R v36 = f14.apply(v35);
        R v37 = f13.apply(v36);
        R v38 = R.opUnion(v11, v37);
        R v39 = f10.apply(v38);
        Frame f40 = rotated(p, float3(0.0, 1.0, 0.0), 50.0);
        R v41 = sdfCurve<R>(f40.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.84, 0.0), float3(0.14, 1.05, 0.0), 0.008, 0.006, 3u);
        float3 p42 = f40.p - float3(0.14, 1.05, 0.0);
        Frame f43 = rotated(p42, float3(0.0, 0.0, 1.0), -35.0);
        Frame f44 = rotated(f43.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e45 = extruded(f44.p, 0.003);
        float3 p46 = e45.p - float3(float2(0.0, -0.2), 0.0);
        R v47 = sdfHeart<R>(p46, 0.22, 3u);
        Frame f48 = mirrorAcross(e45.p, float3(float2(1.0, 0.0), 0.0));
        float3 p49 = f48.p - float3(float2(0.14, -0.09), 0.0);
        Frame f50 = rotatedZ(p49, 25.0);
        R v51 = sdfRectangle<R>(f50.p, float2(0.07, 0.007), 0.0, 3u);
        R v52 = f50.apply(v51);
        float3 p53 = f48.p - float3(float2(0.16, -0.01), 0.0);
        Frame f54 = rotatedZ(p53, 10.0);
        R v55 = sdfRectangle<R>(f54.p, float2(0.07, 0.007), 0.0, 3u);
        R v56 = f54.apply(v55);
        float3 p57 = f48.p - float3(float2(0.14, 0.06), 0.0);
        Frame f58 = rotatedZ(p57, -10.0);
        R v59 = sdfRectangle<R>(f58.p, float2(0.06, 0.007), 0.0, 3u);
        R v60 = f58.apply(v59);
        R v61 = R.opUnion(v52, v56);
        R v62 = R.opUnion(v61, v60);
        R v63 = f48.apply(v62);
        R v64 = R.opSubtract(v47, v63);
        R v65 = e45.apply(v64);
        R v66 = f44.apply(v65);
        R v67 = f43.apply(v66);
        R v68 = R.opUnion(v41, v67);
        R v69 = f40.apply(v68);
        Frame f70 = rotated(p, float3(0.0, 1.0, 0.0), 110.0);
        R v71 = sdfCurve<R>(f70.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.6, 0.0), float3(0.22, 0.75, 0.0), 0.008, 0.006, 3u);
        float3 p72 = f70.p - float3(0.22, 0.75, 0.0);
        Frame f73 = rotated(p72, float3(0.0, 0.0, 1.0), -55.0);
        Frame f74 = rotated(f73.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e75 = extruded(f74.p, 0.003);
        float3 p76 = e75.p - float3(float2(0.0, -0.2), 0.0);
        R v77 = sdfHeart<R>(p76, 0.22, 3u);
        Frame f78 = mirrorAcross(e75.p, float3(float2(1.0, 0.0), 0.0));
        float3 p79 = f78.p - float3(float2(0.14, -0.09), 0.0);
        Frame f80 = rotatedZ(p79, 25.0);
        R v81 = sdfRectangle<R>(f80.p, float2(0.07, 0.007), 0.0, 3u);
        R v82 = f80.apply(v81);
        float3 p83 = f78.p - float3(float2(0.16, -0.01), 0.0);
        Frame f84 = rotatedZ(p83, 10.0);
        R v85 = sdfRectangle<R>(f84.p, float2(0.07, 0.007), 0.0, 3u);
        R v86 = f84.apply(v85);
        float3 p87 = f78.p - float3(float2(0.14, 0.06), 0.0);
        Frame f88 = rotatedZ(p87, -10.0);
        R v89 = sdfRectangle<R>(f88.p, float2(0.06, 0.007), 0.0, 3u);
        R v90 = f88.apply(v89);
        R v91 = R.opUnion(v82, v86);
        R v92 = R.opUnion(v91, v90);
        R v93 = f78.apply(v92);
        R v94 = R.opSubtract(v77, v93);
        R v95 = e75.apply(v94);
        R v96 = f74.apply(v95);
        R v97 = f73.apply(v96);
        R v98 = R.opUnion(v71, v97);
        R v99 = f70.apply(v98);
        Frame f100 = rotated(p, float3(0.0, 1.0, 0.0), 170.0);
        R v101 = sdfCurve<R>(f100.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.76, 0.0), float3(0.16, 0.95, 0.0), 0.008, 0.006, 3u);
        float3 p102 = f100.p - float3(0.16, 0.95, 0.0);
        Frame f103 = rotated(p102, float3(0.0, 0.0, 1.0), -40.0);
        Frame f104 = rotated(f103.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e105 = extruded(f104.p, 0.003);
        float3 p106 = e105.p - float3(float2(0.0, -0.2), 0.0);
        R v107 = sdfHeart<R>(p106, 0.22, 3u);
        Frame f108 = mirrorAcross(e105.p, float3(float2(1.0, 0.0), 0.0));
        float3 p109 = f108.p - float3(float2(0.14, -0.09), 0.0);
        Frame f110 = rotatedZ(p109, 25.0);
        R v111 = sdfRectangle<R>(f110.p, float2(0.07, 0.007), 0.0, 3u);
        R v112 = f110.apply(v111);
        float3 p113 = f108.p - float3(float2(0.16, -0.01), 0.0);
        Frame f114 = rotatedZ(p113, 10.0);
        R v115 = sdfRectangle<R>(f114.p, float2(0.07, 0.007), 0.0, 3u);
        R v116 = f114.apply(v115);
        float3 p117 = f108.p - float3(float2(0.14, 0.06), 0.0);
        Frame f118 = rotatedZ(p117, -10.0);
        R v119 = sdfRectangle<R>(f118.p, float2(0.06, 0.007), 0.0, 3u);
        R v120 = f118.apply(v119);
        R v121 = R.opUnion(v112, v116);
        R v122 = R.opUnion(v121, v120);
        R v123 = f108.apply(v122);
        R v124 = R.opSubtract(v107, v123);
        R v125 = e105.apply(v124);
        R v126 = f104.apply(v125);
        R v127 = f103.apply(v126);
        R v128 = R.opUnion(v101, v127);
        R v129 = f100.apply(v128);
        Frame f130 = rotated(p, float3(0.0, 1.0, 0.0), 220.0);
        R v131 = sdfCurve<R>(f130.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.56, 0.0), float3(0.24, 0.7, 0.0), 0.008, 0.006, 3u);
        float3 p132 = f130.p - float3(0.24, 0.7, 0.0);
        Frame f133 = rotated(p132, float3(0.0, 0.0, 1.0), -60.0);
        Frame f134 = rotated(f133.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e135 = extruded(f134.p, 0.003);
        float3 p136 = e135.p - float3(float2(0.0, -0.2), 0.0);
        R v137 = sdfHeart<R>(p136, 0.22, 3u);
        Frame f138 = mirrorAcross(e135.p, float3(float2(1.0, 0.0), 0.0));
        float3 p139 = f138.p - float3(float2(0.14, -0.09), 0.0);
        Frame f140 = rotatedZ(p139, 25.0);
        R v141 = sdfRectangle<R>(f140.p, float2(0.07, 0.007), 0.0, 3u);
        R v142 = f140.apply(v141);
        float3 p143 = f138.p - float3(float2(0.16, -0.01), 0.0);
        Frame f144 = rotatedZ(p143, 10.0);
        R v145 = sdfRectangle<R>(f144.p, float2(0.07, 0.007), 0.0, 3u);
        R v146 = f144.apply(v145);
        float3 p147 = f138.p - float3(float2(0.14, 0.06), 0.0);
        Frame f148 = rotatedZ(p147, -10.0);
        R v149 = sdfRectangle<R>(f148.p, float2(0.06, 0.007), 0.0, 3u);
        R v150 = f148.apply(v149);
        R v151 = R.opUnion(v142, v146);
        R v152 = R.opUnion(v151, v150);
        R v153 = f138.apply(v152);
        R v154 = R.opSubtract(v137, v153);
        R v155 = e135.apply(v154);
        R v156 = f134.apply(v155);
        R v157 = f133.apply(v156);
        R v158 = R.opUnion(v131, v157);
        R v159 = f130.apply(v158);
        Frame f160 = rotated(p, float3(0.0, 1.0, 0.0), 280.0);
        R v161 = sdfCurve<R>(f160.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.8, 0.0), float3(0.12, 1.0, 0.0), 0.008, 0.006, 3u);
        float3 p162 = f160.p - float3(0.12, 1.0, 0.0);
        Frame f163 = rotated(p162, float3(0.0, 0.0, 1.0), -30.0);
        Frame f164 = rotated(f163.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e165 = extruded(f164.p, 0.003);
        float3 p166 = e165.p - float3(float2(0.0, -0.2), 0.0);
        R v167 = sdfHeart<R>(p166, 0.22, 3u);
        Frame f168 = mirrorAcross(e165.p, float3(float2(1.0, 0.0), 0.0));
        float3 p169 = f168.p - float3(float2(0.14, -0.09), 0.0);
        Frame f170 = rotatedZ(p169, 25.0);
        R v171 = sdfRectangle<R>(f170.p, float2(0.07, 0.007), 0.0, 3u);
        R v172 = f170.apply(v171);
        float3 p173 = f168.p - float3(float2(0.16, -0.01), 0.0);
        Frame f174 = rotatedZ(p173, 10.0);
        R v175 = sdfRectangle<R>(f174.p, float2(0.07, 0.007), 0.0, 3u);
        R v176 = f174.apply(v175);
        float3 p177 = f168.p - float3(float2(0.14, 0.06), 0.0);
        Frame f178 = rotatedZ(p177, -10.0);
        R v179 = sdfRectangle<R>(f178.p, float2(0.06, 0.007), 0.0, 3u);
        R v180 = f178.apply(v179);
        R v181 = R.opUnion(v172, v176);
        R v182 = R.opUnion(v181, v180);
        R v183 = f168.apply(v182);
        R v184 = R.opSubtract(v167, v183);
        R v185 = e165.apply(v184);
        R v186 = f164.apply(v185);
        R v187 = f163.apply(v186);
        R v188 = R.opUnion(v161, v187);
        R v189 = f160.apply(v188);
        Frame f190 = rotated(p, float3(0.0, 1.0, 0.0), 330.0);
        R v191 = sdfCurve<R>(f190.p, float3(0.0, 0.2, 0.0), float3(0.08, 0.64, 0.0), float3(0.2, 0.8, 0.0), 0.008, 0.006, 3u);
        float3 p192 = f190.p - float3(0.2, 0.8, 0.0);
        Frame f193 = rotated(p192, float3(0.0, 0.0, 1.0), -50.0);
        Frame f194 = rotated(f193.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e195 = extruded(f194.p, 0.003);
        float3 p196 = e195.p - float3(float2(0.0, -0.2), 0.0);
        R v197 = sdfHeart<R>(p196, 0.22, 3u);
        Frame f198 = mirrorAcross(e195.p, float3(float2(1.0, 0.0), 0.0));
        float3 p199 = f198.p - float3(float2(0.14, -0.09), 0.0);
        Frame f200 = rotatedZ(p199, 25.0);
        R v201 = sdfRectangle<R>(f200.p, float2(0.07, 0.007), 0.0, 3u);
        R v202 = f200.apply(v201);
        float3 p203 = f198.p - float3(float2(0.16, -0.01), 0.0);
        Frame f204 = rotatedZ(p203, 10.0);
        R v205 = sdfRectangle<R>(f204.p, float2(0.07, 0.007), 0.0, 3u);
        R v206 = f204.apply(v205);
        float3 p207 = f198.p - float3(float2(0.14, 0.06), 0.0);
        Frame f208 = rotatedZ(p207, -10.0);
        R v209 = sdfRectangle<R>(f208.p, float2(0.06, 0.007), 0.0, 3u);
        R v210 = f208.apply(v209);
        R v211 = R.opUnion(v202, v206);
        R v212 = R.opUnion(v211, v210);
        R v213 = f198.apply(v212);
        R v214 = R.opSubtract(v197, v213);
        R v215 = e195.apply(v214);
        R v216 = f194.apply(v215);
        R v217 = f193.apply(v216);
        R v218 = R.opUnion(v191, v217);
        R v219 = f190.apply(v218);
        R v220 = R.opUnion(v39, v69);
        R v221 = R.opUnion(v220, v99);
        R v222 = R.opUnion(v221, v129);
        R v223 = R.opUnion(v222, v159);
        R v224 = R.opUnion(v223, v189);
        R v225 = R.opUnion(v224, v219);
        R v226 = R.opUnion(v7, v9);
        R v227 = R.opUnion(v226, v225);
        return v227;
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
