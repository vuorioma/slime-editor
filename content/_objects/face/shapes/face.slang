// Generated from face.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "skin" 2 "sclera" 3 "iris" 4 "pupil" 5 "lip" 6 "hair".
import sdf;

public struct SlimeFace : IShape {
    public struct Params {
        public float brow_furrow;
        public float smile;
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.056, 0.075, 0.056));
        Aabb b1 = b0.moved(-((b0.lo + b0.hi) * 0.5 + float3(0.0, -1.0, 0.0) * (b0.hi - b0.lo) * 0.5));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.078, 0.096, 0.092));
        Aabb b3 = b2.moved(float3(0.0, 0.255, 0.005));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.062, 0.052, 0.068));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 16.0));
        Aabb b6 = b5.moved(float3(0.0, 0.195, 0.032));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b8 = b7.moved(float3(0.0, 0.162, 0.078));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.056, 0.011, 0.018));
        Aabb b10 = b9.moved(float3(0.0, 0.258, 0.082));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.022, 0.016, 0.028));
        Aabb b12 = b11.moved(float3(0.048, 0.222, 0.066));
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = b1.join(b3);
        Aabb b15 = b14.join(b6);
        Aabb b16 = b15.join(b8);
        Aabb b17 = b16.join(b10);
        Aabb b18 = b17.join(b13);
        Aabb b19 = b18.grown(float3(0.018 * 0.25));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.0125));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.0052, 0.0015, 0.0052));
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b23 = b22.moved(float3(0.0, 0.0, 0.0105));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.0022, 0.001, 0.0022));
        Aabb b25 = b24.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b26 = b25.moved(float3(0.0, 0.0, 0.0118));
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.0145, 0.0042, 0.0085));
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 0.0, 1.0), (-12 * prm.brow_furrow)));
        Aabb b29 = b28.moved(float3(0.0, 0.0055, 0.009));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.0135, 0.0032, 0.0075));
        Aabb b31 = b30.moved(float3(0.0, -0.0065, 0.0085));
        Aabb b32 = b20.join(b23);
        Aabb b33 = b32.join(b26);
        Aabb b34 = b33.join(b29);
        Aabb b35 = b34.join(b31);
        Aabb b36 = b35.moved(float3(0.033, 0.238, 0.078));
        Aabb b37 = b36.mirrored(true, false, false);
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.009, 0.022, 0.009));
        Aabb b39 = b38.turned(rotationAbout(float3(1.0, 0.0, 0.0), -24.0));
        Aabb b40 = b39.moved(float3(0.0, 0.242, 0.088));
        Aabb b41 = Aabb.centered(float3(0.0), float3(0.013));
        Aabb b42 = b41.moved(float3(0.0, 0.222, 0.103));
        Aabb b43 = Aabb.centered(float3(0.0), float3(0.009, 0.008, 0.012));
        Aabb b44 = b43.moved(float3(0.014, 0.217, 0.092));
        Aabb b45 = b44.mirrored(true, false, false);
        Aabb b46 = b40.join(b42);
        Aabb b47 = b46.join(b45);
        Aabb b48 = b47.grown(float3(0.008 * 0.25));
        Aabb b49 = Aabb.centered(float3(0.0), float3(0.014, 0.0055, 0.008));
        Aabb b50 = b49.moved(float3(0.0, 0.186, 0.091));
        Aabb b51 = Aabb.centered(float3(0.0), float3(0.013, 0.0048, 0.0075));
        Aabb b52 = b51.turned(rotationAbout(float3(0.0, 0.0, 1.0), (prm.smile * 25)));
        Aabb b53 = b52.moved(float3(0.015, (0.185 + (prm.smile * 0.006)), 0.088));
        Aabb b54 = b53.mirrored(true, false, false);
        Aabb b55 = b50.join(b54);
        Aabb b56 = b55.grown(float3(0.004 * 0.25));
        Aabb b57 = Aabb.centered(float3(0.0), float3(0.022, 0.0072, 0.009));
        Aabb b58 = b57.moved(float3(0.0, 0.175, 0.09));
        Aabb b59 = b56.join(b58);
        float3 c60 = float3(float2(0.0, 0.026), 0.0);
        float3 c61 = float3(float2(0.018, 0.028), 0.0);
        float3 c62 = float3(float2(0.022, 0.0), 0.0);
        float3 c63 = float3(float2(0.016, -0.028), 0.0);
        float3 c64 = float3(float2(0.0, -0.026), 0.0);
        Aabb b65 = Aabb.around(c60, c62, 0.0).join(Aabb.around(c61, c61, 0.0)).join(Aabb.around(c62, c64, 0.0).join(Aabb.around(c63, c63, 0.0)));
        Aabb b66 = b65.grown(float3((0.0045 * max(1.0, 0.65)), (0.0045 * max(1.0, 0.65)), 0.0));
        Aabb b67 = Aabb(float3(b66.lo.xy, -0.006), float3(b66.hi.xy, 0.006));
        Aabb b68 = b67.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        Aabb b69 = Aabb.centered(float3(0.0), float3(0.007, 0.017, 0.011));
        Aabb b70 = b69.moved(float3(-0.002, 0.0, 0.0));
        Aabb b71 = b68.join(b70);
        Aabb b72 = b71.moved(float3(0.079, 0.234, 0.002));
        Aabb b73 = b72.mirrored(true, false, false);
        Aabb b74 = Aabb.centered(float3(0.0), float3(0.083, 0.101, 0.097));
        Aabb b75 = b74.moved(float3(0.0, 0.265, -0.004));
        Aabb b76 = Aabb.centered(float3(0.0), float3(0.074, 0.086, 0.062));
        Aabb b77 = b76.moved(float3(0.0, 0.235, -0.055));
        Aabb b78 = b75.join(b77);
        Aabb b79 = b78.grown(float3(0.015 * 0.25));
        Aabb b80 = b19.join(b37);
        Aabb b81 = b80.join(b48);
        Aabb b82 = b81.join(b59);
        Aabb b83 = b82.join(b73);
        Aabb b84 = b83.join(b79);
        return b84;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.056, 0.075, 0.056));
        float3 p1 = p + (b0.lo + b0.hi) * 0.5 + float3(0.0, -1.0, 0.0) * (b0.hi - b0.lo) * 0.5;
        R v2 = sdfCylinder<R>(p1, 0.056, 0.075, 0.012, 1u);
        float3 p3 = p - float3(0.0, 0.255, 0.005);
        R v4 = sdfEllipsoid<R>(p3, float3(0.078, 0.096, 0.092), 1u);
        float3 p5 = p - float3(0.0, 0.195, 0.032);
        Frame f6 = rotated(p5, float3(1.0, 0.0, 0.0), 16.0);
        R v7 = sdfEllipsoid<R>(f6.p, float3(0.062, 0.052, 0.068), 1u);
        R v8 = f6.apply(v7);
        float3 p9 = p - float3(0.0, 0.162, 0.078);
        R v10 = sdfSphere<R>(p9, 0.022, 1u);
        float3 p11 = p - float3(0.0, 0.258, 0.082);
        R v12 = sdfEllipsoid<R>(p11, float3(0.056, 0.011, 0.018), 1u);
        Frame f13 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p14 = f13.p - float3(0.048, 0.222, 0.066);
        R v15 = sdfEllipsoid<R>(p14, float3(0.022, 0.016, 0.028), 1u);
        R v16 = f13.apply(v15);
        R v17 = R.opSmoothUnion(v2, v4, 0.018);
        R v18 = R.opSmoothUnion(v17, v8, 0.018);
        R v19 = R.opSmoothUnion(v18, v10, 0.018);
        R v20 = R.opSmoothUnion(v19, v12, 0.018);
        R v21 = R.opSmoothUnion(v20, v16, 0.018);
        Frame f22 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p23 = f22.p - float3(0.033, 0.238, 0.078);
        R v24 = sdfSphere<R>(p23, 0.0125, 2u);
        float3 p25 = p23 - float3(0.0, 0.0, 0.0105);
        Frame f26 = rotated(p25, float3(1.0, 0.0, 0.0), 90.0);
        R v27 = sdfCylinder<R>(f26.p, 0.0052, 0.0015, 0.001, 3u);
        R v28 = f26.apply(v27);
        float3 p29 = p23 - float3(0.0, 0.0, 0.0118);
        Frame f30 = rotated(p29, float3(1.0, 0.0, 0.0), 90.0);
        R v31 = sdfCylinder<R>(f30.p, 0.0022, 0.001, 0.0, 4u);
        R v32 = f30.apply(v31);
        float3 p33 = p23 - float3(0.0, 0.0055, 0.009);
        Frame f34 = rotated(p33, float3(0.0, 0.0, 1.0), (-12 * prm.brow_furrow));
        R v35 = sdfEllipsoid<R>(f34.p, float3(0.0145, 0.0042, 0.0085), 1u);
        R v36 = f34.apply(v35);
        float3 p37 = p23 - float3(0.0, -0.0065, 0.0085);
        R v38 = sdfEllipsoid<R>(p37, float3(0.0135, 0.0032, 0.0075), 1u);
        R v39 = R.opUnion(v24, v28);
        R v40 = R.opUnion(v39, v32);
        R v41 = R.opUnion(v40, v36);
        R v42 = R.opUnion(v41, v38);
        R v43 = f22.apply(v42);
        float3 p44 = p - float3(0.0, 0.242, 0.088);
        Frame f45 = rotated(p44, float3(1.0, 0.0, 0.0), -24.0);
        R v46 = sdfBox<R>(f45.p, float3(0.009, 0.022, 0.009), 0.007, 0u);
        R v47 = f45.apply(v46);
        float3 p48 = p - float3(0.0, 0.222, 0.103);
        R v49 = sdfSphere<R>(p48, 0.013, 0u);
        Frame f50 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p51 = f50.p - float3(0.014, 0.217, 0.092);
        R v52 = sdfEllipsoid<R>(p51, float3(0.009, 0.008, 0.012), 0u);
        R v53 = f50.apply(v52);
        R v54 = R.opSmoothUnion(v47, v49, 0.008);
        R v55 = R.opSmoothUnion(v54, v53, 0.008);
        float3 p56 = p - float3(0.0, 0.186, 0.091);
        R v57 = sdfEllipsoid<R>(p56, float3(0.014, 0.0055, 0.008), 5u);
        Frame f58 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p59 = f58.p - no_diff(float3(0.015, (0.185 + (prm.smile * 0.006)), 0.088));
        Frame f60 = rotated(p59, float3(0.0, 0.0, 1.0), (prm.smile * 25));
        R v61 = sdfEllipsoid<R>(f60.p, float3(0.013, 0.0048, 0.0075), 5u);
        R v62 = f60.apply(v61);
        R v63 = f58.apply(v62);
        R v64 = R.opSmoothUnion(v57, v63, 0.004);
        float3 p65 = p - float3(0.0, 0.175, 0.09);
        R v66 = sdfEllipsoid<R>(p65, float3(0.022, 0.0072, 0.009), 5u);
        R v67 = R.opUnion(v64, v66);
        Frame f68 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p69 = f68.p - float3(0.079, 0.234, 0.002);
        Frame f70 = rotated(p69, float3(0.0, 1.0, 0.0), -90.0);
        Extrusion e71 = extruded(f70.p, 0.006, 0.003, 0.0);
        float3 q72 = float3((e71.p).xy, 0.0);
        float3 c73 = float3(float2(0.0, 0.026), 0.0);
        float3 c74 = float3(float2(0.018, 0.028), 0.0);
        float3 c75 = float3(float2(0.022, 0.0), 0.0);
        float3 c76 = float3(float2(0.016, -0.028), 0.0);
        float3 c77 = float3(float2(0.0, -0.026), 0.0);
        CurveHit h78 = CurveHit.start();
        h78 = no_diff(curveQuadratic(h78, q72, c73, c74, c75));
        h78 = no_diff(curveQuadratic(h78, q72, c75, c76, c77));
        R v79 = sdfStroke<R>(q72, h78, 0.0045, 0.0045 * 0.65, 0u);
        R v80 = e71.apply(v79);
        R v81 = f70.apply(v80);
        float3 p82 = p69 - float3(-0.002, 0.0, 0.0);
        R v83 = sdfEllipsoid<R>(p82, float3(0.007, 0.017, 0.011), 0u);
        R v84 = R.opUnion(v81, v83);
        R v85 = f68.apply(v84);
        float3 p86 = p - float3(0.0, 0.265, -0.004);
        R v87 = sdfEllipsoid<R>(p86, float3(0.083, 0.101, 0.097), 6u);
        float3 p88 = p - float3(0.0, 0.235, -0.055);
        R v89 = sdfEllipsoid<R>(p88, float3(0.074, 0.086, 0.062), 6u);
        R v90 = R.opSmoothUnion(v87, v89, 0.015);
        R v91 = R.opUnion(v21, v43);
        R v92 = R.opUnion(v91, v55);
        R v93 = R.opUnion(v92, v67);
        R v94 = R.opUnion(v93, v85);
        R v95 = R.opUnion(v94, v90);
        return v95;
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
