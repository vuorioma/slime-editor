// Generated from clothes_rack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "chrome" 2 "rubber" 3 "white" 4 "wire" 5 "blue" 6 "red" 7 "green" 8 "yellow" (0 unused).
import sdf;

public struct SlimeClothesRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.6, 0.08, 0.0), float3(0.6, 1.6, 0.0), 0.014);
        Aabb b1 = Aabb.around(float3(0.6, 0.08, -0.25), float3(0.6, 0.08, 0.25), 0.014);
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.around(float3(-0.62, 1.6, 0.0), float3(0.62, 1.6, 0.0), 0.014);
        Aabb b5 = b3.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.035, 0.0125, 0.035));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.moved(float3(0.6, 0.035, 0.24));
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = b9.mirrored(false, false, true);
        float3 c11 = float3(0.0, 0.07, 0.0);
        float3 c12 = float3(0.0, 0.1, 0.0);
        float3 c13 = float3(0.0, 0.1, 0.03);
        float3 c14 = float3(0.0, 0.02, 0.0);
        float3 c15 = float3(0.0, -0.03, 0.2);
        float3 c16 = float3(0.0, -0.03, -0.2);
        float3 c17 = float3(0.0, 0.02, 0.0);
        Aabb b18 = Aabb.around(c11, c12, 0.0).join(Aabb.around(c12, c13, 0.0)).join(Aabb.around(c13, c14, 0.0)).join(Aabb.around(c14, c15, 0.0)).join(Aabb.around(c15, c16, 0.0)).join(Aabb.around(c16, c17, 0.0));
        Aabb b19 = b18.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b21 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b22 = b21.mirrored(false, false, true);
        Aabb b23 = b20.join(b22);
        Aabb b24 = b23.moved(float3(0.0, -0.36, 0.0));
        Aabb b25 = b19.join(b24);
        Aabb b26 = b25.moved(float3(-0.4, 0.0, 0.0));
        float3 c27 = float3(0.0, 0.07, 0.0);
        float3 c28 = float3(0.0, 0.1, 0.0);
        float3 c29 = float3(0.0, 0.1, 0.03);
        float3 c30 = float3(0.0, 0.02, 0.0);
        float3 c31 = float3(0.0, -0.03, 0.2);
        float3 c32 = float3(0.0, -0.03, -0.2);
        float3 c33 = float3(0.0, 0.02, 0.0);
        Aabb b34 = Aabb.around(c27, c28, 0.0).join(Aabb.around(c28, c29, 0.0)).join(Aabb.around(c29, c30, 0.0)).join(Aabb.around(c30, c31, 0.0)).join(Aabb.around(c31, c32, 0.0)).join(Aabb.around(c32, c33, 0.0));
        Aabb b35 = b34.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b37 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b38 = b37.mirrored(false, false, true);
        Aabb b39 = b36.join(b38);
        Aabb b40 = b39.moved(float3(0.0, -0.36, 0.0));
        Aabb b41 = b35.join(b40);
        Aabb b42 = b41.moved(float3(-0.2, 0.0, 0.0));
        float3 c43 = float3(0.0, 0.07, 0.0);
        float3 c44 = float3(0.0, 0.1, 0.0);
        float3 c45 = float3(0.0, 0.1, 0.03);
        float3 c46 = float3(0.0, 0.02, 0.0);
        float3 c47 = float3(0.0, -0.03, 0.2);
        float3 c48 = float3(0.0, -0.03, -0.2);
        float3 c49 = float3(0.0, 0.02, 0.0);
        Aabb b50 = Aabb.around(c43, c44, 0.0).join(Aabb.around(c44, c45, 0.0)).join(Aabb.around(c45, c46, 0.0)).join(Aabb.around(c46, c47, 0.0)).join(Aabb.around(c47, c48, 0.0)).join(Aabb.around(c48, c49, 0.0));
        Aabb b51 = b50.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b53 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b54 = b53.mirrored(false, false, true);
        Aabb b55 = b52.join(b54);
        Aabb b56 = b55.moved(float3(0.0, -0.36, 0.0));
        Aabb b57 = b51.join(b56);
        float3 c58 = float3(0.0, 0.07, 0.0);
        float3 c59 = float3(0.0, 0.1, 0.0);
        float3 c60 = float3(0.0, 0.1, 0.03);
        float3 c61 = float3(0.0, 0.02, 0.0);
        float3 c62 = float3(0.0, -0.03, 0.2);
        float3 c63 = float3(0.0, -0.03, -0.2);
        float3 c64 = float3(0.0, 0.02, 0.0);
        Aabb b65 = Aabb.around(c58, c59, 0.0).join(Aabb.around(c59, c60, 0.0)).join(Aabb.around(c60, c61, 0.0)).join(Aabb.around(c61, c62, 0.0)).join(Aabb.around(c62, c63, 0.0)).join(Aabb.around(c63, c64, 0.0));
        Aabb b66 = b65.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b67 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b68 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b69 = b68.mirrored(false, false, true);
        Aabb b70 = b67.join(b69);
        Aabb b71 = b70.moved(float3(0.0, -0.36, 0.0));
        Aabb b72 = b66.join(b71);
        Aabb b73 = b72.moved(float3(0.2, 0.0, 0.0));
        float3 c74 = float3(0.0, 0.07, 0.0);
        float3 c75 = float3(0.0, 0.1, 0.0);
        float3 c76 = float3(0.0, 0.1, 0.03);
        float3 c77 = float3(0.0, 0.02, 0.0);
        float3 c78 = float3(0.0, -0.03, 0.2);
        float3 c79 = float3(0.0, -0.03, -0.2);
        float3 c80 = float3(0.0, 0.02, 0.0);
        Aabb b81 = Aabb.around(c74, c75, 0.0).join(Aabb.around(c75, c76, 0.0)).join(Aabb.around(c76, c77, 0.0)).join(Aabb.around(c77, c78, 0.0)).join(Aabb.around(c78, c79, 0.0)).join(Aabb.around(c79, c80, 0.0));
        Aabb b82 = b81.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b83 = Aabb.centered(float3(0.0), float3(0.02, 0.33, 0.21));
        Aabb b84 = Aabb.around(float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), length(float2(0.02, 0.05)));
        Aabb b85 = b84.mirrored(false, false, true);
        Aabb b86 = b83.join(b85);
        Aabb b87 = b86.moved(float3(0.0, -0.36, 0.0));
        Aabb b88 = b82.join(b87);
        Aabb b89 = b88.moved(float3(0.4, 0.0, 0.0));
        Aabb b90 = b26.join(b42);
        Aabb b91 = b90.join(b57);
        Aabb b92 = b91.join(b73);
        Aabb b93 = b92.join(b89);
        Aabb b94 = b93.moved(float3(0.0, 1.5, 0.0));
        Aabb b95 = b5.join(b10);
        Aabb b96 = b95.join(b94);
        return b96;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfCylinder<R>(f0.p, float3(0.6, 0.08, 0.0), float3(0.6, 1.6, 0.0), 0.014, 0.0, 1u);
        R v2 = sdfCylinder<R>(f0.p, float3(0.6, 0.08, -0.25), float3(0.6, 0.08, 0.25), 0.014, 0.0, 1u);
        R v3 = R.opUnion(v1, v2);
        R v4 = f0.apply(v3);
        R v5 = sdfCylinder<R>(p, float3(-0.62, 1.6, 0.0), float3(0.62, 1.6, 0.0), 0.014, 0.007, 1u);
        R v6 = R.opUnion(v4, v5);
        Frame f7 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f8 = mirrorAcross(f7.p, float3(0.0, 0.0, 1.0));
        float3 p9 = f8.p - float3(0.6, 0.035, 0.24);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v11 = sdfCylinder<R>(f10.p, 0.035, 0.0125, 0.008, 2u);
        R v12 = f10.apply(v11);
        R v13 = f8.apply(v12);
        R v14 = f7.apply(v13);
        float3 p15 = p - float3(0.0, 1.5, 0.0);
        float3 p16 = p15 - float3(-0.4, 0.0, 0.0);
        float3 q17 = p16;
        float3 c18 = float3(0.0, 0.07, 0.0);
        float3 c19 = float3(0.0, 0.1, 0.0);
        float3 c20 = float3(0.0, 0.1, 0.03);
        float3 c21 = float3(0.0, 0.02, 0.0);
        float3 c22 = float3(0.0, -0.03, 0.2);
        float3 c23 = float3(0.0, -0.03, -0.2);
        float3 c24 = float3(0.0, 0.02, 0.0);
        CurveHit h25 = CurveHit.start();
        h25 = no_diff(curveLine(h25, q17, c18, c19));
        h25 = no_diff(curveLine(h25, q17, c19, c20));
        h25 = no_diff(curveLine(h25, q17, c20, c21));
        h25 = no_diff(curveLine(h25, q17, c21, c22));
        h25 = no_diff(curveLine(h25, q17, c22, c23));
        h25 = no_diff(curveLine(h25, q17, c23, c24));
        R v26 = sdfWire<R>(q17, h25, 0.002, 0.002 * 1.0, 4u);
        float3 p27 = p16 - float3(0.0, -0.36, 0.0);
        R v28 = sdfBox<R>(p27, float3(0.02, 0.33, 0.21), 0.018, 3u);
        Frame f29 = mirrorAcross(p27, float3(0.0, 0.0, 1.0));
        R v30 = sdfBeam<R>(f29.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 3u);
        R v31 = f29.apply(v30);
        R v32 = R.opUnion(v28, v31);
        R v33 = R.opUnion(v26, v32);
        float3 p34 = p15 - float3(-0.2, 0.0, 0.0);
        float3 q35 = p34;
        float3 c36 = float3(0.0, 0.07, 0.0);
        float3 c37 = float3(0.0, 0.1, 0.0);
        float3 c38 = float3(0.0, 0.1, 0.03);
        float3 c39 = float3(0.0, 0.02, 0.0);
        float3 c40 = float3(0.0, -0.03, 0.2);
        float3 c41 = float3(0.0, -0.03, -0.2);
        float3 c42 = float3(0.0, 0.02, 0.0);
        CurveHit h43 = CurveHit.start();
        h43 = no_diff(curveLine(h43, q35, c36, c37));
        h43 = no_diff(curveLine(h43, q35, c37, c38));
        h43 = no_diff(curveLine(h43, q35, c38, c39));
        h43 = no_diff(curveLine(h43, q35, c39, c40));
        h43 = no_diff(curveLine(h43, q35, c40, c41));
        h43 = no_diff(curveLine(h43, q35, c41, c42));
        R v44 = sdfWire<R>(q35, h43, 0.002, 0.002 * 1.0, 4u);
        float3 p45 = p34 - float3(0.0, -0.36, 0.0);
        R v46 = sdfBox<R>(p45, float3(0.02, 0.33, 0.21), 0.018, 5u);
        Frame f47 = mirrorAcross(p45, float3(0.0, 0.0, 1.0));
        R v48 = sdfBeam<R>(f47.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 5u);
        R v49 = f47.apply(v48);
        R v50 = R.opUnion(v46, v49);
        R v51 = R.opUnion(v44, v50);
        float3 q52 = p15;
        float3 c53 = float3(0.0, 0.07, 0.0);
        float3 c54 = float3(0.0, 0.1, 0.0);
        float3 c55 = float3(0.0, 0.1, 0.03);
        float3 c56 = float3(0.0, 0.02, 0.0);
        float3 c57 = float3(0.0, -0.03, 0.2);
        float3 c58 = float3(0.0, -0.03, -0.2);
        float3 c59 = float3(0.0, 0.02, 0.0);
        CurveHit h60 = CurveHit.start();
        h60 = no_diff(curveLine(h60, q52, c53, c54));
        h60 = no_diff(curveLine(h60, q52, c54, c55));
        h60 = no_diff(curveLine(h60, q52, c55, c56));
        h60 = no_diff(curveLine(h60, q52, c56, c57));
        h60 = no_diff(curveLine(h60, q52, c57, c58));
        h60 = no_diff(curveLine(h60, q52, c58, c59));
        R v61 = sdfWire<R>(q52, h60, 0.002, 0.002 * 1.0, 4u);
        float3 p62 = p15 - float3(0.0, -0.36, 0.0);
        R v63 = sdfBox<R>(p62, float3(0.02, 0.33, 0.21), 0.018, 6u);
        Frame f64 = mirrorAcross(p62, float3(0.0, 0.0, 1.0));
        R v65 = sdfBeam<R>(f64.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 6u);
        R v66 = f64.apply(v65);
        R v67 = R.opUnion(v63, v66);
        R v68 = R.opUnion(v61, v67);
        float3 p69 = p15 - float3(0.2, 0.0, 0.0);
        float3 q70 = p69;
        float3 c71 = float3(0.0, 0.07, 0.0);
        float3 c72 = float3(0.0, 0.1, 0.0);
        float3 c73 = float3(0.0, 0.1, 0.03);
        float3 c74 = float3(0.0, 0.02, 0.0);
        float3 c75 = float3(0.0, -0.03, 0.2);
        float3 c76 = float3(0.0, -0.03, -0.2);
        float3 c77 = float3(0.0, 0.02, 0.0);
        CurveHit h78 = CurveHit.start();
        h78 = no_diff(curveLine(h78, q70, c71, c72));
        h78 = no_diff(curveLine(h78, q70, c72, c73));
        h78 = no_diff(curveLine(h78, q70, c73, c74));
        h78 = no_diff(curveLine(h78, q70, c74, c75));
        h78 = no_diff(curveLine(h78, q70, c75, c76));
        h78 = no_diff(curveLine(h78, q70, c76, c77));
        R v79 = sdfWire<R>(q70, h78, 0.002, 0.002 * 1.0, 4u);
        float3 p80 = p69 - float3(0.0, -0.36, 0.0);
        R v81 = sdfBox<R>(p80, float3(0.02, 0.33, 0.21), 0.018, 7u);
        Frame f82 = mirrorAcross(p80, float3(0.0, 0.0, 1.0));
        R v83 = sdfBeam<R>(f82.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 7u);
        R v84 = f82.apply(v83);
        R v85 = R.opUnion(v81, v84);
        R v86 = R.opUnion(v79, v85);
        float3 p87 = p15 - float3(0.4, 0.0, 0.0);
        float3 q88 = p87;
        float3 c89 = float3(0.0, 0.07, 0.0);
        float3 c90 = float3(0.0, 0.1, 0.0);
        float3 c91 = float3(0.0, 0.1, 0.03);
        float3 c92 = float3(0.0, 0.02, 0.0);
        float3 c93 = float3(0.0, -0.03, 0.2);
        float3 c94 = float3(0.0, -0.03, -0.2);
        float3 c95 = float3(0.0, 0.02, 0.0);
        CurveHit h96 = CurveHit.start();
        h96 = no_diff(curveLine(h96, q88, c89, c90));
        h96 = no_diff(curveLine(h96, q88, c90, c91));
        h96 = no_diff(curveLine(h96, q88, c91, c92));
        h96 = no_diff(curveLine(h96, q88, c92, c93));
        h96 = no_diff(curveLine(h96, q88, c93, c94));
        h96 = no_diff(curveLine(h96, q88, c94, c95));
        R v97 = sdfWire<R>(q88, h96, 0.002, 0.002 * 1.0, 4u);
        float3 p98 = p87 - float3(0.0, -0.36, 0.0);
        R v99 = sdfBox<R>(p98, float3(0.02, 0.33, 0.21), 0.018, 8u);
        Frame f100 = mirrorAcross(p98, float3(0.0, 0.0, 1.0));
        R v101 = sdfBeam<R>(f100.p, float3(0.0, 0.3, 0.19), float3(0.0, -0.05, 0.28), float2(0.02, 0.05), 0.018, 8u);
        R v102 = f100.apply(v101);
        R v103 = R.opUnion(v99, v102);
        R v104 = R.opUnion(v97, v103);
        R v105 = R.opUnion(v33, v51);
        R v106 = R.opUnion(v105, v68);
        R v107 = R.opUnion(v106, v86);
        R v108 = R.opUnion(v107, v104);
        R v109 = R.opUnion(v6, v14);
        R v110 = R.opUnion(v109, v108);
        return v110;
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
