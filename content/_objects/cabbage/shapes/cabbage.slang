// Generated from cabbage.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "heart" 2 "leaf" (0 unused).
import sdf;

public struct SlimeCabbage : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.085));
        Aabb b1 = b0.grown(float3(abs(0.006)));
        Aabb b2 = b1.moved(float3(0.0, 0.1, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b4 = b3.moved(float3(-0.02, 0.06, 0.0));
        Aabb b5 = b4.grown(float3(0.002));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b7 = b6.moved(float3(0.05, 0.07, 0.0));
        Aabb b8 = overlap(b5, b7);
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b10 = b9.moved(float3(0.0, 0.04, 0.0));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b13 = b12.moved(float3(-0.02, 0.06, 0.0));
        Aabb b14 = b13.grown(float3(0.002));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b16 = b15.moved(float3(0.05, 0.07, 0.0));
        Aabb b17 = overlap(b14, b16);
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b19 = b18.moved(float3(0.0, 0.04, 0.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 72.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b22 = b21.moved(float3(-0.02, 0.06, 0.0));
        Aabb b23 = b22.grown(float3(0.002));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b25 = b24.moved(float3(0.05, 0.07, 0.0));
        Aabb b26 = overlap(b23, b25);
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b28 = b27.moved(float3(0.0, 0.04, 0.0));
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 1.0, 0.0), 144.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b31 = b30.moved(float3(-0.02, 0.06, 0.0));
        Aabb b32 = b31.grown(float3(0.002));
        Aabb b33 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b34 = b33.moved(float3(0.05, 0.07, 0.0));
        Aabb b35 = overlap(b32, b34);
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b37 = b36.moved(float3(0.0, 0.04, 0.0));
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 1.0, 0.0), 216.0));
        Aabb b39 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b40 = b39.moved(float3(-0.02, 0.06, 0.0));
        Aabb b41 = b40.grown(float3(0.002));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b43 = b42.moved(float3(0.05, 0.07, 0.0));
        Aabb b44 = overlap(b41, b43);
        Aabb b45 = b44.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b46 = b45.moved(float3(0.0, 0.04, 0.0));
        Aabb b47 = b46.turned(rotationAbout(float3(0.0, 1.0, 0.0), 288.0));
        Aabb b48 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b49 = b48.moved(float3(-0.02, 0.06, 0.0));
        Aabb b50 = b49.grown(float3(0.002));
        Aabb b51 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b52 = b51.moved(float3(0.05, 0.07, 0.0));
        Aabb b53 = overlap(b50, b52);
        Aabb b54 = b53.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b55 = b54.moved(float3(0.0, 0.04, 0.0));
        Aabb b56 = b55.turned(rotationAbout(float3(0.0, 1.0, 0.0), 36.0));
        Aabb b57 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b58 = b57.moved(float3(-0.02, 0.06, 0.0));
        Aabb b59 = b58.grown(float3(0.002));
        Aabb b60 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b61 = b60.moved(float3(0.05, 0.07, 0.0));
        Aabb b62 = overlap(b59, b61);
        Aabb b63 = b62.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b64 = b63.moved(float3(0.0, 0.04, 0.0));
        Aabb b65 = b64.turned(rotationAbout(float3(0.0, 1.0, 0.0), 108.0));
        Aabb b66 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b67 = b66.moved(float3(-0.02, 0.06, 0.0));
        Aabb b68 = b67.grown(float3(0.002));
        Aabb b69 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b70 = b69.moved(float3(0.05, 0.07, 0.0));
        Aabb b71 = overlap(b68, b70);
        Aabb b72 = b71.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b73 = b72.moved(float3(0.0, 0.04, 0.0));
        Aabb b74 = b73.turned(rotationAbout(float3(0.0, 1.0, 0.0), 180.0));
        Aabb b75 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b76 = b75.moved(float3(-0.02, 0.06, 0.0));
        Aabb b77 = b76.grown(float3(0.002));
        Aabb b78 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b79 = b78.moved(float3(0.05, 0.07, 0.0));
        Aabb b80 = overlap(b77, b79);
        Aabb b81 = b80.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b82 = b81.moved(float3(0.0, 0.04, 0.0));
        Aabb b83 = b82.turned(rotationAbout(float3(0.0, 1.0, 0.0), 252.0));
        Aabb b84 = Aabb.centered(float3(0.0), float3(0.1));
        Aabb b85 = b84.moved(float3(-0.02, 0.06, 0.0));
        Aabb b86 = b85.grown(float3(0.002));
        Aabb b87 = Aabb.centered(float3(0.0), float3(0.05, 0.08, 0.08));
        Aabb b88 = b87.moved(float3(0.05, 0.07, 0.0));
        Aabb b89 = overlap(b86, b88);
        Aabb b90 = b89.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b91 = b90.moved(float3(0.0, 0.04, 0.0));
        Aabb b92 = b91.turned(rotationAbout(float3(0.0, 1.0, 0.0), 324.0));
        Aabb b93 = b11.join(b20);
        Aabb b94 = b93.join(b29);
        Aabb b95 = b94.join(b38);
        Aabb b96 = b95.join(b47);
        Aabb b97 = b96.join(b56);
        Aabb b98 = b97.join(b65);
        Aabb b99 = b98.join(b74);
        Aabb b100 = b99.join(b83);
        Aabb b101 = b100.join(b92);
        Aabb b102 = b2.join(b101);
        return b102;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        R v1 = sdfSphere<R>(p0, 0.085, 1u);
        R v2 = withNoise3(v1, p0, 0.006, 18.0, 2, noise3Factor(0.006, 18.0, 2));
        Frame f3 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        float3 p4 = f3.p - float3(0.0, 0.04, 0.0);
        Frame f5 = rotated(p4, float3(0.0, 0.0, 1.0), -18.0);
        float3 p6 = f5.p - float3(-0.02, 0.06, 0.0);
        R v7 = sdfSphere<R>(p6, 0.1, 2u);
        R v8 = onion(v7, 0.002);
        float3 p9 = f5.p - float3(0.05, 0.07, 0.0);
        R v10 = sdfBox<R>(p9, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v11 = R.opIntersect(v8, v10);
        R v12 = f5.apply(v11);
        R v13 = f3.apply(v12);
        Frame f14 = rotated(p, float3(0.0, 1.0, 0.0), 72.0);
        float3 p15 = f14.p - float3(0.0, 0.04, 0.0);
        Frame f16 = rotated(p15, float3(0.0, 0.0, 1.0), -18.0);
        float3 p17 = f16.p - float3(-0.02, 0.06, 0.0);
        R v18 = sdfSphere<R>(p17, 0.1, 2u);
        R v19 = onion(v18, 0.002);
        float3 p20 = f16.p - float3(0.05, 0.07, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v22 = R.opIntersect(v19, v21);
        R v23 = f16.apply(v22);
        R v24 = f14.apply(v23);
        Frame f25 = rotated(p, float3(0.0, 1.0, 0.0), 144.0);
        float3 p26 = f25.p - float3(0.0, 0.04, 0.0);
        Frame f27 = rotated(p26, float3(0.0, 0.0, 1.0), -18.0);
        float3 p28 = f27.p - float3(-0.02, 0.06, 0.0);
        R v29 = sdfSphere<R>(p28, 0.1, 2u);
        R v30 = onion(v29, 0.002);
        float3 p31 = f27.p - float3(0.05, 0.07, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v33 = R.opIntersect(v30, v32);
        R v34 = f27.apply(v33);
        R v35 = f25.apply(v34);
        Frame f36 = rotated(p, float3(0.0, 1.0, 0.0), 216.0);
        float3 p37 = f36.p - float3(0.0, 0.04, 0.0);
        Frame f38 = rotated(p37, float3(0.0, 0.0, 1.0), -18.0);
        float3 p39 = f38.p - float3(-0.02, 0.06, 0.0);
        R v40 = sdfSphere<R>(p39, 0.1, 2u);
        R v41 = onion(v40, 0.002);
        float3 p42 = f38.p - float3(0.05, 0.07, 0.0);
        R v43 = sdfBox<R>(p42, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v44 = R.opIntersect(v41, v43);
        R v45 = f38.apply(v44);
        R v46 = f36.apply(v45);
        Frame f47 = rotated(p, float3(0.0, 1.0, 0.0), 288.0);
        float3 p48 = f47.p - float3(0.0, 0.04, 0.0);
        Frame f49 = rotated(p48, float3(0.0, 0.0, 1.0), -18.0);
        float3 p50 = f49.p - float3(-0.02, 0.06, 0.0);
        R v51 = sdfSphere<R>(p50, 0.1, 2u);
        R v52 = onion(v51, 0.002);
        float3 p53 = f49.p - float3(0.05, 0.07, 0.0);
        R v54 = sdfBox<R>(p53, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v55 = R.opIntersect(v52, v54);
        R v56 = f49.apply(v55);
        R v57 = f47.apply(v56);
        Frame f58 = rotated(p, float3(0.0, 1.0, 0.0), 36.0);
        float3 p59 = f58.p - float3(0.0, 0.04, 0.0);
        Frame f60 = rotated(p59, float3(0.0, 0.0, 1.0), -35.0);
        float3 p61 = f60.p - float3(-0.02, 0.06, 0.0);
        R v62 = sdfSphere<R>(p61, 0.1, 2u);
        R v63 = onion(v62, 0.002);
        float3 p64 = f60.p - float3(0.05, 0.07, 0.0);
        R v65 = sdfBox<R>(p64, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v66 = R.opIntersect(v63, v65);
        R v67 = f60.apply(v66);
        R v68 = f58.apply(v67);
        Frame f69 = rotated(p, float3(0.0, 1.0, 0.0), 108.0);
        float3 p70 = f69.p - float3(0.0, 0.04, 0.0);
        Frame f71 = rotated(p70, float3(0.0, 0.0, 1.0), -35.0);
        float3 p72 = f71.p - float3(-0.02, 0.06, 0.0);
        R v73 = sdfSphere<R>(p72, 0.1, 2u);
        R v74 = onion(v73, 0.002);
        float3 p75 = f71.p - float3(0.05, 0.07, 0.0);
        R v76 = sdfBox<R>(p75, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v77 = R.opIntersect(v74, v76);
        R v78 = f71.apply(v77);
        R v79 = f69.apply(v78);
        Frame f80 = rotated(p, float3(0.0, 1.0, 0.0), 180.0);
        float3 p81 = f80.p - float3(0.0, 0.04, 0.0);
        Frame f82 = rotated(p81, float3(0.0, 0.0, 1.0), -35.0);
        float3 p83 = f82.p - float3(-0.02, 0.06, 0.0);
        R v84 = sdfSphere<R>(p83, 0.1, 2u);
        R v85 = onion(v84, 0.002);
        float3 p86 = f82.p - float3(0.05, 0.07, 0.0);
        R v87 = sdfBox<R>(p86, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v88 = R.opIntersect(v85, v87);
        R v89 = f82.apply(v88);
        R v90 = f80.apply(v89);
        Frame f91 = rotated(p, float3(0.0, 1.0, 0.0), 252.0);
        float3 p92 = f91.p - float3(0.0, 0.04, 0.0);
        Frame f93 = rotated(p92, float3(0.0, 0.0, 1.0), -35.0);
        float3 p94 = f93.p - float3(-0.02, 0.06, 0.0);
        R v95 = sdfSphere<R>(p94, 0.1, 2u);
        R v96 = onion(v95, 0.002);
        float3 p97 = f93.p - float3(0.05, 0.07, 0.0);
        R v98 = sdfBox<R>(p97, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v99 = R.opIntersect(v96, v98);
        R v100 = f93.apply(v99);
        R v101 = f91.apply(v100);
        Frame f102 = rotated(p, float3(0.0, 1.0, 0.0), 324.0);
        float3 p103 = f102.p - float3(0.0, 0.04, 0.0);
        Frame f104 = rotated(p103, float3(0.0, 0.0, 1.0), -35.0);
        float3 p105 = f104.p - float3(-0.02, 0.06, 0.0);
        R v106 = sdfSphere<R>(p105, 0.1, 2u);
        R v107 = onion(v106, 0.002);
        float3 p108 = f104.p - float3(0.05, 0.07, 0.0);
        R v109 = sdfBox<R>(p108, float3(0.05, 0.08, 0.08), 0.0, 2u);
        R v110 = R.opIntersect(v107, v109);
        R v111 = f104.apply(v110);
        R v112 = f102.apply(v111);
        R v113 = R.opUnion(v13, v24);
        R v114 = R.opUnion(v113, v35);
        R v115 = R.opUnion(v114, v46);
        R v116 = R.opUnion(v115, v57);
        R v117 = R.opUnion(v116, v68);
        R v118 = R.opUnion(v117, v79);
        R v119 = R.opUnion(v118, v90);
        R v120 = R.opUnion(v119, v101);
        R v121 = R.opUnion(v120, v112);
        R v122 = R.opUnion(v2, v121);
        return v122;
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
