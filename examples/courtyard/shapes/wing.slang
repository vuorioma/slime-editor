// Generated from wing.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "glass" 3 "roof" (0 unused).
import sdf;

public struct SealWing : IShapeParts {
    public struct Params {
    }

    public static const uint kParts = 2;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == 0) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(24.0, 6.25, 4.0));
            Aabb b1 = b0.moved(float3(0.0, 5.75, 0.0));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.3, 2.65, 3.2));
            Aabb b3 = b2.moved(float3(10.0, 2.65, 0.0));
            Aabb b4 = b3.mirrored(true, false, false);
            Aabb b5 = b1.join(b4);
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.55, 0.75, 0.05));
            Aabb b7 = b6.moved(float3(0.0, 0.75, 0.0));
            Aabb b8 = Aabb.centered(float3(0.0), float3(1.1, 0.05, 1.1));
            Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
            Aabb b10 = b9.moved(float3(0.55, 1.5, 0.0));
            Aabb b11 = Aabb.centered(float3(0.0), float3(1.1, 0.05, 1.1));
            Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
            Aabb b13 = b12.moved(float3(-0.55, 1.5, 0.0));
            Aabb b14 = Aabb.centered(float3(0.0), float3(0.55, 0.95262796, 0.05));
            Aabb b15 = b14.moved(float3(0.0, 1.5, 0.0));
            Aabb b16 = overlap(b10, b13);
            Aabb b17 = overlap(b16, b15);
            Aabb b18 = b7.join(b17);
            Aabb b19 = b18.moved(float3(0.0, 6.9, -3.65));
            Aabb b20 = b19.grown(float3(5.0, 0.0, 0.0) * (float3(4.0, 1.0, 1.0) - 1.0) * 0.5);
            Aabb b21 = b20.moved(float3(10.0, 0.0, 0.0));
            Aabb b22 = b21.mirrored(true, false, false);
            Aabb b23 = b5.join(b22);
            return b23;
        }
        Aabb b0 = Aabb.centered(float3(0.0), float3(24.0, 0.225, 4.3));
        Aabb b1 = b0.moved(float3(0.0, 11.8, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(4.5, 2.5, 24.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = overlap(b2, b4);
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b7 = b6.moved(float3(0.0, 14.5, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.5, 1.75, 0.6));
        Aabb b9 = b8.moved(float3(12.0, 15.5, 1.5));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.8, 0.9, 1.2));
        Aabb b11 = b10.moved(float3(0.0, 13.9, -2.2));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.4, 0.35, 0.025));
        Aabb b13 = b12.moved(float3(0.0, 0.35, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.8, 0.025, 0.8));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b16 = b15.moved(float3(0.4, 0.7, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.8, 0.025, 0.8));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b19 = b18.moved(float3(-0.4, 0.7, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.4, 0.6928203, 0.025));
        Aabb b21 = b20.moved(float3(0.0, 0.7, 0.0));
        Aabb b22 = overlap(b16, b19);
        Aabb b23 = overlap(b22, b21);
        Aabb b24 = b13.join(b23);
        Aabb b25 = b24.moved(float3(0.0, 13.2, -3.25));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.95, 0.4, 1.3));
        Aabb b27 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b28 = b27.mirrored(true, false, false);
        Aabb b29 = overlap(b26, b28);
        Aabb b30 = b29.moved(float3(0.0, 15.2, -2.2));
        Aabb b31 = b11.join(b25);
        Aabb b32 = b31.join(b30);
        Aabb b33 = b32.grown(float3(10.0, 0.0, 0.0) * (float3(2.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b34 = b33.moved(float3(12.5, 0.0, 0.0));
        Aabb b35 = b9.join(b34);
        Aabb b36 = b35.mirrored(true, false, false);
        Aabb b37 = b1.join(b7);
        Aabb b38 = b37.join(b36);
        return b38;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == 0) {
            float3 p0 = p - float3(0.0, 5.75, 0.0);
            R v1 = sdfBox<R>(p0, float3(24.0, 6.25, 4.0), 0.0, 1u);
            float3 p2 = p - float3(0.0, 2.65, 0.0);
            R v3 = sdfBox<R>(p2, float3(19.0, 2.65, 3.2), 0.0, 1u);
            Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
            float3 p5 = f4.p - float3(10.0, 0.0, 0.0);
            float3 p6 = repeatCentered(p5, float3(5.0, 0.0, 0.0), float3(4.0, 1.0, 1.0));
            float3 p7 = p6 - float3(0.0, 0.0, -4.0);
            float3 p8 = p7 - float3(0.0, 1.3, 0.0);
            R v9 = sdfBox<R>(p8, float3(1.5, 1.3, 1.5), 0.0, 1u);
            float3 p10 = p7 - float3(1.5, 2.6, 0.0);
            Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
            R v12 = sdfCylinder<R>(f11.p, 3.0, 1.5, 0.0, 1u);
            R v13 = f11.apply(v12);
            float3 p14 = p7 - float3(-1.5, 2.6, 0.0);
            Frame f15 = rotated(p14, float3(1.0, 0.0, 0.0), 90.0);
            R v16 = sdfCylinder<R>(f15.p, 3.0, 1.5, 0.0, 1u);
            R v17 = f15.apply(v16);
            float3 p18 = p7 - float3(0.0, 2.6, 0.0);
            R v19 = sdfBox<R>(p18, float3(1.5, 2.598076, 1.5), 0.0, 1u);
            R v20 = R.opIntersect(v13, v17);
            R v21 = R.opIntersect(v20, v19);
            R v22 = R.opUnion(v9, v21);
            float3 p23 = p6 - float3(0.0, 6.9, -4.0);
            float3 p24 = p23 - float3(0.0, 0.75, 0.0);
            R v25 = sdfBox<R>(p24, float3(0.55, 0.75, 0.4), 0.0, 1u);
            float3 p26 = p23 - float3(0.55, 1.5, 0.0);
            Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
            R v28 = sdfCylinder<R>(f27.p, 1.1, 0.4, 0.0, 1u);
            R v29 = f27.apply(v28);
            float3 p30 = p23 - float3(-0.55, 1.5, 0.0);
            Frame f31 = rotated(p30, float3(1.0, 0.0, 0.0), 90.0);
            R v32 = sdfCylinder<R>(f31.p, 1.1, 0.4, 0.0, 1u);
            R v33 = f31.apply(v32);
            float3 p34 = p23 - float3(0.0, 1.5, 0.0);
            R v35 = sdfBox<R>(p34, float3(0.55, 0.95262796, 0.4), 0.0, 1u);
            R v36 = R.opIntersect(v29, v33);
            R v37 = R.opIntersect(v36, v35);
            R v38 = R.opUnion(v25, v37);
            R v39 = R.opUnion(v22, v38);
            R v40 = f4.apply(v39);
            R v41 = R.opUnion(v3, v40);
            R v42 = R.opSubtract(v1, v41);
            Frame f43 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
            float3 p44 = f43.p - float3(10.0, 2.65, 0.0);
            R v45 = sdfBox<R>(p44, float3(0.3, 2.65, 3.2), 0.0, 1u);
            float3 p46 = f43.p - float3(10.0, 0.0, 0.0);
            Frame f47 = rotated(p46, float3(0.0, 1.0, 0.0), 90.0);
            float3 p48 = f47.p - float3(0.0, 1.0, 0.0);
            R v49 = sdfBox<R>(p48, float3(0.8, 1.0, 0.5), 0.0, 1u);
            float3 p50 = f47.p - float3(0.8, 2.0, 0.0);
            Frame f51 = rotated(p50, float3(1.0, 0.0, 0.0), 90.0);
            R v52 = sdfCylinder<R>(f51.p, 1.6, 0.5, 0.0, 1u);
            R v53 = f51.apply(v52);
            float3 p54 = f47.p - float3(-0.8, 2.0, 0.0);
            Frame f55 = rotated(p54, float3(1.0, 0.0, 0.0), 90.0);
            R v56 = sdfCylinder<R>(f55.p, 1.6, 0.5, 0.0, 1u);
            R v57 = f55.apply(v56);
            float3 p58 = f47.p - float3(0.0, 2.0, 0.0);
            R v59 = sdfBox<R>(p58, float3(0.8, 1.3856406, 0.5), 0.0, 1u);
            R v60 = R.opIntersect(v53, v57);
            R v61 = R.opIntersect(v60, v59);
            R v62 = R.opUnion(v49, v61);
            R v63 = f47.apply(v62);
            R v64 = R.opSubtract(v45, v63);
            R v65 = f43.apply(v64);
            R v66 = R.opUnion(v42, v65);
            Frame f67 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
            float3 p68 = f67.p - float3(10.0, 0.0, 0.0);
            float3 p69 = repeatCentered(p68, float3(5.0, 0.0, 0.0), float3(4.0, 1.0, 1.0));
            float3 p70 = p69 - float3(0.0, 6.9, -3.65);
            float3 p71 = p70 - float3(0.0, 0.75, 0.0);
            R v72 = sdfBox<R>(p71, float3(0.55, 0.75, 0.05), 0.0, 2u);
            float3 p73 = p70 - float3(0.55, 1.5, 0.0);
            Frame f74 = rotated(p73, float3(1.0, 0.0, 0.0), 90.0);
            R v75 = sdfCylinder<R>(f74.p, 1.1, 0.05, 0.0, 2u);
            R v76 = f74.apply(v75);
            float3 p77 = p70 - float3(-0.55, 1.5, 0.0);
            Frame f78 = rotated(p77, float3(1.0, 0.0, 0.0), 90.0);
            R v79 = sdfCylinder<R>(f78.p, 1.1, 0.05, 0.0, 2u);
            R v80 = f78.apply(v79);
            float3 p81 = p70 - float3(0.0, 1.5, 0.0);
            R v82 = sdfBox<R>(p81, float3(0.55, 0.95262796, 0.05), 0.0, 2u);
            R v83 = R.opIntersect(v76, v80);
            R v84 = R.opIntersect(v83, v82);
            R v85 = R.opUnion(v72, v84);
            R v86 = f67.apply(v85);
            R v87 = R.opUnion(v66, v86);
            return v87;
        }
        float3 p0 = p - float3(0.0, 11.8, 0.0);
        R v1 = sdfBox<R>(p0, float3(24.0, 0.225, 4.3), 0.0, 1u);
        float3 p2 = p - float3(0.0, 14.5, 0.0);
        Frame f3 = rotated(p2, float3(0.0, 1.0, 0.0), 90.0);
        R v4 = sdfBox<R>(f3.p, float3(4.5, 2.5, 24.0), 0.0, 3u);
        Frame f5 = mirrorAcross(f3.p, float3(1.0, 0.0, 0.0));
        R v6 = sdfPlane<R>(f5.p, float3(0.7432941, 0.66896474, 0.0), 1.6724118, 3u);
        R v7 = f5.apply(v6);
        R v8 = R.opIntersect(v4, v7);
        R v9 = f3.apply(v8);
        Frame f10 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p11 = f10.p - float3(12.0, 15.5, 1.5);
        R v12 = sdfBox<R>(p11, float3(0.5, 1.75, 0.6), 0.0, 1u);
        float3 p13 = f10.p - float3(12.5, 0.0, 0.0);
        float3 p14 = repeatCentered(p13, float3(10.0, 0.0, 0.0), float3(2.0, 1.0, 1.0));
        float3 p15 = p14 - float3(0.0, 13.9, -2.2);
        R v16 = sdfBox<R>(p15, float3(0.8, 0.9, 1.2), 0.0, 1u);
        float3 p17 = p14 - float3(0.0, 13.2, -3.4);
        float3 p18 = p17 - float3(0.0, 0.35, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.4, 0.35, 0.3), 0.0, 1u);
        float3 p20 = p17 - float3(0.4, 0.7, 0.0);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), 90.0);
        R v22 = sdfCylinder<R>(f21.p, 0.8, 0.3, 0.0, 1u);
        R v23 = f21.apply(v22);
        float3 p24 = p17 - float3(-0.4, 0.7, 0.0);
        Frame f25 = rotated(p24, float3(1.0, 0.0, 0.0), 90.0);
        R v26 = sdfCylinder<R>(f25.p, 0.8, 0.3, 0.0, 1u);
        R v27 = f25.apply(v26);
        float3 p28 = p17 - float3(0.0, 0.7, 0.0);
        R v29 = sdfBox<R>(p28, float3(0.4, 0.6928203, 0.3), 0.0, 1u);
        R v30 = R.opIntersect(v23, v27);
        R v31 = R.opIntersect(v30, v29);
        R v32 = R.opUnion(v19, v31);
        R v33 = R.opSubtract(v16, v32);
        float3 p34 = p14 - float3(0.0, 13.2, -3.25);
        float3 p35 = p34 - float3(0.0, 0.35, 0.0);
        R v36 = sdfBox<R>(p35, float3(0.4, 0.35, 0.025), 0.0, 2u);
        float3 p37 = p34 - float3(0.4, 0.7, 0.0);
        Frame f38 = rotated(p37, float3(1.0, 0.0, 0.0), 90.0);
        R v39 = sdfCylinder<R>(f38.p, 0.8, 0.025, 0.0, 2u);
        R v40 = f38.apply(v39);
        float3 p41 = p34 - float3(-0.4, 0.7, 0.0);
        Frame f42 = rotated(p41, float3(1.0, 0.0, 0.0), 90.0);
        R v43 = sdfCylinder<R>(f42.p, 0.8, 0.025, 0.0, 2u);
        R v44 = f42.apply(v43);
        float3 p45 = p34 - float3(0.0, 0.7, 0.0);
        R v46 = sdfBox<R>(p45, float3(0.4, 0.6928203, 0.025), 0.0, 2u);
        R v47 = R.opIntersect(v40, v44);
        R v48 = R.opIntersect(v47, v46);
        R v49 = R.opUnion(v36, v48);
        float3 p50 = p14 - float3(0.0, 15.2, -2.2);
        R v51 = sdfBox<R>(p50, float3(0.95, 0.4, 1.3), 0.0, 3u);
        Frame f52 = mirrorAcross(p50, float3(1.0, 0.0, 0.0));
        R v53 = sdfPlane<R>(f52.p, float3(0.6441358, 0.7649112, 0.0), 0.30596447, 3u);
        R v54 = f52.apply(v53);
        R v55 = R.opIntersect(v51, v54);
        R v56 = R.opUnion(v33, v49);
        R v57 = R.opUnion(v56, v55);
        R v58 = R.opUnion(v12, v57);
        R v59 = f10.apply(v58);
        R v60 = R.opUnion(v1, v9);
        R v61 = R.opUnion(v60, v59);
        return v61;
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
