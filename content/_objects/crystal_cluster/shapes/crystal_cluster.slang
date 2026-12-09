// Generated from crystal_cluster.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rock" 2 "crystal" (0 unused).
import sdf;

public struct SlimeCrystalCluster : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.24));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.5, 1.0), b0.hi * float3(1.0, 0.5, 1.0)), max(b0.lo * float3(1.0, 0.5, 1.0), b0.hi * float3(1.0, 0.5, 1.0)));
        Aabb b2 = b1.grown(float3(abs(0.02)));
        Aabb b3 = b2.moved(float3(0.0, 0.06, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.0405 * 1.15470054, 0.225, 0.0405));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.0405, 0.027, 0.0405));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b7 = b6.moved(float3(0.0, 0.225, 0.0));
        Aabb b8 = b4.join(b7);
        Aabb b9 = b8.moved(float3(0.0, 0.225, 0.0));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), -5.0));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.0288 * 1.15470054, 0.16, 0.0288));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.0288, 0.0192, 0.0288));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b15 = b14.moved(float3(0.0, 0.16, 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = b16.moved(float3(0.0, 0.16, 0.0));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 40.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.0234 * 1.15470054, 0.13, 0.0234));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.0234, 0.0156, 0.0234));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b23 = b22.moved(float3(0.0, 0.13, 0.0));
        Aabb b24 = b20.join(b23);
        Aabb b25 = b24.moved(float3(0.0, 0.13, 0.0));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 1.0, 0.0), 110.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.0324 * 1.15470054, 0.18, 0.0324));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.0324, 0.0216, 0.0324));
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b31 = b30.moved(float3(0.0, 0.18, 0.0));
        Aabb b32 = b28.join(b31);
        Aabb b33 = b32.moved(float3(0.0, 0.18, 0.0));
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 0.0, 1.0), -28.0));
        Aabb b35 = b34.turned(rotationAbout(float3(0.0, 1.0, 0.0), 170.0));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.0198 * 1.15470054, 0.11, 0.0198));
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.0198, 0.0132, 0.0198));
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b39 = b38.moved(float3(0.0, 0.11, 0.0));
        Aabb b40 = b36.join(b39);
        Aabb b41 = b40.moved(float3(0.0, 0.11, 0.0));
        Aabb b42 = b41.turned(rotationAbout(float3(0.0, 0.0, 1.0), -40.0));
        Aabb b43 = b42.turned(rotationAbout(float3(0.0, 1.0, 0.0), 230.0));
        Aabb b44 = Aabb.centered(float3(0.0), float3(0.027 * 1.15470054, 0.15, 0.027));
        Aabb b45 = Aabb.centered(float3(0.0), float3(0.027, 0.018, 0.027));
        Aabb b46 = b45.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b47 = b46.moved(float3(0.0, 0.15, 0.0));
        Aabb b48 = b44.join(b47);
        Aabb b49 = b48.moved(float3(0.0, 0.15, 0.0));
        Aabb b50 = b49.turned(rotationAbout(float3(0.0, 0.0, 1.0), -32.0));
        Aabb b51 = b50.turned(rotationAbout(float3(0.0, 1.0, 0.0), 290.0));
        Aabb b52 = Aabb.centered(float3(0.0), float3(0.0162 * 1.15470054, 0.09, 0.0162));
        Aabb b53 = Aabb.centered(float3(0.0), float3(0.0162, 0.0108, 0.0162));
        Aabb b54 = b53.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b55 = b54.moved(float3(0.0, 0.09, 0.0));
        Aabb b56 = b52.join(b55);
        Aabb b57 = b56.moved(float3(0.0, 0.09, 0.0));
        Aabb b58 = b57.turned(rotationAbout(float3(0.0, 0.0, 1.0), -45.0));
        Aabb b59 = b58.turned(rotationAbout(float3(0.0, 1.0, 0.0), 330.0));
        Aabb b60 = b11.join(b19);
        Aabb b61 = b60.join(b27);
        Aabb b62 = b61.join(b35);
        Aabb b63 = b62.join(b43);
        Aabb b64 = b63.join(b51);
        Aabb b65 = b64.join(b59);
        Aabb b66 = b65.moved(float3(0.0, 0.05, 0.0));
        Aabb b67 = b3.join(b66);
        return b67;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.06, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.5, 1.0));
        R v2 = sdfSphere<R>(f1.p, 0.24, 1u);
        R v3 = f1.apply(v2);
        R v4 = withNoise3(v3, p0, 0.02, 6.0, 2, noise3Factor(0.02, 6.0, 2));
        float3 p5 = p - float3(0.0, 0.05, 0.0);
        Frame f6 = rotated(p5, float3(0.0, 1.0, 0.0), 0.0);
        Frame f7 = rotated(f6.p, float3(0.0, 0.0, 1.0), -5.0);
        float3 p8 = f7.p - float3(0.0, 0.225, 0.0);
        R v9 = sdfHexPrism<R>(p8, 0.0405, 0.225, 2u);
        float3 p10 = p8 - float3(0.0, 0.225, 0.0);
        Frame f11 = rotated(p10, float3(0.0, 1.0, 0.0), 30.0);
        R v12 = sdfPyramid<R>(f11.p, 0.0405, 0.027, 2u);
        R v13 = f11.apply(v12);
        R v14 = R.opUnion(v9, v13);
        R v15 = f7.apply(v14);
        R v16 = f6.apply(v15);
        Frame f17 = rotated(p5, float3(0.0, 1.0, 0.0), 40.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), -30.0);
        float3 p19 = f18.p - float3(0.0, 0.16, 0.0);
        R v20 = sdfHexPrism<R>(p19, 0.0288, 0.16, 2u);
        float3 p21 = p19 - float3(0.0, 0.16, 0.0);
        Frame f22 = rotated(p21, float3(0.0, 1.0, 0.0), 30.0);
        R v23 = sdfPyramid<R>(f22.p, 0.0288, 0.0192, 2u);
        R v24 = f22.apply(v23);
        R v25 = R.opUnion(v20, v24);
        R v26 = f18.apply(v25);
        R v27 = f17.apply(v26);
        Frame f28 = rotated(p5, float3(0.0, 1.0, 0.0), 110.0);
        Frame f29 = rotated(f28.p, float3(0.0, 0.0, 1.0), -35.0);
        float3 p30 = f29.p - float3(0.0, 0.13, 0.0);
        R v31 = sdfHexPrism<R>(p30, 0.0234, 0.13, 2u);
        float3 p32 = p30 - float3(0.0, 0.13, 0.0);
        Frame f33 = rotated(p32, float3(0.0, 1.0, 0.0), 30.0);
        R v34 = sdfPyramid<R>(f33.p, 0.0234, 0.0156, 2u);
        R v35 = f33.apply(v34);
        R v36 = R.opUnion(v31, v35);
        R v37 = f29.apply(v36);
        R v38 = f28.apply(v37);
        Frame f39 = rotated(p5, float3(0.0, 1.0, 0.0), 170.0);
        Frame f40 = rotated(f39.p, float3(0.0, 0.0, 1.0), -28.0);
        float3 p41 = f40.p - float3(0.0, 0.18, 0.0);
        R v42 = sdfHexPrism<R>(p41, 0.0324, 0.18, 2u);
        float3 p43 = p41 - float3(0.0, 0.18, 0.0);
        Frame f44 = rotated(p43, float3(0.0, 1.0, 0.0), 30.0);
        R v45 = sdfPyramid<R>(f44.p, 0.0324, 0.0216, 2u);
        R v46 = f44.apply(v45);
        R v47 = R.opUnion(v42, v46);
        R v48 = f40.apply(v47);
        R v49 = f39.apply(v48);
        Frame f50 = rotated(p5, float3(0.0, 1.0, 0.0), 230.0);
        Frame f51 = rotated(f50.p, float3(0.0, 0.0, 1.0), -40.0);
        float3 p52 = f51.p - float3(0.0, 0.11, 0.0);
        R v53 = sdfHexPrism<R>(p52, 0.0198, 0.11, 2u);
        float3 p54 = p52 - float3(0.0, 0.11, 0.0);
        Frame f55 = rotated(p54, float3(0.0, 1.0, 0.0), 30.0);
        R v56 = sdfPyramid<R>(f55.p, 0.0198, 0.0132, 2u);
        R v57 = f55.apply(v56);
        R v58 = R.opUnion(v53, v57);
        R v59 = f51.apply(v58);
        R v60 = f50.apply(v59);
        Frame f61 = rotated(p5, float3(0.0, 1.0, 0.0), 290.0);
        Frame f62 = rotated(f61.p, float3(0.0, 0.0, 1.0), -32.0);
        float3 p63 = f62.p - float3(0.0, 0.15, 0.0);
        R v64 = sdfHexPrism<R>(p63, 0.027, 0.15, 2u);
        float3 p65 = p63 - float3(0.0, 0.15, 0.0);
        Frame f66 = rotated(p65, float3(0.0, 1.0, 0.0), 30.0);
        R v67 = sdfPyramid<R>(f66.p, 0.027, 0.018, 2u);
        R v68 = f66.apply(v67);
        R v69 = R.opUnion(v64, v68);
        R v70 = f62.apply(v69);
        R v71 = f61.apply(v70);
        Frame f72 = rotated(p5, float3(0.0, 1.0, 0.0), 330.0);
        Frame f73 = rotated(f72.p, float3(0.0, 0.0, 1.0), -45.0);
        float3 p74 = f73.p - float3(0.0, 0.09, 0.0);
        R v75 = sdfHexPrism<R>(p74, 0.0162, 0.09, 2u);
        float3 p76 = p74 - float3(0.0, 0.09, 0.0);
        Frame f77 = rotated(p76, float3(0.0, 1.0, 0.0), 30.0);
        R v78 = sdfPyramid<R>(f77.p, 0.0162, 0.0108, 2u);
        R v79 = f77.apply(v78);
        R v80 = R.opUnion(v75, v79);
        R v81 = f73.apply(v80);
        R v82 = f72.apply(v81);
        R v83 = R.opUnion(v16, v27);
        R v84 = R.opUnion(v83, v38);
        R v85 = R.opUnion(v84, v49);
        R v86 = R.opUnion(v85, v60);
        R v87 = R.opUnion(v86, v71);
        R v88 = R.opUnion(v87, v82);
        R v89 = R.opUnion(v4, v88);
        return v89;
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
