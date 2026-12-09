// Generated from potted_plant.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "terracotta" 2 "soil" 3 "leaf" (0 unused).
import sdf;

public struct SlimePottedPlant : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(max(0.09, 0.11), 0.1), 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.1, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11 + 0.015, 0.015, 0.11 + 0.015));
        Aabb b5 = b4.moved(float3(0.0, 0.2, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.1, 0.005, 0.1));
        Aabb b8 = b7.moved(float3(0.0, 0.19, 0.0));
        float3 c9 = float3(0.01, 0.2, 0.0);
        float3 c10 = float3(0.14, 0.36, 0.0);
        float3 c11 = float3(0.28, 0.24, 0.0);
        Aabb b12 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0));
        Aabb b13 = b12.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        float3 c15 = float3(0.01, 0.2, 0.0);
        float3 c16 = float3(0.16, 0.408, 0.0);
        float3 c17 = float3(0.32, 0.252, 0.0);
        Aabb b18 = Aabb.around(c15, c17, 0.0).join(Aabb.around(c16, c16, 0.0));
        Aabb b19 = b18.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 32.7));
        float3 c21 = float3(0.01, 0.2, 0.0);
        float3 c22 = float3(0.18, 0.36, 0.0);
        float3 c23 = float3(0.36, 0.24, 0.0);
        Aabb b24 = Aabb.around(c21, c23, 0.0).join(Aabb.around(c22, c22, 0.0));
        Aabb b25 = b24.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 1.0, 0.0), 65.4));
        float3 c27 = float3(0.01, 0.2, 0.0);
        float3 c28 = float3(0.14, 0.408, 0.0);
        float3 c29 = float3(0.28, 0.252, 0.0);
        Aabb b30 = Aabb.around(c27, c29, 0.0).join(Aabb.around(c28, c28, 0.0));
        Aabb b31 = b30.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b32 = b31.turned(rotationAbout(float3(0.0, 1.0, 0.0), 98.1));
        float3 c33 = float3(0.01, 0.2, 0.0);
        float3 c34 = float3(0.16, 0.36, 0.0);
        float3 c35 = float3(0.32, 0.24, 0.0);
        Aabb b36 = Aabb.around(c33, c35, 0.0).join(Aabb.around(c34, c34, 0.0));
        Aabb b37 = b36.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 1.0, 0.0), 130.8));
        float3 c39 = float3(0.01, 0.2, 0.0);
        float3 c40 = float3(0.18, 0.408, 0.0);
        float3 c41 = float3(0.36, 0.252, 0.0);
        Aabb b42 = Aabb.around(c39, c41, 0.0).join(Aabb.around(c40, c40, 0.0));
        Aabb b43 = b42.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b44 = b43.turned(rotationAbout(float3(0.0, 1.0, 0.0), 163.5));
        float3 c45 = float3(0.01, 0.2, 0.0);
        float3 c46 = float3(0.14, 0.36, 0.0);
        float3 c47 = float3(0.28, 0.24, 0.0);
        Aabb b48 = Aabb.around(c45, c47, 0.0).join(Aabb.around(c46, c46, 0.0));
        Aabb b49 = b48.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b50 = b49.turned(rotationAbout(float3(0.0, 1.0, 0.0), 196.2));
        float3 c51 = float3(0.01, 0.2, 0.0);
        float3 c52 = float3(0.16, 0.408, 0.0);
        float3 c53 = float3(0.32, 0.252, 0.0);
        Aabb b54 = Aabb.around(c51, c53, 0.0).join(Aabb.around(c52, c52, 0.0));
        Aabb b55 = b54.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b56 = b55.turned(rotationAbout(float3(0.0, 1.0, 0.0), 228.9));
        float3 c57 = float3(0.01, 0.2, 0.0);
        float3 c58 = float3(0.18, 0.36, 0.0);
        float3 c59 = float3(0.36, 0.24, 0.0);
        Aabb b60 = Aabb.around(c57, c59, 0.0).join(Aabb.around(c58, c58, 0.0));
        Aabb b61 = b60.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b62 = b61.turned(rotationAbout(float3(0.0, 1.0, 0.0), 261.6));
        float3 c63 = float3(0.01, 0.2, 0.0);
        float3 c64 = float3(0.14, 0.408, 0.0);
        float3 c65 = float3(0.28, 0.252, 0.0);
        Aabb b66 = Aabb.around(c63, c65, 0.0).join(Aabb.around(c64, c64, 0.0));
        Aabb b67 = b66.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b68 = b67.turned(rotationAbout(float3(0.0, 1.0, 0.0), 294.3));
        float3 c69 = float3(0.01, 0.2, 0.0);
        float3 c70 = float3(0.16, 0.36, 0.0);
        float3 c71 = float3(0.32, 0.24, 0.0);
        Aabb b72 = Aabb.around(c69, c71, 0.0).join(Aabb.around(c70, c70, 0.0));
        Aabb b73 = b72.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b74 = b73.turned(rotationAbout(float3(0.0, 1.0, 0.0), 327.0));
        float3 c75 = float3(0.01, 0.2, 0.0);
        float3 c76 = float3(0.065, 0.52, 0.0);
        float3 c77 = float3(0.13, 0.28, 0.0);
        Aabb b78 = Aabb.around(c75, c77, 0.0).join(Aabb.around(c76, c76, 0.0));
        Aabb b79 = b78.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b80 = b79.turned(rotationAbout(float3(0.0, 1.0, 0.0), 15.0));
        float3 c81 = float3(0.01, 0.2, 0.0);
        float3 c82 = float3(0.065, 0.52, 0.0);
        float3 c83 = float3(0.13, 0.28, 0.0);
        Aabb b84 = Aabb.around(c81, c83, 0.0).join(Aabb.around(c82, c82, 0.0));
        Aabb b85 = b84.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b86 = b85.turned(rotationAbout(float3(0.0, 1.0, 0.0), 66.4));
        float3 c87 = float3(0.01, 0.2, 0.0);
        float3 c88 = float3(0.065, 0.52, 0.0);
        float3 c89 = float3(0.13, 0.28, 0.0);
        Aabb b90 = Aabb.around(c87, c89, 0.0).join(Aabb.around(c88, c88, 0.0));
        Aabb b91 = b90.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b92 = b91.turned(rotationAbout(float3(0.0, 1.0, 0.0), 117.8));
        float3 c93 = float3(0.01, 0.2, 0.0);
        float3 c94 = float3(0.065, 0.52, 0.0);
        float3 c95 = float3(0.13, 0.28, 0.0);
        Aabb b96 = Aabb.around(c93, c95, 0.0).join(Aabb.around(c94, c94, 0.0));
        Aabb b97 = b96.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b98 = b97.turned(rotationAbout(float3(0.0, 1.0, 0.0), 169.2));
        float3 c99 = float3(0.01, 0.2, 0.0);
        float3 c100 = float3(0.065, 0.52, 0.0);
        float3 c101 = float3(0.13, 0.28, 0.0);
        Aabb b102 = Aabb.around(c99, c101, 0.0).join(Aabb.around(c100, c100, 0.0));
        Aabb b103 = b102.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b104 = b103.turned(rotationAbout(float3(0.0, 1.0, 0.0), 220.6));
        float3 c105 = float3(0.01, 0.2, 0.0);
        float3 c106 = float3(0.065, 0.52, 0.0);
        float3 c107 = float3(0.13, 0.28, 0.0);
        Aabb b108 = Aabb.around(c105, c107, 0.0).join(Aabb.around(c106, c106, 0.0));
        Aabb b109 = b108.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b110 = b109.turned(rotationAbout(float3(0.0, 1.0, 0.0), 272.0));
        float3 c111 = float3(0.01, 0.2, 0.0);
        float3 c112 = float3(0.065, 0.52, 0.0);
        float3 c113 = float3(0.13, 0.28, 0.0);
        Aabb b114 = Aabb.around(c111, c113, 0.0).join(Aabb.around(c112, c112, 0.0));
        Aabb b115 = b114.grown(float3((0.008 * max(1.0, 0.125))));
        Aabb b116 = b115.turned(rotationAbout(float3(0.0, 1.0, 0.0), 323.4));
        Aabb b117 = b14.join(b20);
        Aabb b118 = b117.join(b26);
        Aabb b119 = b118.join(b32);
        Aabb b120 = b119.join(b38);
        Aabb b121 = b120.join(b44);
        Aabb b122 = b121.join(b50);
        Aabb b123 = b122.join(b56);
        Aabb b124 = b123.join(b62);
        Aabb b125 = b124.join(b68);
        Aabb b126 = b125.join(b74);
        Aabb b127 = b126.join(b80);
        Aabb b128 = b127.join(b86);
        Aabb b129 = b128.join(b92);
        Aabb b130 = b129.join(b98);
        Aabb b131 = b130.join(b104);
        Aabb b132 = b131.join(b110);
        Aabb b133 = b132.join(b116);
        Aabb b134 = b6.join(b8);
        Aabb b135 = b134.join(b133);
        return b135;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Frame f1 = revolved(p0, 0.0);
        R v2 = sdfIsoscelesTrapezoid<R>(f1.p, 0.09, 0.11, 0.1, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.115, 0.0);
        Frame f5 = revolved(p4, 0.0);
        R v6 = sdfIsoscelesTrapezoid<R>(f5.p, 0.08, 0.1, 0.1, 1u);
        R v7 = f5.apply(v6);
        R v8 = R.opSubtract(v3, v7);
        float3 p9 = p - float3(0.0, 0.2, 0.0);
        R v10 = sdfTorus<R>(p9, 0.11, 0.015, 1u);
        R v11 = R.opUnion(v8, v10);
        float3 p12 = p - float3(0.0, 0.19, 0.0);
        R v13 = sdfCylinder<R>(p12, 0.1, 0.005, 0.0, 2u);
        Frame f14 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        float3 q15 = f14.p;
        float3 c16 = float3(0.01, 0.2, 0.0);
        float3 c17 = float3(0.14, 0.36, 0.0);
        float3 c18 = float3(0.28, 0.24, 0.0);
        CurveHit h19 = CurveHit.start();
        h19 = no_diff(curveQuadratic(h19, q15, c16, c17, c18));
        R v20 = sdfWire<R>(q15, h19, 0.008, 0.008 * 0.125, 3u);
        R v21 = f14.apply(v20);
        Frame f22 = rotated(p, float3(0.0, 1.0, 0.0), 32.7);
        float3 q23 = f22.p;
        float3 c24 = float3(0.01, 0.2, 0.0);
        float3 c25 = float3(0.16, 0.408, 0.0);
        float3 c26 = float3(0.32, 0.252, 0.0);
        CurveHit h27 = CurveHit.start();
        h27 = no_diff(curveQuadratic(h27, q23, c24, c25, c26));
        R v28 = sdfWire<R>(q23, h27, 0.008, 0.008 * 0.125, 3u);
        R v29 = f22.apply(v28);
        Frame f30 = rotated(p, float3(0.0, 1.0, 0.0), 65.4);
        float3 q31 = f30.p;
        float3 c32 = float3(0.01, 0.2, 0.0);
        float3 c33 = float3(0.18, 0.36, 0.0);
        float3 c34 = float3(0.36, 0.24, 0.0);
        CurveHit h35 = CurveHit.start();
        h35 = no_diff(curveQuadratic(h35, q31, c32, c33, c34));
        R v36 = sdfWire<R>(q31, h35, 0.008, 0.008 * 0.125, 3u);
        R v37 = f30.apply(v36);
        Frame f38 = rotated(p, float3(0.0, 1.0, 0.0), 98.1);
        float3 q39 = f38.p;
        float3 c40 = float3(0.01, 0.2, 0.0);
        float3 c41 = float3(0.14, 0.408, 0.0);
        float3 c42 = float3(0.28, 0.252, 0.0);
        CurveHit h43 = CurveHit.start();
        h43 = no_diff(curveQuadratic(h43, q39, c40, c41, c42));
        R v44 = sdfWire<R>(q39, h43, 0.008, 0.008 * 0.125, 3u);
        R v45 = f38.apply(v44);
        Frame f46 = rotated(p, float3(0.0, 1.0, 0.0), 130.8);
        float3 q47 = f46.p;
        float3 c48 = float3(0.01, 0.2, 0.0);
        float3 c49 = float3(0.16, 0.36, 0.0);
        float3 c50 = float3(0.32, 0.24, 0.0);
        CurveHit h51 = CurveHit.start();
        h51 = no_diff(curveQuadratic(h51, q47, c48, c49, c50));
        R v52 = sdfWire<R>(q47, h51, 0.008, 0.008 * 0.125, 3u);
        R v53 = f46.apply(v52);
        Frame f54 = rotated(p, float3(0.0, 1.0, 0.0), 163.5);
        float3 q55 = f54.p;
        float3 c56 = float3(0.01, 0.2, 0.0);
        float3 c57 = float3(0.18, 0.408, 0.0);
        float3 c58 = float3(0.36, 0.252, 0.0);
        CurveHit h59 = CurveHit.start();
        h59 = no_diff(curveQuadratic(h59, q55, c56, c57, c58));
        R v60 = sdfWire<R>(q55, h59, 0.008, 0.008 * 0.125, 3u);
        R v61 = f54.apply(v60);
        Frame f62 = rotated(p, float3(0.0, 1.0, 0.0), 196.2);
        float3 q63 = f62.p;
        float3 c64 = float3(0.01, 0.2, 0.0);
        float3 c65 = float3(0.14, 0.36, 0.0);
        float3 c66 = float3(0.28, 0.24, 0.0);
        CurveHit h67 = CurveHit.start();
        h67 = no_diff(curveQuadratic(h67, q63, c64, c65, c66));
        R v68 = sdfWire<R>(q63, h67, 0.008, 0.008 * 0.125, 3u);
        R v69 = f62.apply(v68);
        Frame f70 = rotated(p, float3(0.0, 1.0, 0.0), 228.9);
        float3 q71 = f70.p;
        float3 c72 = float3(0.01, 0.2, 0.0);
        float3 c73 = float3(0.16, 0.408, 0.0);
        float3 c74 = float3(0.32, 0.252, 0.0);
        CurveHit h75 = CurveHit.start();
        h75 = no_diff(curveQuadratic(h75, q71, c72, c73, c74));
        R v76 = sdfWire<R>(q71, h75, 0.008, 0.008 * 0.125, 3u);
        R v77 = f70.apply(v76);
        Frame f78 = rotated(p, float3(0.0, 1.0, 0.0), 261.6);
        float3 q79 = f78.p;
        float3 c80 = float3(0.01, 0.2, 0.0);
        float3 c81 = float3(0.18, 0.36, 0.0);
        float3 c82 = float3(0.36, 0.24, 0.0);
        CurveHit h83 = CurveHit.start();
        h83 = no_diff(curveQuadratic(h83, q79, c80, c81, c82));
        R v84 = sdfWire<R>(q79, h83, 0.008, 0.008 * 0.125, 3u);
        R v85 = f78.apply(v84);
        Frame f86 = rotated(p, float3(0.0, 1.0, 0.0), 294.3);
        float3 q87 = f86.p;
        float3 c88 = float3(0.01, 0.2, 0.0);
        float3 c89 = float3(0.14, 0.408, 0.0);
        float3 c90 = float3(0.28, 0.252, 0.0);
        CurveHit h91 = CurveHit.start();
        h91 = no_diff(curveQuadratic(h91, q87, c88, c89, c90));
        R v92 = sdfWire<R>(q87, h91, 0.008, 0.008 * 0.125, 3u);
        R v93 = f86.apply(v92);
        Frame f94 = rotated(p, float3(0.0, 1.0, 0.0), 327.0);
        float3 q95 = f94.p;
        float3 c96 = float3(0.01, 0.2, 0.0);
        float3 c97 = float3(0.16, 0.36, 0.0);
        float3 c98 = float3(0.32, 0.24, 0.0);
        CurveHit h99 = CurveHit.start();
        h99 = no_diff(curveQuadratic(h99, q95, c96, c97, c98));
        R v100 = sdfWire<R>(q95, h99, 0.008, 0.008 * 0.125, 3u);
        R v101 = f94.apply(v100);
        Frame f102 = rotated(p, float3(0.0, 1.0, 0.0), 15.0);
        float3 q103 = f102.p;
        float3 c104 = float3(0.01, 0.2, 0.0);
        float3 c105 = float3(0.065, 0.52, 0.0);
        float3 c106 = float3(0.13, 0.28, 0.0);
        CurveHit h107 = CurveHit.start();
        h107 = no_diff(curveQuadratic(h107, q103, c104, c105, c106));
        R v108 = sdfWire<R>(q103, h107, 0.008, 0.008 * 0.125, 3u);
        R v109 = f102.apply(v108);
        Frame f110 = rotated(p, float3(0.0, 1.0, 0.0), 66.4);
        float3 q111 = f110.p;
        float3 c112 = float3(0.01, 0.2, 0.0);
        float3 c113 = float3(0.065, 0.52, 0.0);
        float3 c114 = float3(0.13, 0.28, 0.0);
        CurveHit h115 = CurveHit.start();
        h115 = no_diff(curveQuadratic(h115, q111, c112, c113, c114));
        R v116 = sdfWire<R>(q111, h115, 0.008, 0.008 * 0.125, 3u);
        R v117 = f110.apply(v116);
        Frame f118 = rotated(p, float3(0.0, 1.0, 0.0), 117.8);
        float3 q119 = f118.p;
        float3 c120 = float3(0.01, 0.2, 0.0);
        float3 c121 = float3(0.065, 0.52, 0.0);
        float3 c122 = float3(0.13, 0.28, 0.0);
        CurveHit h123 = CurveHit.start();
        h123 = no_diff(curveQuadratic(h123, q119, c120, c121, c122));
        R v124 = sdfWire<R>(q119, h123, 0.008, 0.008 * 0.125, 3u);
        R v125 = f118.apply(v124);
        Frame f126 = rotated(p, float3(0.0, 1.0, 0.0), 169.2);
        float3 q127 = f126.p;
        float3 c128 = float3(0.01, 0.2, 0.0);
        float3 c129 = float3(0.065, 0.52, 0.0);
        float3 c130 = float3(0.13, 0.28, 0.0);
        CurveHit h131 = CurveHit.start();
        h131 = no_diff(curveQuadratic(h131, q127, c128, c129, c130));
        R v132 = sdfWire<R>(q127, h131, 0.008, 0.008 * 0.125, 3u);
        R v133 = f126.apply(v132);
        Frame f134 = rotated(p, float3(0.0, 1.0, 0.0), 220.6);
        float3 q135 = f134.p;
        float3 c136 = float3(0.01, 0.2, 0.0);
        float3 c137 = float3(0.065, 0.52, 0.0);
        float3 c138 = float3(0.13, 0.28, 0.0);
        CurveHit h139 = CurveHit.start();
        h139 = no_diff(curveQuadratic(h139, q135, c136, c137, c138));
        R v140 = sdfWire<R>(q135, h139, 0.008, 0.008 * 0.125, 3u);
        R v141 = f134.apply(v140);
        Frame f142 = rotated(p, float3(0.0, 1.0, 0.0), 272.0);
        float3 q143 = f142.p;
        float3 c144 = float3(0.01, 0.2, 0.0);
        float3 c145 = float3(0.065, 0.52, 0.0);
        float3 c146 = float3(0.13, 0.28, 0.0);
        CurveHit h147 = CurveHit.start();
        h147 = no_diff(curveQuadratic(h147, q143, c144, c145, c146));
        R v148 = sdfWire<R>(q143, h147, 0.008, 0.008 * 0.125, 3u);
        R v149 = f142.apply(v148);
        Frame f150 = rotated(p, float3(0.0, 1.0, 0.0), 323.4);
        float3 q151 = f150.p;
        float3 c152 = float3(0.01, 0.2, 0.0);
        float3 c153 = float3(0.065, 0.52, 0.0);
        float3 c154 = float3(0.13, 0.28, 0.0);
        CurveHit h155 = CurveHit.start();
        h155 = no_diff(curveQuadratic(h155, q151, c152, c153, c154));
        R v156 = sdfWire<R>(q151, h155, 0.008, 0.008 * 0.125, 3u);
        R v157 = f150.apply(v156);
        R v158 = R.opUnion(v21, v29);
        R v159 = R.opUnion(v158, v37);
        R v160 = R.opUnion(v159, v45);
        R v161 = R.opUnion(v160, v53);
        R v162 = R.opUnion(v161, v61);
        R v163 = R.opUnion(v162, v69);
        R v164 = R.opUnion(v163, v77);
        R v165 = R.opUnion(v164, v85);
        R v166 = R.opUnion(v165, v93);
        R v167 = R.opUnion(v166, v101);
        R v168 = R.opUnion(v167, v109);
        R v169 = R.opUnion(v168, v117);
        R v170 = R.opUnion(v169, v125);
        R v171 = R.opUnion(v170, v133);
        R v172 = R.opUnion(v171, v141);
        R v173 = R.opUnion(v172, v149);
        R v174 = R.opUnion(v173, v157);
        R v175 = R.opUnion(v11, v13);
        R v176 = R.opUnion(v175, v174);
        return v176;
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
