// Generated from flower_vase.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glaze" 2 "stem" 3 "petal" 4 "center" (0 unused).
import sdf;

public struct SlimeFlowerVase : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.075, 0.06), 0.0)), float3(float2(0.07, 0.14), 0.0)), float3(float2(0.035, 0.2), 0.0)), float3(float2(0.032, 0.23), 0.0)), float3(float2(0.045, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.075, 0.06), 0.0)), float3(float2(0.07, 0.14), 0.0)), float3(float2(0.035, 0.2), 0.0)), float3(float2(0.032, 0.23), 0.0)), float3(float2(0.045, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        float3 c3 = float3(0.0, 0.18, 0.0);
        float3 c4 = float3(0.0, 0.35, 0.0);
        float3 c5 = float3(0.0, 0.5, 0.0);
        Aabb b6 = Aabb.around(c3, c5, 0.0).join(Aabb.around(c4, c4, 0.0));
        Aabb b7 = b6.grown(float3((0.004 * max(1.0, 0.75))));
        float3 c8 = float3(0.01, 0.18, 0.0);
        float3 c9 = float3(0.06, 0.33, 0.0);
        float3 c10 = float3(0.14, 0.42, 0.03);
        Aabb b11 = Aabb.around(c8, c10, 0.0).join(Aabb.around(c9, c9, 0.0));
        Aabb b12 = b11.grown(float3((0.004 * max(1.0, 0.75))));
        float3 c13 = float3(-0.01, 0.18, 0.0);
        float3 c14 = float3(-0.05, 0.32, 0.02);
        float3 c15 = float3(-0.13, 0.4, 0.05);
        Aabb b16 = Aabb.around(c13, c15, 0.0).join(Aabb.around(c14, c14, 0.0));
        Aabb b17 = b16.grown(float3((0.004 * max(1.0, 0.75))));
        float3 c18 = float3(0.0, 0.18, 0.01);
        float3 c19 = float3(0.02, 0.32, 0.07);
        float3 c20 = float3(0.05, 0.45, 0.12);
        Aabb b21 = Aabb.around(c18, c20, 0.0).join(Aabb.around(c19, c19, 0.0));
        Aabb b22 = b21.grown(float3((0.004 * max(1.0, 0.75))));
        float3 c23 = float3(0.0, 0.18, -0.01);
        float3 c24 = float3(-0.02, 0.33, -0.06);
        float3 c25 = float3(-0.04, 0.46, -0.13);
        Aabb b26 = Aabb.around(c23, c25, 0.0).join(Aabb.around(c24, c24, 0.0));
        Aabb b27 = b26.grown(float3((0.004 * max(1.0, 0.75))));
        Aabb b28 = b7.join(b12);
        Aabb b29 = b28.join(b17);
        Aabb b30 = b29.join(b22);
        Aabb b31 = b30.join(b27);
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b33 = Aabb(min(b32.lo * float3(1.0, 0.25, 0.6), b32.hi * float3(1.0, 0.25, 0.6)), max(b32.lo * float3(1.0, 0.25, 0.6), b32.hi * float3(1.0, 0.25, 0.6)));
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b35 = b34.moved(float3(0.028, 0.0, 0.0));
        Aabb b36 = b35.aroundY();
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b38 = b37.moved(float3(0.0, 0.006, 0.0));
        Aabb b39 = b36.join(b38);
        Aabb b40 = b39.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b41 = b40.moved(float3(0.0, 0.5, 0.0));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b43 = Aabb(min(b42.lo * float3(1.0, 0.25, 0.6), b42.hi * float3(1.0, 0.25, 0.6)), max(b42.lo * float3(1.0, 0.25, 0.6), b42.hi * float3(1.0, 0.25, 0.6)));
        Aabb b44 = b43.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b45 = b44.moved(float3(0.028, 0.0, 0.0));
        Aabb b46 = b45.aroundY();
        Aabb b47 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b48 = b47.moved(float3(0.0, 0.006, 0.0));
        Aabb b49 = b46.join(b48);
        Aabb b50 = b49.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b51 = b50.moved(float3(0.14, 0.42, 0.03));
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b53 = Aabb(min(b52.lo * float3(1.0, 0.25, 0.6), b52.hi * float3(1.0, 0.25, 0.6)), max(b52.lo * float3(1.0, 0.25, 0.6), b52.hi * float3(1.0, 0.25, 0.6)));
        Aabb b54 = b53.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b55 = b54.moved(float3(0.028, 0.0, 0.0));
        Aabb b56 = b55.aroundY();
        Aabb b57 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b58 = b57.moved(float3(0.0, 0.006, 0.0));
        Aabb b59 = b56.join(b58);
        Aabb b60 = b59.turned(rotationAbout(float3(0.0, 0.0, 1.0), 35.0));
        Aabb b61 = b60.moved(float3(-0.13, 0.4, 0.05));
        Aabb b62 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b63 = Aabb(min(b62.lo * float3(1.0, 0.25, 0.6), b62.hi * float3(1.0, 0.25, 0.6)), max(b62.lo * float3(1.0, 0.25, 0.6), b62.hi * float3(1.0, 0.25, 0.6)));
        Aabb b64 = b63.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b65 = b64.moved(float3(0.028, 0.0, 0.0));
        Aabb b66 = b65.aroundY();
        Aabb b67 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b68 = b67.moved(float3(0.0, 0.006, 0.0));
        Aabb b69 = b66.join(b68);
        Aabb b70 = b69.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b71 = b70.moved(float3(0.13, 0.45, 0.0));
        Aabb b72 = b71.turned(rotationAbout(float3(0.0, 1.0, 0.0), -70.0));
        Aabb b73 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b74 = Aabb(min(b73.lo * float3(1.0, 0.25, 0.6), b73.hi * float3(1.0, 0.25, 0.6)), max(b73.lo * float3(1.0, 0.25, 0.6), b73.hi * float3(1.0, 0.25, 0.6)));
        Aabb b75 = b74.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b76 = b75.moved(float3(0.028, 0.0, 0.0));
        Aabb b77 = b76.aroundY();
        Aabb b78 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b79 = b78.moved(float3(0.0, 0.006, 0.0));
        Aabb b80 = b77.join(b79);
        Aabb b81 = b80.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b82 = b81.moved(float3(0.13, 0.46, 0.0));
        Aabb b83 = b82.turned(rotationAbout(float3(0.0, 1.0, 0.0), 110.0));
        Aabb b84 = b2.join(b31);
        Aabb b85 = b84.join(b41);
        Aabb b86 = b85.join(b51);
        Aabb b87 = b86.join(b61);
        Aabb b88 = b87.join(b72);
        Aabb b89 = b88.join(b83);
        return b89;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[8] = { float2(0.0, 0.0), float2(0.05, 0.0), float2(0.075, 0.06), float2(0.07, 0.14), float2(0.035, 0.2), float2(0.032, 0.23), float2(0.045, 0.25), float2(0.0, 0.25) };
        R v2 = sdfPolygon<R, 8>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.16, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.03, 0.1, 0.0, 1u);
        R v6 = R.opSubtract(v3, v5);
        float3 q7 = p;
        float3 c8 = float3(0.0, 0.18, 0.0);
        float3 c9 = float3(0.0, 0.35, 0.0);
        float3 c10 = float3(0.0, 0.5, 0.0);
        CurveHit h11 = CurveHit.start();
        h11 = no_diff(curveQuadratic(h11, q7, c8, c9, c10));
        R v12 = sdfWire<R>(q7, h11, 0.004, 0.004 * 0.75, 2u);
        float3 q13 = p;
        float3 c14 = float3(0.01, 0.18, 0.0);
        float3 c15 = float3(0.06, 0.33, 0.0);
        float3 c16 = float3(0.14, 0.42, 0.03);
        CurveHit h17 = CurveHit.start();
        h17 = no_diff(curveQuadratic(h17, q13, c14, c15, c16));
        R v18 = sdfWire<R>(q13, h17, 0.004, 0.004 * 0.75, 2u);
        float3 q19 = p;
        float3 c20 = float3(-0.01, 0.18, 0.0);
        float3 c21 = float3(-0.05, 0.32, 0.02);
        float3 c22 = float3(-0.13, 0.4, 0.05);
        CurveHit h23 = CurveHit.start();
        h23 = no_diff(curveQuadratic(h23, q19, c20, c21, c22));
        R v24 = sdfWire<R>(q19, h23, 0.004, 0.004 * 0.75, 2u);
        float3 q25 = p;
        float3 c26 = float3(0.0, 0.18, 0.01);
        float3 c27 = float3(0.02, 0.32, 0.07);
        float3 c28 = float3(0.05, 0.45, 0.12);
        CurveHit h29 = CurveHit.start();
        h29 = no_diff(curveQuadratic(h29, q25, c26, c27, c28));
        R v30 = sdfWire<R>(q25, h29, 0.004, 0.004 * 0.75, 2u);
        float3 q31 = p;
        float3 c32 = float3(0.0, 0.18, -0.01);
        float3 c33 = float3(-0.02, 0.33, -0.06);
        float3 c34 = float3(-0.04, 0.46, -0.13);
        CurveHit h35 = CurveHit.start();
        h35 = no_diff(curveQuadratic(h35, q31, c32, c33, c34));
        R v36 = sdfWire<R>(q31, h35, 0.004, 0.004 * 0.75, 2u);
        R v37 = R.opUnion(v12, v18);
        R v38 = R.opUnion(v37, v24);
        R v39 = R.opUnion(v38, v30);
        R v40 = R.opUnion(v39, v36);
        float3 p41 = p - float3(0.0, 0.5, 0.0);
        Frame f42 = rotated(p41, float3(0.0, 0.0, 1.0), 0.0);
        Frame f43 = repeatedPolar(f42.p, 5);
        float3 p44 = f43.p - float3(0.028, 0.0, 0.0);
        Frame f45 = rotated(p44, float3(0.0, 0.0, 1.0), 12.0);
        Frame f46 = scaledUneven(f45.p, float3(1.0, 0.25, 0.6));
        R v47 = sdfSphere<R>(f46.p, 0.026, 3u);
        R v48 = f46.apply(v47);
        R v49 = f45.apply(v48);
        R v50 = f43.apply(v49);
        float3 p51 = f42.p - float3(0.0, 0.006, 0.0);
        R v52 = sdfSphere<R>(p51, 0.011, 4u);
        R v53 = R.opUnion(v50, v52);
        R v54 = f42.apply(v53);
        float3 p55 = p - float3(0.14, 0.42, 0.03);
        Frame f56 = rotated(p55, float3(0.0, 0.0, 1.0), -35.0);
        Frame f57 = repeatedPolar(f56.p, 5);
        float3 p58 = f57.p - float3(0.028, 0.0, 0.0);
        Frame f59 = rotated(p58, float3(0.0, 0.0, 1.0), 12.0);
        Frame f60 = scaledUneven(f59.p, float3(1.0, 0.25, 0.6));
        R v61 = sdfSphere<R>(f60.p, 0.026, 3u);
        R v62 = f60.apply(v61);
        R v63 = f59.apply(v62);
        R v64 = f57.apply(v63);
        float3 p65 = f56.p - float3(0.0, 0.006, 0.0);
        R v66 = sdfSphere<R>(p65, 0.011, 4u);
        R v67 = R.opUnion(v64, v66);
        R v68 = f56.apply(v67);
        float3 p69 = p - float3(-0.13, 0.4, 0.05);
        Frame f70 = rotated(p69, float3(0.0, 0.0, 1.0), 35.0);
        Frame f71 = repeatedPolar(f70.p, 5);
        float3 p72 = f71.p - float3(0.028, 0.0, 0.0);
        Frame f73 = rotated(p72, float3(0.0, 0.0, 1.0), 12.0);
        Frame f74 = scaledUneven(f73.p, float3(1.0, 0.25, 0.6));
        R v75 = sdfSphere<R>(f74.p, 0.026, 3u);
        R v76 = f74.apply(v75);
        R v77 = f73.apply(v76);
        R v78 = f71.apply(v77);
        float3 p79 = f70.p - float3(0.0, 0.006, 0.0);
        R v80 = sdfSphere<R>(p79, 0.011, 4u);
        R v81 = R.opUnion(v78, v80);
        R v82 = f70.apply(v81);
        Frame f83 = rotated(p, float3(0.0, 1.0, 0.0), -70.0);
        float3 p84 = f83.p - float3(0.13, 0.45, 0.0);
        Frame f85 = rotated(p84, float3(0.0, 0.0, 1.0), -30.0);
        Frame f86 = repeatedPolar(f85.p, 5);
        float3 p87 = f86.p - float3(0.028, 0.0, 0.0);
        Frame f88 = rotated(p87, float3(0.0, 0.0, 1.0), 12.0);
        Frame f89 = scaledUneven(f88.p, float3(1.0, 0.25, 0.6));
        R v90 = sdfSphere<R>(f89.p, 0.026, 3u);
        R v91 = f89.apply(v90);
        R v92 = f88.apply(v91);
        R v93 = f86.apply(v92);
        float3 p94 = f85.p - float3(0.0, 0.006, 0.0);
        R v95 = sdfSphere<R>(p94, 0.011, 4u);
        R v96 = R.opUnion(v93, v95);
        R v97 = f85.apply(v96);
        R v98 = f83.apply(v97);
        Frame f99 = rotated(p, float3(0.0, 1.0, 0.0), 110.0);
        float3 p100 = f99.p - float3(0.13, 0.46, 0.0);
        Frame f101 = rotated(p100, float3(0.0, 0.0, 1.0), -30.0);
        Frame f102 = repeatedPolar(f101.p, 5);
        float3 p103 = f102.p - float3(0.028, 0.0, 0.0);
        Frame f104 = rotated(p103, float3(0.0, 0.0, 1.0), 12.0);
        Frame f105 = scaledUneven(f104.p, float3(1.0, 0.25, 0.6));
        R v106 = sdfSphere<R>(f105.p, 0.026, 3u);
        R v107 = f105.apply(v106);
        R v108 = f104.apply(v107);
        R v109 = f102.apply(v108);
        float3 p110 = f101.p - float3(0.0, 0.006, 0.0);
        R v111 = sdfSphere<R>(p110, 0.011, 4u);
        R v112 = R.opUnion(v109, v111);
        R v113 = f101.apply(v112);
        R v114 = f99.apply(v113);
        R v115 = R.opUnion(v6, v40);
        R v116 = R.opUnion(v115, v54);
        R v117 = R.opUnion(v116, v68);
        R v118 = R.opUnion(v117, v82);
        R v119 = R.opUnion(v118, v98);
        R v120 = R.opUnion(v119, v114);
        return v120;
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
