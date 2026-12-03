// Generated from radish.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "red" 3 "leaf" 4 "string" (0 unused).
import sdf;

public struct SealRadish : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b1 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.grown(float3(0.006 * 0.25));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b5 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01))).grown(float3(max(0.002, 0.002)));
        Aabb b6 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.00075), float3(b6.hi.xy, 0.00075));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.moved(float3(0.14, 0.02, 0.01));
        Aabb b11 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04))).grown(float3(max(0.002, 0.002)));
        Aabb b12 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b13 = Aabb(float3(b12.lo.xy, -0.00075), float3(b12.hi.xy, 0.00075));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b16 = b15.moved(float3(0.13, 0.01, 0.045));
        Aabb b17 = b5.join(b10);
        Aabb b18 = b17.join(b11);
        Aabb b19 = b18.join(b16);
        Aabb b20 = b4.join(b19);
        Aabb b21 = b20.moved(float3(0.0, 0.016, 0.0));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b24 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b25 = b23.join(b24);
        Aabb b26 = b25.grown(float3(0.006 * 0.25));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b28 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01))).grown(float3(max(0.002, 0.002)));
        Aabb b29 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b30 = Aabb(float3(b29.lo.xy, -0.00075), float3(b29.hi.xy, 0.00075));
        Aabb b31 = b30.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b32 = b31.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b33 = b32.moved(float3(0.14, 0.02, 0.01));
        Aabb b34 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04))).grown(float3(max(0.002, 0.002)));
        Aabb b35 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b36 = Aabb(float3(b35.lo.xy, -0.00075), float3(b35.hi.xy, 0.00075));
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b38 = b37.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b39 = b38.moved(float3(0.13, 0.01, 0.045));
        Aabb b40 = b28.join(b33);
        Aabb b41 = b40.join(b34);
        Aabb b42 = b41.join(b39);
        Aabb b43 = b27.join(b42);
        Aabb b44 = b43.moved(float3(0.0, 0.016, 0.0));
        Aabb b45 = b44.turned(rotationAbout(float3(0.0, 1.0, 0.0), 12.0));
        Aabb b46 = b45.moved(float3(0.0, 0.0, 0.035));
        Aabb b47 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b48 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), max(0.006, 5e-04));
        Aabb b49 = b47.join(b48);
        Aabb b50 = b49.grown(float3(0.006 * 0.25));
        Aabb b51 = b50.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b52 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0)), float3(0.12, 0.02, 0.01))).grown(float3(max(0.002, 0.002)));
        Aabb b53 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.03), 0.0));
        Aabb b54 = Aabb(float3(b53.lo.xy, -0.00075), float3(b53.hi.xy, 0.00075));
        Aabb b55 = b54.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b56 = b55.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b57 = b56.moved(float3(0.14, 0.02, 0.01));
        Aabb b58 = Aabb(min(min(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04)), max(max(float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02)), float3(0.11, 0.01, 0.04))).grown(float3(max(0.002, 0.002)));
        Aabb b59 = Aabb.centered(float3(0.0), float3(float2(0.013, 0.025), 0.0));
        Aabb b60 = Aabb(float3(b59.lo.xy, -0.00075), float3(b59.hi.xy, 0.00075));
        Aabb b61 = b60.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b62 = b61.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b63 = b62.moved(float3(0.13, 0.01, 0.045));
        Aabb b64 = b52.join(b57);
        Aabb b65 = b64.join(b58);
        Aabb b66 = b65.join(b63);
        Aabb b67 = b51.join(b66);
        Aabb b68 = b67.moved(float3(0.0, 0.016, 0.0));
        Aabb b69 = b68.turned(rotationAbout(float3(0.0, 1.0, 0.0), -12.0));
        Aabb b70 = b69.moved(float3(0.0, 0.0, -0.035));
        Aabb b71 = Aabb.centered(float3(0.0), float3(0.04 + 0.0015, 0.0015, 0.04 + 0.0015));
        Aabb b72 = b71.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b73 = b72.moved(float3(0.04, 0.018, 0.0));
        Aabb b74 = b22.join(b46);
        Aabb b75 = b74.join(b70);
        Aabb b76 = b75.join(b73);
        return b76;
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
        R v10 = sdfCurve<R>(p1, float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0), float3(0.12, 0.02, 0.01), 0.002, 0.002, 3u);
        float3 p11 = p1 - float3(0.14, 0.02, 0.01);
        Frame f12 = rotated(p11, float3(1.0, 0.0, 0.0), 90.0);
        Frame f13 = rotated(f12.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e14 = extruded(f13.p, 0.00075);
        R v15 = sdfLens<R>(e14.p, 0.015, 0.03, 3u);
        R v16 = e14.apply(v15);
        R v17 = f13.apply(v16);
        R v18 = f12.apply(v17);
        R v19 = sdfCurve<R>(p1, float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02), float3(0.11, 0.01, 0.04), 0.002, 0.002, 3u);
        float3 p20 = p1 - float3(0.13, 0.01, 0.045);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), 90.0);
        Frame f22 = rotated(f21.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e23 = extruded(f22.p, 0.00075);
        R v24 = sdfLens<R>(e23.p, 0.013, 0.025, 3u);
        R v25 = e23.apply(v24);
        R v26 = f22.apply(v25);
        R v27 = f21.apply(v26);
        R v28 = R.opUnion(v10, v18);
        R v29 = R.opUnion(v28, v19);
        R v30 = R.opUnion(v29, v27);
        R v31 = R.opUnion(v9, v30);
        R v32 = f0.apply(v31);
        float3 p33 = p - float3(0.0, 0.0, 0.035);
        Frame f34 = rotated(p33, float3(0.0, 1.0, 0.0), 12.0);
        float3 p35 = f34.p - float3(0.0, 0.016, 0.0);
        Frame f36 = rotated(p35, float3(0.0, 0.0, 1.0), 90.0);
        R v37 = sdfSphere<R>(f36.p, 0.016, 2u);
        R v38 = sdfCone<R>(f36.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), 0.006, 5e-04, 2u);
        R v39 = R.opSmoothUnion(v37, v38, 0.006);
        R v40 = f36.apply(v39);
        float3 p41 = p35 - float3(-0.04, 0.0, 0.0);
        float v42 = sdfBox<float>(p41, float3(0.02, 0.02, 0.02), 0.0, 0u);
        R v43 = v42 < 0.0 ? v40.withSlot(1u) : v40;
        R v44 = sdfCurve<R>(p35, float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0), float3(0.12, 0.02, 0.01), 0.002, 0.002, 3u);
        float3 p45 = p35 - float3(0.14, 0.02, 0.01);
        Frame f46 = rotated(p45, float3(1.0, 0.0, 0.0), 90.0);
        Frame f47 = rotated(f46.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e48 = extruded(f47.p, 0.00075);
        R v49 = sdfLens<R>(e48.p, 0.015, 0.03, 3u);
        R v50 = e48.apply(v49);
        R v51 = f47.apply(v50);
        R v52 = f46.apply(v51);
        R v53 = sdfCurve<R>(p35, float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02), float3(0.11, 0.01, 0.04), 0.002, 0.002, 3u);
        float3 p54 = p35 - float3(0.13, 0.01, 0.045);
        Frame f55 = rotated(p54, float3(1.0, 0.0, 0.0), 90.0);
        Frame f56 = rotated(f55.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e57 = extruded(f56.p, 0.00075);
        R v58 = sdfLens<R>(e57.p, 0.013, 0.025, 3u);
        R v59 = e57.apply(v58);
        R v60 = f56.apply(v59);
        R v61 = f55.apply(v60);
        R v62 = R.opUnion(v44, v52);
        R v63 = R.opUnion(v62, v53);
        R v64 = R.opUnion(v63, v61);
        R v65 = R.opUnion(v43, v64);
        R v66 = f34.apply(v65);
        float3 p67 = p - float3(0.0, 0.0, -0.035);
        Frame f68 = rotated(p67, float3(0.0, 1.0, 0.0), -12.0);
        float3 p69 = f68.p - float3(0.0, 0.016, 0.0);
        Frame f70 = rotated(p69, float3(0.0, 0.0, 1.0), 90.0);
        R v71 = sdfSphere<R>(f70.p, 0.016, 2u);
        R v72 = sdfCone<R>(f70.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.06, 0.0), 0.006, 5e-04, 2u);
        R v73 = R.opSmoothUnion(v71, v72, 0.006);
        R v74 = f70.apply(v73);
        float3 p75 = p69 - float3(-0.04, 0.0, 0.0);
        float v76 = sdfBox<float>(p75, float3(0.02, 0.02, 0.02), 0.0, 0u);
        R v77 = v76 < 0.0 ? v74.withSlot(1u) : v74;
        R v78 = sdfCurve<R>(p69, float3(0.015, 0.0, 0.0), float3(0.06, 0.02, 0.0), float3(0.12, 0.02, 0.01), 0.002, 0.002, 3u);
        float3 p79 = p69 - float3(0.14, 0.02, 0.01);
        Frame f80 = rotated(p79, float3(1.0, 0.0, 0.0), 90.0);
        Frame f81 = rotated(f80.p, float3(0.0, 0.0, 1.0), -90.0);
        Extrusion e82 = extruded(f81.p, 0.00075);
        R v83 = sdfLens<R>(e82.p, 0.015, 0.03, 3u);
        R v84 = e82.apply(v83);
        R v85 = f81.apply(v84);
        R v86 = f80.apply(v85);
        R v87 = sdfCurve<R>(p69, float3(0.015, 0.0, 0.0), float3(0.06, 0.0, 0.02), float3(0.11, 0.01, 0.04), 0.002, 0.002, 3u);
        float3 p88 = p69 - float3(0.13, 0.01, 0.045);
        Frame f89 = rotated(p88, float3(1.0, 0.0, 0.0), 90.0);
        Frame f90 = rotated(f89.p, float3(0.0, 0.0, 1.0), -100.0);
        Extrusion e91 = extruded(f90.p, 0.00075);
        R v92 = sdfLens<R>(e91.p, 0.013, 0.025, 3u);
        R v93 = e91.apply(v92);
        R v94 = f90.apply(v93);
        R v95 = f89.apply(v94);
        R v96 = R.opUnion(v78, v86);
        R v97 = R.opUnion(v96, v87);
        R v98 = R.opUnion(v97, v95);
        R v99 = R.opUnion(v77, v98);
        R v100 = f68.apply(v99);
        float3 p101 = p - float3(0.04, 0.018, 0.0);
        Frame f102 = rotated(p101, float3(0.0, 0.0, 1.0), 90.0);
        R v103 = sdfTorus<R>(f102.p, 0.04, 0.0015, 4u);
        R v104 = f102.apply(v103);
        R v105 = R.opUnion(v32, v66);
        R v106 = R.opUnion(v105, v100);
        R v107 = R.opUnion(v106, v104);
        return v107;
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
