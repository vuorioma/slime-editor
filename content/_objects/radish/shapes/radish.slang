// Generated from radish.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "red" 3 "leaf" 4 "string" (0 unused).
import sdf;

public struct SlimeRadish : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b1 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.grown(float3(0.006 * 0.25));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        float3 c5 = float3(0.015, 0.0, 0.0);
        float3 c6 = float3(0.06, 0.02, 0.0);
        float3 c7 = float3(0.12, 0.02, 0.01);
        Aabb b8 = Aabb.around(c5, c7, 0.0).join(Aabb.around(c6, c6, 0.0));
        Aabb b9 = b8.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b10 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b11 = Aabb(float3(b10.lo.xy, -0.00075), float3(b10.hi.xy, 0.00075));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.moved(float3(0.14, 0.02, 0.01));
        float3 c15 = float3(0.015, 0.0, 0.0);
        float3 c16 = float3(0.06, 0.0, 0.02);
        float3 c17 = float3(0.11, 0.01, 0.04);
        Aabb b18 = Aabb.around(c15, c17, 0.0).join(Aabb.around(c16, c16, 0.0));
        Aabb b19 = b18.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b20 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b21 = Aabb(float3(b20.lo.xy, -0.00075), float3(b20.hi.xy, 0.00075));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b23 = b22.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b24 = b23.moved(float3(0.13, 0.01, 0.045));
        Aabb b25 = b9.join(b14);
        Aabb b26 = b25.join(b19);
        Aabb b27 = b26.join(b24);
        Aabb b28 = b4.join(b27);
        Aabb b29 = b28.moved(float3(0.0, 0.016, 0.0));
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b32 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b33 = b31.join(b32);
        Aabb b34 = b33.grown(float3(0.006 * 0.25));
        Aabb b35 = b34.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        float3 c36 = float3(0.015, 0.0, 0.0);
        float3 c37 = float3(0.06, 0.02, 0.0);
        float3 c38 = float3(0.12, 0.02, 0.01);
        Aabb b39 = Aabb.around(c36, c38, 0.0).join(Aabb.around(c37, c37, 0.0));
        Aabb b40 = b39.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b41 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b42 = Aabb(float3(b41.lo.xy, -0.00075), float3(b41.hi.xy, 0.00075));
        Aabb b43 = b42.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b44 = b43.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b45 = b44.moved(float3(0.14, 0.02, 0.01));
        float3 c46 = float3(0.015, 0.0, 0.0);
        float3 c47 = float3(0.06, 0.0, 0.02);
        float3 c48 = float3(0.11, 0.01, 0.04);
        Aabb b49 = Aabb.around(c46, c48, 0.0).join(Aabb.around(c47, c47, 0.0));
        Aabb b50 = b49.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b51 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b52 = Aabb(float3(b51.lo.xy, -0.00075), float3(b51.hi.xy, 0.00075));
        Aabb b53 = b52.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b54 = b53.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b55 = b54.moved(float3(0.13, 0.01, 0.045));
        Aabb b56 = b40.join(b45);
        Aabb b57 = b56.join(b50);
        Aabb b58 = b57.join(b55);
        Aabb b59 = b35.join(b58);
        Aabb b60 = b59.moved(float3(0.0, 0.016, 0.0));
        Aabb b61 = b60.turned(rotationAbout(float3(0.0, 1.0, 0.0), 12.0));
        Aabb b62 = b61.moved(float3(0.0, 0.0, 0.035));
        Aabb b63 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b64 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b65 = b63.join(b64);
        Aabb b66 = b65.grown(float3(0.006 * 0.25));
        Aabb b67 = b66.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        float3 c68 = float3(0.015, 0.0, 0.0);
        float3 c69 = float3(0.06, 0.02, 0.0);
        float3 c70 = float3(0.12, 0.02, 0.01);
        Aabb b71 = Aabb.around(c68, c70, 0.0).join(Aabb.around(c69, c69, 0.0));
        Aabb b72 = b71.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b73 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b74 = Aabb(float3(b73.lo.xy, -0.00075), float3(b73.hi.xy, 0.00075));
        Aabb b75 = b74.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b76 = b75.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b77 = b76.moved(float3(0.14, 0.02, 0.01));
        float3 c78 = float3(0.015, 0.0, 0.0);
        float3 c79 = float3(0.06, 0.0, 0.02);
        float3 c80 = float3(0.11, 0.01, 0.04);
        Aabb b81 = Aabb.around(c78, c80, 0.0).join(Aabb.around(c79, c79, 0.0));
        Aabb b82 = b81.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b83 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b84 = Aabb(float3(b83.lo.xy, -0.00075), float3(b83.hi.xy, 0.00075));
        Aabb b85 = b84.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b86 = b85.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b87 = b86.moved(float3(0.13, 0.01, 0.045));
        Aabb b88 = b72.join(b77);
        Aabb b89 = b88.join(b82);
        Aabb b90 = b89.join(b87);
        Aabb b91 = b67.join(b90);
        Aabb b92 = b91.moved(float3(0.0, 0.016, 0.0));
        Aabb b93 = b92.turned(rotationAbout(float3(0.0, 1.0, 0.0), -12.0));
        Aabb b94 = b93.moved(float3(0.0, 0.0, -0.035));
        Aabb b95 = Aabb.centered(float3(0.0), float3(0.04 + 0.0015, 0.0015, 0.04 + 0.0015));
        Aabb b96 = b95.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b97 = b96.moved(float3(0.04, 0.018, 0.0));
        Aabb b98 = b30.join(b62);
        Aabb b99 = b98.join(b94);
        Aabb b100 = b99.join(b97);
        return b100;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        float3 p1 = f0.p - float3(0.0, 0.016, 0.0);
        Frame f2 = rotated(p1, float3(0.0, 0.0, 1.0), 90.0);
        R v3 = sdfSphere<R>(f2.p, 0.016, 2u);
        R v4 = sdfCone<R>(f2.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), 0.006, 5e-04, 2u);
        R v5 = R.opSmoothUnion(v3, v4, 0.006);
        R v6 = f2.apply(v5);
        float3 p7 = p1 - float3(-0.04, 0.0, 0.0);
        float v8 = sdfBox<float>(p7, float3(0.02, 0.02, 0.02), 0.0, 0u);
        R v9 = v8 < 0.0 ? v6.withSlot(1u) : v6;
        float3 q10 = p1;
        float3 c11 = float3(0.015, 0.0, 0.0);
        float3 c12 = float3(0.06, 0.02, 0.0);
        float3 c13 = float3(0.12, 0.02, 0.01);
        CurveHit h14 = CurveHit.start();
        h14 = no_diff(curveQuadratic(h14, q10, c11, c12, c13));
        R v15 = sdfWire<R>(q10, h14, 0.002, 0.002 * 1.0, 3u);
        float3 p16 = p1 - float3(0.14, 0.02, 0.01);
        Frame f17 = rotated(p16, float3(1.0, 0.0, 0.0), 90.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e19 = extruded(f18.p, 0.00075);
        R v20 = sdfLens<R>(e19.p, 0.015, 0.03, 3u);
        R v21 = e19.apply(v20);
        R v22 = f18.apply(v21);
        R v23 = f17.apply(v22);
        float3 q24 = p1;
        float3 c25 = float3(0.015, 0.0, 0.0);
        float3 c26 = float3(0.06, 0.0, 0.02);
        float3 c27 = float3(0.11, 0.01, 0.04);
        CurveHit h28 = CurveHit.start();
        h28 = no_diff(curveQuadratic(h28, q24, c25, c26, c27));
        R v29 = sdfWire<R>(q24, h28, 0.002, 0.002 * 1.0, 3u);
        float3 p30 = p1 - float3(0.13, 0.01, 0.045);
        Frame f31 = rotated(p30, float3(1.0, 0.0, 0.0), 90.0);
        Frame f32 = rotated(f31.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e33 = extruded(f32.p, 0.00075);
        R v34 = sdfLens<R>(e33.p, 0.013, 0.025, 3u);
        R v35 = e33.apply(v34);
        R v36 = f32.apply(v35);
        R v37 = f31.apply(v36);
        R v38 = R.opUnion(v15, v23);
        R v39 = R.opUnion(v38, v29);
        R v40 = R.opUnion(v39, v37);
        R v41 = R.opUnion(v9, v40);
        R v42 = f0.apply(v41);
        float3 p43 = p - float3(0.0, 0.0, 0.035);
        Frame f44 = rotated(p43, float3(0.0, 1.0, 0.0), 12.0);
        float3 p45 = f44.p - float3(0.0, 0.016, 0.0);
        Frame f46 = rotated(p45, float3(0.0, 0.0, 1.0), 90.0);
        R v47 = sdfSphere<R>(f46.p, 0.016, 2u);
        R v48 = sdfCone<R>(f46.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), 0.006, 5e-04, 2u);
        R v49 = R.opSmoothUnion(v47, v48, 0.006);
        R v50 = f46.apply(v49);
        float3 p51 = p45 - float3(-0.04, 0.0, 0.0);
        float v52 = sdfBox<float>(p51, float3(0.02, 0.02, 0.02), 0.0, 0u);
        R v53 = v52 < 0.0 ? v50.withSlot(1u) : v50;
        float3 q54 = p45;
        float3 c55 = float3(0.015, 0.0, 0.0);
        float3 c56 = float3(0.06, 0.02, 0.0);
        float3 c57 = float3(0.12, 0.02, 0.01);
        CurveHit h58 = CurveHit.start();
        h58 = no_diff(curveQuadratic(h58, q54, c55, c56, c57));
        R v59 = sdfWire<R>(q54, h58, 0.002, 0.002 * 1.0, 3u);
        float3 p60 = p45 - float3(0.14, 0.02, 0.01);
        Frame f61 = rotated(p60, float3(1.0, 0.0, 0.0), 90.0);
        Frame f62 = rotated(f61.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e63 = extruded(f62.p, 0.00075);
        R v64 = sdfLens<R>(e63.p, 0.015, 0.03, 3u);
        R v65 = e63.apply(v64);
        R v66 = f62.apply(v65);
        R v67 = f61.apply(v66);
        float3 q68 = p45;
        float3 c69 = float3(0.015, 0.0, 0.0);
        float3 c70 = float3(0.06, 0.0, 0.02);
        float3 c71 = float3(0.11, 0.01, 0.04);
        CurveHit h72 = CurveHit.start();
        h72 = no_diff(curveQuadratic(h72, q68, c69, c70, c71));
        R v73 = sdfWire<R>(q68, h72, 0.002, 0.002 * 1.0, 3u);
        float3 p74 = p45 - float3(0.13, 0.01, 0.045);
        Frame f75 = rotated(p74, float3(1.0, 0.0, 0.0), 90.0);
        Frame f76 = rotated(f75.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e77 = extruded(f76.p, 0.00075);
        R v78 = sdfLens<R>(e77.p, 0.013, 0.025, 3u);
        R v79 = e77.apply(v78);
        R v80 = f76.apply(v79);
        R v81 = f75.apply(v80);
        R v82 = R.opUnion(v59, v67);
        R v83 = R.opUnion(v82, v73);
        R v84 = R.opUnion(v83, v81);
        R v85 = R.opUnion(v53, v84);
        R v86 = f44.apply(v85);
        float3 p87 = p - float3(0.0, 0.0, -0.035);
        Frame f88 = rotated(p87, float3(0.0, 1.0, 0.0), -12.0);
        float3 p89 = f88.p - float3(0.0, 0.016, 0.0);
        Frame f90 = rotated(p89, float3(0.0, 0.0, 1.0), 90.0);
        R v91 = sdfSphere<R>(f90.p, 0.016, 2u);
        R v92 = sdfCone<R>(f90.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), 0.006, 5e-04, 2u);
        R v93 = R.opSmoothUnion(v91, v92, 0.006);
        R v94 = f90.apply(v93);
        float3 p95 = p89 - float3(-0.04, 0.0, 0.0);
        float v96 = sdfBox<float>(p95, float3(0.02, 0.02, 0.02), 0.0, 0u);
        R v97 = v96 < 0.0 ? v94.withSlot(1u) : v94;
        float3 q98 = p89;
        float3 c99 = float3(0.015, 0.0, 0.0);
        float3 c100 = float3(0.06, 0.02, 0.0);
        float3 c101 = float3(0.12, 0.02, 0.01);
        CurveHit h102 = CurveHit.start();
        h102 = no_diff(curveQuadratic(h102, q98, c99, c100, c101));
        R v103 = sdfWire<R>(q98, h102, 0.002, 0.002 * 1.0, 3u);
        float3 p104 = p89 - float3(0.14, 0.02, 0.01);
        Frame f105 = rotated(p104, float3(1.0, 0.0, 0.0), 90.0);
        Frame f106 = rotated(f105.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e107 = extruded(f106.p, 0.00075);
        R v108 = sdfLens<R>(e107.p, 0.015, 0.03, 3u);
        R v109 = e107.apply(v108);
        R v110 = f106.apply(v109);
        R v111 = f105.apply(v110);
        float3 q112 = p89;
        float3 c113 = float3(0.015, 0.0, 0.0);
        float3 c114 = float3(0.06, 0.0, 0.02);
        float3 c115 = float3(0.11, 0.01, 0.04);
        CurveHit h116 = CurveHit.start();
        h116 = no_diff(curveQuadratic(h116, q112, c113, c114, c115));
        R v117 = sdfWire<R>(q112, h116, 0.002, 0.002 * 1.0, 3u);
        float3 p118 = p89 - float3(0.13, 0.01, 0.045);
        Frame f119 = rotated(p118, float3(1.0, 0.0, 0.0), 90.0);
        Frame f120 = rotated(f119.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e121 = extruded(f120.p, 0.00075);
        R v122 = sdfLens<R>(e121.p, 0.013, 0.025, 3u);
        R v123 = e121.apply(v122);
        R v124 = f120.apply(v123);
        R v125 = f119.apply(v124);
        R v126 = R.opUnion(v103, v111);
        R v127 = R.opUnion(v126, v117);
        R v128 = R.opUnion(v127, v125);
        R v129 = R.opUnion(v97, v128);
        R v130 = f88.apply(v129);
        float3 p131 = p - float3(0.04, 0.018, 0.0);
        Frame f132 = rotated(p131, float3(0.0, 0.0, 1.0), 90.0);
        R v133 = sdfTorus<R>(f132.p, 0.04, 0.0015, 4u);
        R v134 = f132.apply(v133);
        R v135 = R.opUnion(v42, v86);
        R v136 = R.opUnion(v135, v130);
        R v137 = R.opUnion(v136, v134);
        return v137;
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
