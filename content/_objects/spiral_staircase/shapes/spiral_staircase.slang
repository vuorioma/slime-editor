// Generated from spiral_staircase.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "iron" (0 unused).
import sdf;

public struct SlimeSpiralStaircase : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06, 1.55, 0.06));
        Aabb b1 = b0.moved(float3(0.0, 1.55, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.015), float3(b2.hi.xy, 0.015));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b5 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b6 = b4.join(b5);
        Aabb b7 = b6.moved(float3(0.0, 0.18, 0.0));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b10 = Aabb(float3(b9.lo.xy, -0.015), float3(b9.hi.xy, 0.015));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b12 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b13 = b11.join(b12);
        Aabb b14 = b13.moved(float3(0.0, 0.36, 0.0));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 1.0, 0.0), 22.5));
        Aabb b16 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b17 = Aabb(float3(b16.lo.xy, -0.015), float3(b16.hi.xy, 0.015));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b19 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b20 = b18.join(b19);
        Aabb b21 = b20.moved(float3(0.0, 0.54, 0.0));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 45.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b24 = Aabb(float3(b23.lo.xy, -0.015), float3(b23.hi.xy, 0.015));
        Aabb b25 = b24.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b26 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b27 = b25.join(b26);
        Aabb b28 = b27.moved(float3(0.0, 0.72, 0.0));
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 1.0, 0.0), 67.5));
        Aabb b30 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b31 = Aabb(float3(b30.lo.xy, -0.015), float3(b30.hi.xy, 0.015));
        Aabb b32 = b31.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b33 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b34 = b32.join(b33);
        Aabb b35 = b34.moved(float3(0.0, 0.9, 0.0));
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b37 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b38 = Aabb(float3(b37.lo.xy, -0.015), float3(b37.hi.xy, 0.015));
        Aabb b39 = b38.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b40 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b41 = b39.join(b40);
        Aabb b42 = b41.moved(float3(0.0, 1.08, 0.0));
        Aabb b43 = b42.turned(rotationAbout(float3(0.0, 1.0, 0.0), 112.5));
        Aabb b44 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b45 = Aabb(float3(b44.lo.xy, -0.015), float3(b44.hi.xy, 0.015));
        Aabb b46 = b45.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b47 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b48 = b46.join(b47);
        Aabb b49 = b48.moved(float3(0.0, 1.26, 0.0));
        Aabb b50 = b49.turned(rotationAbout(float3(0.0, 1.0, 0.0), 135.0));
        Aabb b51 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b52 = Aabb(float3(b51.lo.xy, -0.015), float3(b51.hi.xy, 0.015));
        Aabb b53 = b52.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b54 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b55 = b53.join(b54);
        Aabb b56 = b55.moved(float3(0.0, 1.44, 0.0));
        Aabb b57 = b56.turned(rotationAbout(float3(0.0, 1.0, 0.0), 157.5));
        Aabb b58 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b59 = Aabb(float3(b58.lo.xy, -0.015), float3(b58.hi.xy, 0.015));
        Aabb b60 = b59.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b61 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b62 = b60.join(b61);
        Aabb b63 = b62.moved(float3(0.0, 1.62, 0.0));
        Aabb b64 = b63.turned(rotationAbout(float3(0.0, 1.0, 0.0), 180.0));
        Aabb b65 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b66 = Aabb(float3(b65.lo.xy, -0.015), float3(b65.hi.xy, 0.015));
        Aabb b67 = b66.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b68 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b69 = b67.join(b68);
        Aabb b70 = b69.moved(float3(0.0, 1.8, 0.0));
        Aabb b71 = b70.turned(rotationAbout(float3(0.0, 1.0, 0.0), 202.5));
        Aabb b72 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b73 = Aabb(float3(b72.lo.xy, -0.015), float3(b72.hi.xy, 0.015));
        Aabb b74 = b73.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b75 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b76 = b74.join(b75);
        Aabb b77 = b76.moved(float3(0.0, 1.98, 0.0));
        Aabb b78 = b77.turned(rotationAbout(float3(0.0, 1.0, 0.0), 225.0));
        Aabb b79 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b80 = Aabb(float3(b79.lo.xy, -0.015), float3(b79.hi.xy, 0.015));
        Aabb b81 = b80.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b82 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b83 = b81.join(b82);
        Aabb b84 = b83.moved(float3(0.0, 2.16, 0.0));
        Aabb b85 = b84.turned(rotationAbout(float3(0.0, 1.0, 0.0), 247.5));
        Aabb b86 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b87 = Aabb(float3(b86.lo.xy, -0.015), float3(b86.hi.xy, 0.015));
        Aabb b88 = b87.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b89 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b90 = b88.join(b89);
        Aabb b91 = b90.moved(float3(0.0, 2.34, 0.0));
        Aabb b92 = b91.turned(rotationAbout(float3(0.0, 1.0, 0.0), 270.0));
        Aabb b93 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b94 = Aabb(float3(b93.lo.xy, -0.015), float3(b93.hi.xy, 0.015));
        Aabb b95 = b94.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b96 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b97 = b95.join(b96);
        Aabb b98 = b97.moved(float3(0.0, 2.52, 0.0));
        Aabb b99 = b98.turned(rotationAbout(float3(0.0, 1.0, 0.0), 292.5));
        Aabb b100 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b101 = Aabb(float3(b100.lo.xy, -0.015), float3(b100.hi.xy, 0.015));
        Aabb b102 = b101.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b103 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b104 = b102.join(b103);
        Aabb b105 = b104.moved(float3(0.0, 2.7, 0.0));
        Aabb b106 = b105.turned(rotationAbout(float3(0.0, 1.0, 0.0), 315.0));
        Aabb b107 = Aabb.centered(float3(0.0), float3(float2(0.8), 0.0));
        Aabb b108 = Aabb(float3(b107.lo.xy, -0.015), float3(b107.hi.xy, 0.015));
        Aabb b109 = b108.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b110 = Aabb.around(float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012);
        Aabb b111 = b109.join(b110);
        Aabb b112 = b111.moved(float3(0.0, 2.88, 0.0));
        Aabb b113 = b112.turned(rotationAbout(float3(0.0, 1.0, 0.0), 337.5));
        Aabb b114 = Aabb.centered(float3(0.0), float3(0.74 + 0.02, 1.44, 0.74 + 0.02));
        Aabb b115 = b114.turned(rotationAbout(float3(0.0, 1.0, 0.0), -78.0));
        Aabb b116 = b115.moved(float3(0.0, 1.9, 0.0));
        Aabb b117 = Aabb.centered(float3(0.0), float3(0.5, 0.02, 0.4));
        Aabb b118 = b117.moved(float3(0.0, 3.06, -0.4));
        Aabb b119 = b1.join(b8);
        Aabb b120 = b119.join(b15);
        Aabb b121 = b120.join(b22);
        Aabb b122 = b121.join(b29);
        Aabb b123 = b122.join(b36);
        Aabb b124 = b123.join(b43);
        Aabb b125 = b124.join(b50);
        Aabb b126 = b125.join(b57);
        Aabb b127 = b126.join(b64);
        Aabb b128 = b127.join(b71);
        Aabb b129 = b128.join(b78);
        Aabb b130 = b129.join(b85);
        Aabb b131 = b130.join(b92);
        Aabb b132 = b131.join(b99);
        Aabb b133 = b132.join(b106);
        Aabb b134 = b133.join(b113);
        Aabb b135 = b134.join(b116);
        Aabb b136 = b135.join(b118);
        return b136;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.55, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.06, 1.55, 0.0, 1u);
        Frame f2 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        float3 p3 = f2.p - float3(0.0, 0.18, 0.0);
        Frame f4 = rotated(p3, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e5 = extruded(f4.p, 0.015);
        R v6 = sdfPie<R>(e5.p, 0.8, 24.0, 1u);
        R v7 = e5.apply(v6);
        R v8 = f4.apply(v7);
        R v9 = sdfCylinder<R>(p3, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v10 = R.opUnion(v8, v9);
        R v11 = f2.apply(v10);
        Frame f12 = rotated(p, float3(0.0, 1.0, 0.0), 22.5);
        float3 p13 = f12.p - float3(0.0, 0.36, 0.0);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e15 = extruded(f14.p, 0.015);
        R v16 = sdfPie<R>(e15.p, 0.8, 24.0, 1u);
        R v17 = e15.apply(v16);
        R v18 = f14.apply(v17);
        R v19 = sdfCylinder<R>(p13, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v20 = R.opUnion(v18, v19);
        R v21 = f12.apply(v20);
        Frame f22 = rotated(p, float3(0.0, 1.0, 0.0), 45.0);
        float3 p23 = f22.p - float3(0.0, 0.54, 0.0);
        Frame f24 = rotated(p23, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e25 = extruded(f24.p, 0.015);
        R v26 = sdfPie<R>(e25.p, 0.8, 24.0, 1u);
        R v27 = e25.apply(v26);
        R v28 = f24.apply(v27);
        R v29 = sdfCylinder<R>(p23, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v30 = R.opUnion(v28, v29);
        R v31 = f22.apply(v30);
        Frame f32 = rotated(p, float3(0.0, 1.0, 0.0), 67.5);
        float3 p33 = f32.p - float3(0.0, 0.72, 0.0);
        Frame f34 = rotated(p33, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e35 = extruded(f34.p, 0.015);
        R v36 = sdfPie<R>(e35.p, 0.8, 24.0, 1u);
        R v37 = e35.apply(v36);
        R v38 = f34.apply(v37);
        R v39 = sdfCylinder<R>(p33, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v40 = R.opUnion(v38, v39);
        R v41 = f32.apply(v40);
        Frame f42 = rotated(p, float3(0.0, 1.0, 0.0), 90.0);
        float3 p43 = f42.p - float3(0.0, 0.9, 0.0);
        Frame f44 = rotated(p43, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e45 = extruded(f44.p, 0.015);
        R v46 = sdfPie<R>(e45.p, 0.8, 24.0, 1u);
        R v47 = e45.apply(v46);
        R v48 = f44.apply(v47);
        R v49 = sdfCylinder<R>(p43, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v50 = R.opUnion(v48, v49);
        R v51 = f42.apply(v50);
        Frame f52 = rotated(p, float3(0.0, 1.0, 0.0), 112.5);
        float3 p53 = f52.p - float3(0.0, 1.08, 0.0);
        Frame f54 = rotated(p53, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e55 = extruded(f54.p, 0.015);
        R v56 = sdfPie<R>(e55.p, 0.8, 24.0, 1u);
        R v57 = e55.apply(v56);
        R v58 = f54.apply(v57);
        R v59 = sdfCylinder<R>(p53, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v60 = R.opUnion(v58, v59);
        R v61 = f52.apply(v60);
        Frame f62 = rotated(p, float3(0.0, 1.0, 0.0), 135.0);
        float3 p63 = f62.p - float3(0.0, 1.26, 0.0);
        Frame f64 = rotated(p63, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e65 = extruded(f64.p, 0.015);
        R v66 = sdfPie<R>(e65.p, 0.8, 24.0, 1u);
        R v67 = e65.apply(v66);
        R v68 = f64.apply(v67);
        R v69 = sdfCylinder<R>(p63, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v70 = R.opUnion(v68, v69);
        R v71 = f62.apply(v70);
        Frame f72 = rotated(p, float3(0.0, 1.0, 0.0), 157.5);
        float3 p73 = f72.p - float3(0.0, 1.44, 0.0);
        Frame f74 = rotated(p73, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e75 = extruded(f74.p, 0.015);
        R v76 = sdfPie<R>(e75.p, 0.8, 24.0, 1u);
        R v77 = e75.apply(v76);
        R v78 = f74.apply(v77);
        R v79 = sdfCylinder<R>(p73, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v80 = R.opUnion(v78, v79);
        R v81 = f72.apply(v80);
        Frame f82 = rotated(p, float3(0.0, 1.0, 0.0), 180.0);
        float3 p83 = f82.p - float3(0.0, 1.62, 0.0);
        Frame f84 = rotated(p83, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e85 = extruded(f84.p, 0.015);
        R v86 = sdfPie<R>(e85.p, 0.8, 24.0, 1u);
        R v87 = e85.apply(v86);
        R v88 = f84.apply(v87);
        R v89 = sdfCylinder<R>(p83, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v90 = R.opUnion(v88, v89);
        R v91 = f82.apply(v90);
        Frame f92 = rotated(p, float3(0.0, 1.0, 0.0), 202.5);
        float3 p93 = f92.p - float3(0.0, 1.8, 0.0);
        Frame f94 = rotated(p93, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e95 = extruded(f94.p, 0.015);
        R v96 = sdfPie<R>(e95.p, 0.8, 24.0, 1u);
        R v97 = e95.apply(v96);
        R v98 = f94.apply(v97);
        R v99 = sdfCylinder<R>(p93, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v100 = R.opUnion(v98, v99);
        R v101 = f92.apply(v100);
        Frame f102 = rotated(p, float3(0.0, 1.0, 0.0), 225.0);
        float3 p103 = f102.p - float3(0.0, 1.98, 0.0);
        Frame f104 = rotated(p103, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e105 = extruded(f104.p, 0.015);
        R v106 = sdfPie<R>(e105.p, 0.8, 24.0, 1u);
        R v107 = e105.apply(v106);
        R v108 = f104.apply(v107);
        R v109 = sdfCylinder<R>(p103, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v110 = R.opUnion(v108, v109);
        R v111 = f102.apply(v110);
        Frame f112 = rotated(p, float3(0.0, 1.0, 0.0), 247.5);
        float3 p113 = f112.p - float3(0.0, 2.16, 0.0);
        Frame f114 = rotated(p113, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e115 = extruded(f114.p, 0.015);
        R v116 = sdfPie<R>(e115.p, 0.8, 24.0, 1u);
        R v117 = e115.apply(v116);
        R v118 = f114.apply(v117);
        R v119 = sdfCylinder<R>(p113, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v120 = R.opUnion(v118, v119);
        R v121 = f112.apply(v120);
        Frame f122 = rotated(p, float3(0.0, 1.0, 0.0), 270.0);
        float3 p123 = f122.p - float3(0.0, 2.34, 0.0);
        Frame f124 = rotated(p123, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e125 = extruded(f124.p, 0.015);
        R v126 = sdfPie<R>(e125.p, 0.8, 24.0, 1u);
        R v127 = e125.apply(v126);
        R v128 = f124.apply(v127);
        R v129 = sdfCylinder<R>(p123, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v130 = R.opUnion(v128, v129);
        R v131 = f122.apply(v130);
        Frame f132 = rotated(p, float3(0.0, 1.0, 0.0), 292.5);
        float3 p133 = f132.p - float3(0.0, 2.52, 0.0);
        Frame f134 = rotated(p133, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e135 = extruded(f134.p, 0.015);
        R v136 = sdfPie<R>(e135.p, 0.8, 24.0, 1u);
        R v137 = e135.apply(v136);
        R v138 = f134.apply(v137);
        R v139 = sdfCylinder<R>(p133, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v140 = R.opUnion(v138, v139);
        R v141 = f132.apply(v140);
        Frame f142 = rotated(p, float3(0.0, 1.0, 0.0), 315.0);
        float3 p143 = f142.p - float3(0.0, 2.7, 0.0);
        Frame f144 = rotated(p143, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e145 = extruded(f144.p, 0.015);
        R v146 = sdfPie<R>(e145.p, 0.8, 24.0, 1u);
        R v147 = e145.apply(v146);
        R v148 = f144.apply(v147);
        R v149 = sdfCylinder<R>(p143, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v150 = R.opUnion(v148, v149);
        R v151 = f142.apply(v150);
        Frame f152 = rotated(p, float3(0.0, 1.0, 0.0), 337.5);
        float3 p153 = f152.p - float3(0.0, 2.88, 0.0);
        Frame f154 = rotated(p153, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e155 = extruded(f154.p, 0.015);
        R v156 = sdfPie<R>(e155.p, 0.8, 24.0, 1u);
        R v157 = e155.apply(v156);
        R v158 = f154.apply(v157);
        R v159 = sdfCylinder<R>(p153, float3(0.74, 0.0, 0.0), float3(0.74, 0.9, 0.0), 0.012, 0.0, 1u);
        R v160 = R.opUnion(v158, v159);
        R v161 = f152.apply(v160);
        float3 p162 = p - float3(0.0, 1.9, 0.0);
        Frame f163 = rotated(p162, float3(0.0, 1.0, 0.0), -78.0);
        R v164 = sdfHelix<R>(f163.p, 0.74, 2.88, 1.44, 0.02, 1u);
        R v165 = f163.apply(v164);
        float3 p166 = p - float3(0.0, 3.06, -0.4);
        R v167 = sdfBox<R>(p166, float3(0.5, 0.02, 0.4), 0.01, 1u);
        R v168 = R.opUnion(v1, v11);
        R v169 = R.opUnion(v168, v21);
        R v170 = R.opUnion(v169, v31);
        R v171 = R.opUnion(v170, v41);
        R v172 = R.opUnion(v171, v51);
        R v173 = R.opUnion(v172, v61);
        R v174 = R.opUnion(v173, v71);
        R v175 = R.opUnion(v174, v81);
        R v176 = R.opUnion(v175, v91);
        R v177 = R.opUnion(v176, v101);
        R v178 = R.opUnion(v177, v111);
        R v179 = R.opUnion(v178, v121);
        R v180 = R.opUnion(v179, v131);
        R v181 = R.opUnion(v180, v141);
        R v182 = R.opUnion(v181, v151);
        R v183 = R.opUnion(v182, v161);
        R v184 = R.opUnion(v183, v165);
        R v185 = R.opUnion(v184, v167);
        return v185;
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
