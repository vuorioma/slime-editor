// Generated from owl.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "branch" 2 "feather" 3 "face" 4 "eye" 5 "pupil" 6 "beak" (0 unused).
import sdf;

public struct SlimeOwl : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(-0.25, 0.025, 0.0), float3(0.25, 0.03, 0.02), 0.025);
        Aabb b1 = b0.grown(float3(abs(0.003)));
        Aabb b2 = Aabb(float3(-0.08, -0.08, 0.0), float3(0.08, 1.7320508 * (0.08 - 0.05) + 0.05, 0.0));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = b4.moved(float3(0.0, 0.1, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b7 = Aabb(min(b6.lo * float3(0.35, 1.0, 0.8), b6.hi * float3(0.35, 1.0, 0.8)), max(b6.lo * float3(0.35, 1.0, 0.8), b6.hi * float3(0.35, 1.0, 0.8)));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 8.0));
        Aabb b9 = b8.moved(float3(0.065, 0.11, -0.01));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb.centered(float3(0.0), float3(max(0.02, 0.0), 0.025, max(0.02, 0.0)));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), -20.0));
        Aabb b13 = b12.moved(float3(0.04, 0.235, 0.0));
        Aabb b14 = b13.mirrored(true, false, false);
        Aabb b15 = b5.join(b10);
        Aabb b16 = b15.join(b14);
        Aabb b17 = b16.grown(float3(0.02 * 0.25));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 1.0, 0.4), b18.hi * float3(1.0, 1.0, 0.4)), max(b18.lo * float3(1.0, 1.0, 0.4), b18.hi * float3(1.0, 1.0, 0.4)));
        Aabb b20 = b19.moved(float3(0.03, 0.18, 0.055));
        Aabb b21 = b20.mirrored(true, false, false);
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b23 = b22.moved(float3(0.03, 0.18, 0.068));
        Aabb b24 = b23.mirrored(true, false, false);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.007));
        Aabb b26 = b25.moved(float3(0.03, 0.18, 0.083));
        Aabb b27 = b26.mirrored(true, false, false);
        Aabb b28 = Aabb.centered(float3(0.0), float3(max(0.01, 0.0), 0.0125, max(0.01, 0.0)));
        Aabb b29 = b28.turned(rotationAbout(float3(1.0, 0.0, 0.0), 160.0));
        Aabb b30 = b29.moved(float3(0.0, 0.155, 0.078));
        float3 c31 = float3(0.03, 0.0, 0.02);
        float3 c32 = float3(0.03, -0.01, 0.035);
        float3 c33 = float3(0.03, -0.03, 0.03);
        Aabb b34 = Aabb.around(c31, c33, 0.0).join(Aabb.around(c32, c32, 0.0));
        Aabb b35 = b34.grown(float3((0.003 * max(1.0, 0.6667))));
        Aabb b36 = b35.grown(float3(0.012, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b37 = b36.mirrored(true, false, false);
        Aabb b38 = b17.join(b21);
        Aabb b39 = b38.join(b24);
        Aabb b40 = b39.join(b27);
        Aabb b41 = b40.join(b30);
        Aabb b42 = b41.join(b37);
        Aabb b43 = b42.moved(float3(0.0, 0.05, 0.0));
        Aabb b44 = b1.join(b43);
        return b44;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(-0.25, 0.025, 0.0), float3(0.25, 0.03, 0.02), 0.025, 0.008, 1u);
        R v1 = withNoise3(v0, p, 0.003, 30.0, 1, noise3Factor(0.003, 30.0, 1));
        float3 p2 = p - float3(0.0, 0.05, 0.0);
        float3 p3 = p2 - float3(0.0, 0.1, 0.0);
        Frame f4 = revolved(p3, 0.0);
        R v5 = sdfEgg<R>(f4.p, 0.08, 0.05, 2u);
        R v6 = f4.apply(v5);
        Frame f7 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p8 = f7.p - float3(0.065, 0.11, -0.01);
        Frame f9 = rotated(p8, float3(0.0, 0.0, 1.0), 8.0);
        Frame f10 = scaledUneven(f9.p, float3(0.35, 1.0, 0.8));
        R v11 = sdfSphere<R>(f10.p, 0.08, 2u);
        R v12 = f10.apply(v11);
        R v13 = f9.apply(v12);
        R v14 = f7.apply(v13);
        Frame f15 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p16 = f15.p - float3(0.04, 0.235, 0.0);
        Frame f17 = rotated(p16, float3(0.0, 0.0, 1.0), -20.0);
        R v18 = sdfCone<R>(f17.p, 0.025, 0.02, 0.0, 2u);
        R v19 = f17.apply(v18);
        R v20 = f15.apply(v19);
        R v21 = R.opSmoothUnion(v6, v14, 0.02);
        R v22 = R.opSmoothUnion(v21, v20, 0.02);
        Frame f23 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p24 = f23.p - float3(0.03, 0.18, 0.055);
        Frame f25 = scaledUneven(p24, float3(1.0, 1.0, 0.4));
        R v26 = sdfSphere<R>(f25.p, 0.035, 3u);
        R v27 = f25.apply(v26);
        R v28 = f23.apply(v27);
        Frame f29 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p30 = f29.p - float3(0.03, 0.18, 0.068);
        R v31 = sdfSphere<R>(p30, 0.016, 4u);
        R v32 = f29.apply(v31);
        Frame f33 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p34 = f33.p - float3(0.03, 0.18, 0.083);
        R v35 = sdfSphere<R>(p34, 0.007, 5u);
        R v36 = f33.apply(v35);
        float3 p37 = p2 - float3(0.0, 0.155, 0.078);
        Frame f38 = rotated(p37, float3(1.0, 0.0, 0.0), 160.0);
        R v39 = sdfCone<R>(f38.p, 0.0125, 0.01, 0.0, 6u);
        R v40 = f38.apply(v39);
        Frame f41 = mirrorAcross(p2, float3(1.0, 0.0, 0.0));
        float3 p42 = repeatCentered(f41.p, float3(0.012, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        float3 q43 = p42;
        float3 c44 = float3(0.03, 0.0, 0.02);
        float3 c45 = float3(0.03, -0.01, 0.035);
        float3 c46 = float3(0.03, -0.03, 0.03);
        CurveHit h47 = CurveHit.start();
        h47 = no_diff(curveQuadratic(h47, q43, c44, c45, c46));
        R v48 = sdfWire<R>(q43, h47, 0.003, 0.003 * 0.6667, 6u);
        R v49 = f41.apply(v48);
        R v50 = R.opUnion(v22, v28);
        R v51 = R.opUnion(v50, v32);
        R v52 = R.opUnion(v51, v36);
        R v53 = R.opUnion(v52, v40);
        R v54 = R.opUnion(v53, v49);
        R v55 = R.opUnion(v1, v54);
        return v55;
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
