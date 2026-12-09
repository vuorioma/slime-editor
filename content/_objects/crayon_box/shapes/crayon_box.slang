// Generated from crayon_box.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "carton" 2 "red" 3 "paper" 4 "orange" 5 "yellow" 6 "green" 7 "blue" 8 "violet" 9 "brown" 10 "black" (0 unused).
import sdf;

public struct SlimeCrayonBox : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.045, 0.04, 0.011));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b3 = b2.moved(float3(0.0, 0.04, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b5 = b4.moved(float3(0.0, 0.084, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b8 = b7.moved(float3(0.0, 0.035, 0.0));
        Aabb b9 = b6.join(b8);
        Aabb b10 = b9.moved(float3(-0.0368, 0.002, -0.003));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b12 = b11.moved(float3(0.0, 0.04, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b14 = b13.moved(float3(0.0, 0.084, 0.0));
        Aabb b15 = b12.join(b14);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b17 = b16.moved(float3(0.0, 0.035, 0.0));
        Aabb b18 = b15.join(b17);
        Aabb b19 = b18.moved(float3(-0.0263, 0.006, 0.003));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b21 = b20.moved(float3(0.0, 0.04, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b23 = b22.moved(float3(0.0, 0.084, 0.0));
        Aabb b24 = b21.join(b23);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b26 = b25.moved(float3(0.0, 0.035, 0.0));
        Aabb b27 = b24.join(b26);
        Aabb b28 = b27.moved(float3(-0.0158, 0.002, -0.003));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b30 = b29.moved(float3(0.0, 0.04, 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b32 = b31.moved(float3(0.0, 0.084, 0.0));
        Aabb b33 = b30.join(b32);
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b35 = b34.moved(float3(0.0, 0.035, 0.0));
        Aabb b36 = b33.join(b35);
        Aabb b37 = b36.moved(float3(-0.0053, 0.006, 0.003));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b39 = b38.moved(float3(0.0, 0.04, 0.0));
        Aabb b40 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b41 = b40.moved(float3(0.0, 0.084, 0.0));
        Aabb b42 = b39.join(b41);
        Aabb b43 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b44 = b43.moved(float3(0.0, 0.035, 0.0));
        Aabb b45 = b42.join(b44);
        Aabb b46 = b45.moved(float3(0.0052, 0.002, -0.003));
        Aabb b47 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b48 = b47.moved(float3(0.0, 0.04, 0.0));
        Aabb b49 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b50 = b49.moved(float3(0.0, 0.084, 0.0));
        Aabb b51 = b48.join(b50);
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b53 = b52.moved(float3(0.0, 0.035, 0.0));
        Aabb b54 = b51.join(b53);
        Aabb b55 = b54.moved(float3(0.0157, 0.006, 0.003));
        Aabb b56 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b57 = b56.moved(float3(0.0, 0.04, 0.0));
        Aabb b58 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b59 = b58.moved(float3(0.0, 0.084, 0.0));
        Aabb b60 = b57.join(b59);
        Aabb b61 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b62 = b61.moved(float3(0.0, 0.035, 0.0));
        Aabb b63 = b60.join(b62);
        Aabb b64 = b63.moved(float3(0.0262, 0.002, -0.003));
        Aabb b65 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b66 = b65.moved(float3(0.0, 0.04, 0.0));
        Aabb b67 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b68 = b67.moved(float3(0.0, 0.084, 0.0));
        Aabb b69 = b66.join(b68);
        Aabb b70 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b71 = b70.moved(float3(0.0, 0.035, 0.0));
        Aabb b72 = b69.join(b71);
        Aabb b73 = b72.moved(float3(0.0367, 0.006, 0.003));
        Aabb b74 = Aabb.centered(float3(0.0), float3(0.0045, 0.04, 0.0045));
        Aabb b75 = b74.moved(float3(0.0, 0.04, 0.0));
        Aabb b76 = Aabb.centered(float3(0.0), float3(max(0.0045, 0.0012), 0.004, max(0.0045, 0.0012)));
        Aabb b77 = b76.moved(float3(0.0, 0.084, 0.0));
        Aabb b78 = b75.join(b77);
        Aabb b79 = Aabb.centered(float3(0.0), float3(0.0047, 0.0275, 0.0047));
        Aabb b80 = b79.moved(float3(0.0, 0.035, 0.0));
        Aabb b81 = b78.join(b80);
        Aabb b82 = b81.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b83 = b82.turned(rotationAbout(float3(0.0, 1.0, 0.0), 15.0));
        Aabb b84 = b83.moved(float3(0.01, 0.0045, 0.04));
        Aabb b85 = b1.join(b10);
        Aabb b86 = b85.join(b19);
        Aabb b87 = b86.join(b28);
        Aabb b88 = b87.join(b37);
        Aabb b89 = b88.join(b46);
        Aabb b90 = b89.join(b55);
        Aabb b91 = b90.join(b64);
        Aabb b92 = b91.join(b73);
        Aabb b93 = b92.join(b84);
        return b93;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.045, 0.04, 0.011), 0.002, 1u);
        float3 p2 = p - float3(0.0, 0.05, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.043, 0.04, 0.009), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(-0.0368, 0.002, -0.003);
        float3 p6 = p5 - float3(0.0, 0.04, 0.0);
        R v7 = sdfCylinder<R>(p6, 0.0045, 0.04, 0.0, 2u);
        float3 p8 = p5 - float3(0.0, 0.084, 0.0);
        R v9 = sdfCone<R>(p8, 0.004, 0.0045, 0.0012, 2u);
        R v10 = R.opUnion(v7, v9);
        float3 p11 = p5 - float3(0.0, 0.035, 0.0);
        R v12 = sdfCylinder<R>(p11, 0.0047, 0.0275, 0.0, 3u);
        R v13 = R.opUnion(v10, v12);
        float3 p14 = p - float3(-0.0263, 0.006, 0.003);
        float3 p15 = p14 - float3(0.0, 0.04, 0.0);
        R v16 = sdfCylinder<R>(p15, 0.0045, 0.04, 0.0, 4u);
        float3 p17 = p14 - float3(0.0, 0.084, 0.0);
        R v18 = sdfCone<R>(p17, 0.004, 0.0045, 0.0012, 4u);
        R v19 = R.opUnion(v16, v18);
        float3 p20 = p14 - float3(0.0, 0.035, 0.0);
        R v21 = sdfCylinder<R>(p20, 0.0047, 0.0275, 0.0, 3u);
        R v22 = R.opUnion(v19, v21);
        float3 p23 = p - float3(-0.0158, 0.002, -0.003);
        float3 p24 = p23 - float3(0.0, 0.04, 0.0);
        R v25 = sdfCylinder<R>(p24, 0.0045, 0.04, 0.0, 5u);
        float3 p26 = p23 - float3(0.0, 0.084, 0.0);
        R v27 = sdfCone<R>(p26, 0.004, 0.0045, 0.0012, 5u);
        R v28 = R.opUnion(v25, v27);
        float3 p29 = p23 - float3(0.0, 0.035, 0.0);
        R v30 = sdfCylinder<R>(p29, 0.0047, 0.0275, 0.0, 3u);
        R v31 = R.opUnion(v28, v30);
        float3 p32 = p - float3(-0.0053, 0.006, 0.003);
        float3 p33 = p32 - float3(0.0, 0.04, 0.0);
        R v34 = sdfCylinder<R>(p33, 0.0045, 0.04, 0.0, 6u);
        float3 p35 = p32 - float3(0.0, 0.084, 0.0);
        R v36 = sdfCone<R>(p35, 0.004, 0.0045, 0.0012, 6u);
        R v37 = R.opUnion(v34, v36);
        float3 p38 = p32 - float3(0.0, 0.035, 0.0);
        R v39 = sdfCylinder<R>(p38, 0.0047, 0.0275, 0.0, 3u);
        R v40 = R.opUnion(v37, v39);
        float3 p41 = p - float3(0.0052, 0.002, -0.003);
        float3 p42 = p41 - float3(0.0, 0.04, 0.0);
        R v43 = sdfCylinder<R>(p42, 0.0045, 0.04, 0.0, 7u);
        float3 p44 = p41 - float3(0.0, 0.084, 0.0);
        R v45 = sdfCone<R>(p44, 0.004, 0.0045, 0.0012, 7u);
        R v46 = R.opUnion(v43, v45);
        float3 p47 = p41 - float3(0.0, 0.035, 0.0);
        R v48 = sdfCylinder<R>(p47, 0.0047, 0.0275, 0.0, 3u);
        R v49 = R.opUnion(v46, v48);
        float3 p50 = p - float3(0.0157, 0.006, 0.003);
        float3 p51 = p50 - float3(0.0, 0.04, 0.0);
        R v52 = sdfCylinder<R>(p51, 0.0045, 0.04, 0.0, 8u);
        float3 p53 = p50 - float3(0.0, 0.084, 0.0);
        R v54 = sdfCone<R>(p53, 0.004, 0.0045, 0.0012, 8u);
        R v55 = R.opUnion(v52, v54);
        float3 p56 = p50 - float3(0.0, 0.035, 0.0);
        R v57 = sdfCylinder<R>(p56, 0.0047, 0.0275, 0.0, 3u);
        R v58 = R.opUnion(v55, v57);
        float3 p59 = p - float3(0.0262, 0.002, -0.003);
        float3 p60 = p59 - float3(0.0, 0.04, 0.0);
        R v61 = sdfCylinder<R>(p60, 0.0045, 0.04, 0.0, 9u);
        float3 p62 = p59 - float3(0.0, 0.084, 0.0);
        R v63 = sdfCone<R>(p62, 0.004, 0.0045, 0.0012, 9u);
        R v64 = R.opUnion(v61, v63);
        float3 p65 = p59 - float3(0.0, 0.035, 0.0);
        R v66 = sdfCylinder<R>(p65, 0.0047, 0.0275, 0.0, 3u);
        R v67 = R.opUnion(v64, v66);
        float3 p68 = p - float3(0.0367, 0.006, 0.003);
        float3 p69 = p68 - float3(0.0, 0.04, 0.0);
        R v70 = sdfCylinder<R>(p69, 0.0045, 0.04, 0.0, 10u);
        float3 p71 = p68 - float3(0.0, 0.084, 0.0);
        R v72 = sdfCone<R>(p71, 0.004, 0.0045, 0.0012, 10u);
        R v73 = R.opUnion(v70, v72);
        float3 p74 = p68 - float3(0.0, 0.035, 0.0);
        R v75 = sdfCylinder<R>(p74, 0.0047, 0.0275, 0.0, 3u);
        R v76 = R.opUnion(v73, v75);
        float3 p77 = p - float3(0.01, 0.0045, 0.04);
        Frame f78 = rotated(p77, float3(0.0, 1.0, 0.0), 15.0);
        Frame f79 = rotated(f78.p, float3(0.0, 0.0, 1.0), -90.0);
        float3 p80 = f79.p - float3(0.0, 0.04, 0.0);
        R v81 = sdfCylinder<R>(p80, 0.0045, 0.04, 0.0, 7u);
        float3 p82 = f79.p - float3(0.0, 0.084, 0.0);
        R v83 = sdfCone<R>(p82, 0.004, 0.0045, 0.0012, 7u);
        R v84 = R.opUnion(v81, v83);
        float3 p85 = f79.p - float3(0.0, 0.035, 0.0);
        R v86 = sdfCylinder<R>(p85, 0.0047, 0.0275, 0.0, 3u);
        R v87 = R.opUnion(v84, v86);
        R v88 = f79.apply(v87);
        R v89 = f78.apply(v88);
        R v90 = R.opUnion(v4, v13);
        R v91 = R.opUnion(v90, v22);
        R v92 = R.opUnion(v91, v31);
        R v93 = R.opUnion(v92, v40);
        R v94 = R.opUnion(v93, v49);
        R v95 = R.opUnion(v94, v58);
        R v96 = R.opUnion(v95, v67);
        R v97 = R.opUnion(v96, v76);
        R v98 = R.opUnion(v97, v89);
        return v98;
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
