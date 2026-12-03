// Generated from specimens.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "gold" 3 "steel" 4 "clay" 5 "copper" 6 "leaf" 7 "shell" 8 "cheese" (0 unused).
import sdf;

public struct SealSpecimens : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b1 = b0.moved(float3(0.0, 0.1, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.25));
        Aabb b3 = b2.moved(float3(0.0, 0.5, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.moved(float3(-2.5, 0.0, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b7 = b6.moved(float3(0.0, 0.1, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.2 + 0.025, 0.025, 0.2 + 0.025));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.moved(float3(0.0, 0.32, 0.0));
        Aabb b11 = b7.join(b10);
        Aabb b12 = b11.moved(float3(-1.5, 0.0, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b14 = b13.moved(float3(0.0, 0.1, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.08 + 0.02, 0.075 + 0.08 + 0.02, 0.02));
        Aabb b16 = b15.moved(float3(0.0, 0.45, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.08 + 0.02, 0.075 + 0.08 + 0.02, 0.02));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b19 = b18.moved(float3(0.0, 0.67, 0.0));
        Aabb b20 = b16.join(b19);
        Aabb b21 = b14.join(b20);
        Aabb b22 = b21.moved(float3(-0.5, 0.0, 0.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b24 = b23.moved(float3(0.0, 0.1, 0.0));
        Aabb b25 = Aabb(float3(-(0.25 + 0.015)), float3((0.25 + 0.015), min(0.1 + 0.015, (0.25 + 0.015)), (0.25 + 0.015)));
        Aabb b26 = b25.moved(float3(0.0, 0.45, 0.0));
        Aabb b27 = b24.join(b26);
        Aabb b28 = b27.moved(float3(0.5, 0.0, 0.0));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b30 = b29.moved(float3(0.0, 0.1, 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.12 + 0.015, 0.25, 0.12 + 0.015));
        Aabb b32 = b31.moved(float3(0.0, 0.45, 0.0));
        Aabb b33 = b30.join(b32);
        Aabb b34 = b33.moved(float3(1.5, 0.0, 0.0));
        Aabb b35 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b36 = b35.moved(float3(0.0, 0.1, 0.0));
        Aabb b37 = Aabb(float3(-(0.2 + 0.02)), float3((0.2 + 0.02), min(-0.1 + 0.02, (0.2 + 0.02)), (0.2 + 0.02)));
        Aabb b38 = b37.moved(float3(0.0, 0.45, 0.0));
        Aabb b39 = b36.join(b38);
        Aabb b40 = b39.moved(float3(2.5, 0.0, 0.0));
        Aabb b41 = b5.join(b12);
        Aabb b42 = b41.join(b22);
        Aabb b43 = b42.join(b28);
        Aabb b44 = b43.join(b34);
        Aabb b45 = b44.join(b40);
        Aabb b46 = b45.moved(float3(0.0, 0.0, -0.6));
        Aabb b47 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b48 = b47.moved(float3(0.0, 0.1, 0.0));
        Aabb b49 = Aabb.centered(float3(0.0), float3(float2(0.25), 0.0));
        Aabb b50 = Aabb(float3(b49.lo.xy, -0.04), float3(b49.hi.xy, 0.04));
        Aabb b51 = b50.moved(float3(0.0, 0.48, 0.0));
        Aabb b52 = b48.join(b51);
        Aabb b53 = b52.moved(float3(-2.5, 0.0, 0.0));
        Aabb b54 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b55 = b54.moved(float3(0.0, 0.1, 0.0));
        Aabb b56 = Aabb.centered(float3(0.0), float3(float2(0.2, 0.25), 0.0));
        float r57 = max(abs(b56.lo.x + 0.0), abs(b56.hi.x + 0.0));
        Aabb b58 = Aabb(float3(-r57, b56.lo.y, -r57), float3(r57, b56.hi.y, r57));
        Aabb b59 = b58.moved(float3(0.0, 0.45, 0.0));
        Aabb b60 = b55.join(b59);
        Aabb b61 = b60.moved(float3(-1.5, 0.0, 0.0));
        Aabb b62 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b63 = b62.moved(float3(0.0, 0.1, 0.0));
        Aabb b64 = Aabb.centered(float3(0.0), float3(float2(0.27), 0.0));
        Aabb b65 = Aabb(float3(b64.lo.xy, -0.03), float3(b64.hi.xy, 0.03));
        Aabb b66 = b65.moved(float3(0.0, 0.48, 0.0));
        Aabb b67 = b63.join(b66);
        Aabb b68 = b67.moved(float3(-0.5, 0.0, 0.0));
        Aabb b69 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b70 = b69.moved(float3(0.0, 0.1, 0.0));
        Aabb b71 = Aabb.centered(float3(0.0), float3(float2(0.08, 0.25), 0.0));
        Aabb b72 = Aabb(float3(b71.lo.xy, -0.01), float3(b71.hi.xy, 0.01));
        Aabb b73 = b72.turned(rotationAbout(float3(0.0, 0.0, 1.0), 20.0));
        Aabb b74 = b73.moved(float3(0.0, 0.48, 0.0));
        Aabb b75 = b70.join(b74);
        Aabb b76 = b75.moved(float3(0.5, 0.0, 0.0));
        Aabb b77 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b78 = b77.moved(float3(0.0, 0.1, 0.0));
        Aabb b79 = Aabb(float3(-0.15, -0.15, 0.0), float3(0.15, 1.7320508 * (0.15 - 0.09) + 0.09, 0.0));
        float r80 = max(abs(b79.lo.x + 0.0), abs(b79.hi.x + 0.0));
        Aabb b81 = Aabb(float3(-r80, b79.lo.y, -r80), float3(r80, b79.hi.y, r80));
        Aabb b82 = b81.moved(float3(0.0, 0.38, 0.0));
        Aabb b83 = b78.join(b82);
        Aabb b84 = b83.moved(float3(1.5, 0.0, 0.0));
        Aabb b85 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b86 = b85.moved(float3(0.0, 0.1, 0.0));
        Aabb b87 = Aabb.centered(float3(0.0), float3(float2(0.3), 0.0));
        Aabb b88 = Aabb(float3(b87.lo.xy, -0.06), float3(b87.hi.xy, 0.06));
        Aabb b89 = b88.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b90 = b89.moved(float3(0.0, 0.24, 0.0));
        Aabb b91 = b86.join(b90);
        Aabb b92 = b91.moved(float3(2.5, 0.0, 0.0));
        Aabb b93 = b53.join(b61);
        Aabb b94 = b93.join(b68);
        Aabb b95 = b94.join(b76);
        Aabb b96 = b95.join(b84);
        Aabb b97 = b96.join(b92);
        Aabb b98 = b97.moved(float3(0.0, 0.0, 0.6));
        Aabb b99 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b100 = b99.moved(float3(0.0, 0.1, 0.0));
        Aabb b101 = Aabb.centered(float3(0.0), float3(0.2, 0.05, 0.15));
        Aabb b102 = Aabb.centered(float3(0.0), float3(0.05, 0.2, 0.15));
        Aabb b103 = b102.moved(float3(0.0, 0.15, 0.0));
        Aabb b104 = b101.join(b103);
        Aabb b105 = b104.grown(float3(0.08 * 0.5));
        Aabb b106 = b105.moved(float3(0.0, 0.45, 0.0));
        Aabb b107 = b100.join(b106);
        Aabb b108 = b107.moved(float3(-2.5, 0.0, 0.0));
        Aabb b109 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b110 = b109.moved(float3(0.0, 0.1, 0.0));
        Aabb b111 = Aabb.centered(float3(0.0), float3(0.2, 0.2, 0.2));
        Aabb b112 = Aabb.centered(float3(0.0), float3(0.23, 0.15, 0.23));
        Aabb b113 = b112.turned(rotationAbout(float3(0.0, 1.0, 0.0), 45.0));
        Aabb b114 = overlap(b111, b113);
        Aabb b115 = b114.moved(float3(0.0, 0.45, 0.0));
        Aabb b116 = b110.join(b115);
        Aabb b117 = b116.moved(float3(-1.5, 0.0, 0.0));
        Aabb b118 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b119 = b118.moved(float3(0.0, 0.1, 0.0));
        Aabb b120 = Aabb.centered(float3(0.0), float3(0.25, 0.05, 0.25));
        Aabb b121 = b120.moved(float3(0.0, 0.33, 0.0));
        Aabb b122 = b119.join(b121);
        Aabb b123 = b122.moved(float3(-0.5, 0.0, 0.0));
        Aabb b124 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b125 = b124.moved(float3(0.0, 0.1, 0.0));
        Aabb b126 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b127 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b128 = b127.moved(float3(0.12, 0.0, 0.0));
        Aabb b129 = b126.join(b128);
        Aabb b130 = b129.moved(float3(0.0, 0.45, 0.0));
        Aabb b131 = b125.join(b130);
        Aabb b132 = b131.moved(float3(0.5, 0.0, 0.0));
        Aabb b133 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b134 = b133.moved(float3(0.0, 0.1, 0.0));
        Aabb b135 = Aabb.centered(float3(0.0), float3(0.2, 0.2, 0.2));
        Aabb b136 = Aabb.centered(float3(0.0), float3(0.24));
        Aabb b137 = b135.join(b136);
        Aabb b138 = b137.moved(float3(0.0, 0.45, 0.0));
        Aabb b139 = b134.join(b138);
        Aabb b140 = b139.moved(float3(1.5, 0.0, 0.0));
        Aabb b141 = Aabb.centered(float3(0.0), float3(0.35, 0.1, 0.35));
        Aabb b142 = b141.moved(float3(0.0, 0.1, 0.0));
        Aabb b143 = Aabb.centered(float3(0.0), float3(0.2, 0.3, 0.2));
        Aabb b144 = Aabb(float3(b143.lo.x * max(1.0, 0.45), b143.lo.y, b143.lo.z * max(1.0, 0.45)), float3(b143.hi.x * max(1.0, 0.45), b143.hi.y, b143.hi.z * max(1.0, 0.45)));
        Aabb b145 = b144.moved(float3(0.0, 0.5, 0.0));
        Aabb b146 = b142.join(b145);
        Aabb b147 = b146.moved(float3(2.5, 0.0, 0.0));
        Aabb b148 = b108.join(b117);
        Aabb b149 = b148.join(b123);
        Aabb b150 = b149.join(b132);
        Aabb b151 = b150.join(b140);
        Aabb b152 = b151.join(b147);
        Aabb b153 = b152.moved(float3(0.0, 0.0, 1.8));
        Aabb b154 = b46.join(b98);
        Aabb b155 = b154.join(b153);
        return b155;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0, -0.6);
        float3 p1 = p0 - float3(-2.5, 0.0, 0.0);
        float3 p2 = p1 - float3(0.0, 0.1, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p4 = p1 - float3(0.0, 0.5, 0.0);
        R v5 = sdfOctahedron<R>(p4, 0.25, 2u);
        R v6 = R.opUnion(v3, v5);
        float3 p7 = p0 - float3(-1.5, 0.0, 0.0);
        float3 p8 = p7 - float3(0.0, 0.1, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p10 = p7 - float3(0.0, 0.32, 0.0);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        R v12 = sdfCappedTorus<R>(f11.p, 0.2, 0.025, 135.0, 3u);
        R v13 = f11.apply(v12);
        R v14 = R.opUnion(v9, v13);
        float3 p15 = p0 - float3(-0.5, 0.0, 0.0);
        float3 p16 = p15 - float3(0.0, 0.1, 0.0);
        R v17 = sdfBox<R>(p16, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p18 = p15 - float3(0.0, 0.45, 0.0);
        R v19 = sdfLink<R>(p18, 0.08, 0.075, 0.02, 3u);
        float3 p20 = p15 - float3(0.0, 0.67, 0.0);
        Frame f21 = rotated(p20, float3(0.0, 1.0, 0.0), 90.0);
        R v22 = sdfLink<R>(f21.p, 0.08, 0.075, 0.02, 3u);
        R v23 = f21.apply(v22);
        R v24 = R.opUnion(v19, v23);
        R v25 = R.opUnion(v17, v24);
        float3 p26 = p0 - float3(0.5, 0.0, 0.0);
        float3 p27 = p26 - float3(0.0, 0.1, 0.0);
        R v28 = sdfBox<R>(p27, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p29 = p26 - float3(0.0, 0.45, 0.0);
        R v30 = sdfBowl<R>(p29, 0.25, 0.1, 0.015, 4u);
        R v31 = R.opUnion(v28, v30);
        float3 p32 = p0 - float3(1.5, 0.0, 0.0);
        float3 p33 = p32 - float3(0.0, 0.1, 0.0);
        R v34 = sdfBox<R>(p33, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p35 = p32 - float3(0.0, 0.45, 0.0);
        R v36 = sdfHelix<R>(p35, 0.12, 0.08, 0.25, 0.015, 5u);
        R v37 = R.opUnion(v34, v36);
        float3 p38 = p0 - float3(2.5, 0.0, 0.0);
        float3 p39 = p38 - float3(0.0, 0.1, 0.0);
        R v40 = sdfBox<R>(p39, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p41 = p38 - float3(0.0, 0.45, 0.0);
        R v42 = sdfBowl<R>(p41, 0.2, -0.1, 0.02, 4u);
        R v43 = R.opUnion(v40, v42);
        R v44 = R.opUnion(v6, v14);
        R v45 = R.opUnion(v44, v25);
        R v46 = R.opUnion(v45, v31);
        R v47 = R.opUnion(v46, v37);
        R v48 = R.opUnion(v47, v43);
        float3 p49 = p - float3(0.0, 0.0, 0.6);
        float3 p50 = p49 - float3(-2.5, 0.0, 0.0);
        float3 p51 = p50 - float3(0.0, 0.1, 0.0);
        R v52 = sdfBox<R>(p51, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p53 = p50 - float3(0.0, 0.48, 0.0);
        Extrusion e54 = extruded(p53, 0.04);
        R v55 = sdfRegularPolygon<R>(e54.p, 0.25, uint(6), 2u);
        R v56 = e54.apply(v55);
        R v57 = R.opUnion(v52, v56);
        float3 p58 = p49 - float3(-1.5, 0.0, 0.0);
        float3 p59 = p58 - float3(0.0, 0.1, 0.0);
        R v60 = sdfBox<R>(p59, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p61 = p58 - float3(0.0, 0.45, 0.0);
        Frame f62 = revolved(p61, 0.0);
        R v63 = sdfEllipse<R>(f62.p, float2(0.2, 0.25), 4u);
        R v64 = f62.apply(v63);
        R v65 = R.opUnion(v60, v64);
        float3 p66 = p49 - float3(-0.5, 0.0, 0.0);
        float3 p67 = p66 - float3(0.0, 0.1, 0.0);
        R v68 = sdfBox<R>(p67, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p69 = p66 - float3(0.0, 0.48, 0.0);
        Extrusion e70 = extruded(p69, 0.03);
        R v71 = sdfStar<R>(e70.p, 0.27, 0.12, uint(5), 2u);
        R v72 = e70.apply(v71);
        R v73 = R.opUnion(v68, v72);
        float3 p74 = p49 - float3(0.5, 0.0, 0.0);
        float3 p75 = p74 - float3(0.0, 0.1, 0.0);
        R v76 = sdfBox<R>(p75, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p77 = p74 - float3(0.0, 0.48, 0.0);
        Frame f78 = rotated(p77, float3(0.0, 0.0, 1.0), 20.0);
        Extrusion e79 = extruded(f78.p, 0.01);
        R v80 = sdfLens<R>(e79.p, 0.08, 0.25, 6u);
        R v81 = e79.apply(v80);
        R v82 = f78.apply(v81);
        R v83 = R.opUnion(v76, v82);
        float3 p84 = p49 - float3(1.5, 0.0, 0.0);
        float3 p85 = p84 - float3(0.0, 0.1, 0.0);
        R v86 = sdfBox<R>(p85, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p87 = p84 - float3(0.0, 0.38, 0.0);
        Frame f88 = revolved(p87, 0.0);
        R v89 = sdfEgg<R>(f88.p, 0.15, 0.09, 7u);
        R v90 = f88.apply(v89);
        R v91 = R.opUnion(v86, v90);
        float3 p92 = p49 - float3(2.5, 0.0, 0.0);
        float3 p93 = p92 - float3(0.0, 0.1, 0.0);
        R v94 = sdfBox<R>(p93, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p95 = p92 - float3(0.0, 0.24, 0.0);
        Frame f96 = rotated(p95, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e97 = extruded(f96.p, 0.06);
        R v98 = sdfPie<R>(e97.p, 0.3, 60.0, 8u);
        R v99 = e97.apply(v98);
        R v100 = f96.apply(v99);
        R v101 = R.opUnion(v94, v100);
        R v102 = R.opUnion(v57, v65);
        R v103 = R.opUnion(v102, v73);
        R v104 = R.opUnion(v103, v83);
        R v105 = R.opUnion(v104, v91);
        R v106 = R.opUnion(v105, v101);
        float3 p107 = p - float3(0.0, 0.0, 1.8);
        float3 p108 = p107 - float3(-2.5, 0.0, 0.0);
        float3 p109 = p108 - float3(0.0, 0.1, 0.0);
        R v110 = sdfBox<R>(p109, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p111 = p108 - float3(0.0, 0.45, 0.0);
        R v112 = sdfBox<R>(p111, float3(0.2, 0.05, 0.15), 0.0, 3u);
        float3 p113 = p111 - float3(0.0, 0.15, 0.0);
        R v114 = sdfBox<R>(p113, float3(0.05, 0.2, 0.15), 0.0, 3u);
        R v115 = chamferUnion<R>(v112, v114, 0.08);
        R v116 = R.opUnion(v110, v115);
        float3 p117 = p107 - float3(-1.5, 0.0, 0.0);
        float3 p118 = p117 - float3(0.0, 0.1, 0.0);
        R v119 = sdfBox<R>(p118, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p120 = p117 - float3(0.0, 0.45, 0.0);
        R v121 = sdfBox<R>(p120, float3(0.2, 0.2, 0.2), 0.0, 2u);
        Frame f122 = rotated(p120, float3(0.0, 1.0, 0.0), 45.0);
        R v123 = sdfBox<R>(f122.p, float3(0.23, 0.15, 0.23), 0.0, 2u);
        R v124 = f122.apply(v123);
        R v125 = chamferIntersect<R>(v121, v124, 0.05);
        R v126 = R.opUnion(v119, v125);
        float3 p127 = p107 - float3(-0.5, 0.0, 0.0);
        float3 p128 = p127 - float3(0.0, 0.1, 0.0);
        R v129 = sdfBox<R>(p128, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p130 = p127 - float3(0.0, 0.33, 0.0);
        R v131 = sdfBox<R>(p130, float3(0.25, 0.05, 0.25), 0.0, 1u);
        R v132 = sdfCylinder<R>(p130, 0.08, 0.15, 0.0, 1u);
        R v133 = chamferSubtract<R>(v131, v132, 0.06);
        R v134 = R.opUnion(v129, v133);
        float3 p135 = p107 - float3(0.5, 0.0, 0.0);
        float3 p136 = p135 - float3(0.0, 0.1, 0.0);
        R v137 = sdfBox<R>(p136, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p138 = p135 - float3(0.0, 0.45, 0.0);
        R v139 = sdfSphere<R>(p138, 0.2, 5u);
        float3 p140 = p138 - float3(0.12, 0.0, 0.0);
        R v141 = sdfSphere<R>(p140, 0.2, 5u);
        R v142 = exclusiveUnion<R>(v139, v141);
        R v143 = R.opUnion(v137, v142);
        float3 p144 = p107 - float3(1.5, 0.0, 0.0);
        float3 p145 = p144 - float3(0.0, 0.1, 0.0);
        R v146 = sdfBox<R>(p145, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p147 = p144 - float3(0.0, 0.45, 0.0);
        R v148 = sdfBox<R>(p147, float3(0.2, 0.2, 0.2), 0.0, 4u);
        R v149 = sdfSphere<R>(p147, 0.24, 7u);
        R v150 = morph<R>(v148, v149, 0.5);
        R v151 = R.opUnion(v146, v150);
        float3 p152 = p107 - float3(2.5, 0.0, 0.0);
        float3 p153 = p152 - float3(0.0, 0.1, 0.0);
        R v154 = sdfBox<R>(p153, float3(0.35, 0.1, 0.35), 0.02, 1u);
        float3 p155 = p152 - float3(0.0, 0.5, 0.0);
        Aabb b156 = Aabb.centered(float3(0.0), float3(0.2, 0.3, 0.2));
        Frame f157 = tapered(p155, 1.0, 0.45, 0.3, no_diff(taperFactor(1.0, 0.45, 0.3, length(max(abs(b156.lo.xz), abs(b156.hi.xz))))));
        R v158 = sdfCylinder<R>(f157.p, 0.2, 0.3, 0.0, 4u);
        R v159 = f157.apply(v158);
        R v160 = R.opUnion(v154, v159);
        R v161 = R.opUnion(v116, v126);
        R v162 = R.opUnion(v161, v134);
        R v163 = R.opUnion(v162, v143);
        R v164 = R.opUnion(v163, v151);
        R v165 = R.opUnion(v164, v160);
        R v166 = R.opUnion(v48, v106);
        R v167 = R.opUnion(v166, v165);
        return v167;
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
