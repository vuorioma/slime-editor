// Generated from grapes.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "grape" 2 "stem" (0 unused).
import sdf;

public struct SlimeGrapes : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.15, 1.0), b0.hi * float3(1.0, 1.15, 1.0)), max(b0.lo * float3(1.0, 1.15, 1.0), b0.hi * float3(1.0, 1.15, 1.0)));
        Aabb b2 = b1.moved(float3(0.035, 0.0, 0.0));
        Aabb b3 = b2.aroundY();
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b5 = b4.moved(float3(0.0, 0.0, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b7 = Aabb(min(b6.lo * float3(1.0, 1.15, 1.0), b6.hi * float3(1.0, 1.15, 1.0)), max(b6.lo * float3(1.0, 1.15, 1.0), b6.hi * float3(1.0, 1.15, 1.0)));
        Aabb b8 = b7.moved(float3(0.029, 0.0, 0.0));
        Aabb b9 = b8.aroundY();
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 1.0, 0.0), 23.0));
        Aabb b11 = b10.moved(float3(0.0, -0.025, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 1.15, 1.0), b12.hi * float3(1.0, 1.15, 1.0)), max(b12.lo * float3(1.0, 1.15, 1.0), b12.hi * float3(1.0, 1.15, 1.0)));
        Aabb b14 = b13.moved(float3(0.023, 0.0, 0.0));
        Aabb b15 = b14.aroundY();
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), 46.0));
        Aabb b17 = b16.moved(float3(0.0, -0.05, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 1.15, 1.0), b18.hi * float3(1.0, 1.15, 1.0)), max(b18.lo * float3(1.0, 1.15, 1.0), b18.hi * float3(1.0, 1.15, 1.0)));
        Aabb b20 = b19.moved(float3(0.017, 0.0, 0.0));
        Aabb b21 = b20.aroundY();
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 69.0));
        Aabb b23 = b22.moved(float3(0.0, -0.075, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b25 = Aabb(min(b24.lo * float3(1.0, 1.15, 1.0), b24.hi * float3(1.0, 1.15, 1.0)), max(b24.lo * float3(1.0, 1.15, 1.0), b24.hi * float3(1.0, 1.15, 1.0)));
        Aabb b26 = b25.moved(float3(0.011, 0.0, 0.0));
        Aabb b27 = b26.aroundY();
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 1.0, 0.0), 92.0));
        Aabb b29 = b28.moved(float3(0.0, -0.1, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b31 = b30.moved(float3(0.0, -0.13, 0.0));
        Aabb b32 = b5.join(b11);
        Aabb b33 = b32.join(b17);
        Aabb b34 = b33.join(b23);
        Aabb b35 = b34.join(b29);
        Aabb b36 = b35.join(b31);
        Aabb b37 = Aabb.around(float3(0.0, 0.02, 0.0), float3(0.0, -0.11, 0.0), 0.0025);
        float3 c38 = float3(0.0, 0.02, 0.0);
        float3 c39 = float3(0.0, 0.04, 0.0);
        float3 c40 = float3(0.01, 0.05, 0.0);
        Aabb b41 = Aabb.around(c38, c40, 0.0).join(Aabb.around(c39, c39, 0.0));
        Aabb b42 = b41.grown(float3((0.003 * max(1.0, 0.6667))));
        Aabb b43 = b37.join(b42);
        Aabb b44 = b36.join(b43);
        Aabb b45 = b44.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b46 = b45.moved(float3(0.0, 0.045, 0.0));
        return b46;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.045, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        float3 p2 = f1.p - float3(0.0, 0.0, 0.0);
        Frame f3 = rotated(p2, float3(0.0, 1.0, 0.0), 0.0);
        Frame f4 = repeatedPolar(f3.p, 7);
        float3 p5 = f4.p - float3(0.035, 0.0, 0.0);
        Frame f6 = scaledUneven(p5, float3(1.0, 1.15, 1.0));
        R v7 = sdfSphere<R>(f6.p, 0.012, 1u);
        R v8 = f6.apply(v7);
        R v9 = f4.apply(v8);
        R v10 = f3.apply(v9);
        float3 p11 = f1.p - float3(0.0, -0.025, 0.0);
        Frame f12 = rotated(p11, float3(0.0, 1.0, 0.0), 23.0);
        Frame f13 = repeatedPolar(f12.p, 6);
        float3 p14 = f13.p - float3(0.029, 0.0, 0.0);
        Frame f15 = scaledUneven(p14, float3(1.0, 1.15, 1.0));
        R v16 = sdfSphere<R>(f15.p, 0.012, 1u);
        R v17 = f15.apply(v16);
        R v18 = f13.apply(v17);
        R v19 = f12.apply(v18);
        float3 p20 = f1.p - float3(0.0, -0.05, 0.0);
        Frame f21 = rotated(p20, float3(0.0, 1.0, 0.0), 46.0);
        Frame f22 = repeatedPolar(f21.p, 5);
        float3 p23 = f22.p - float3(0.023, 0.0, 0.0);
        Frame f24 = scaledUneven(p23, float3(1.0, 1.15, 1.0));
        R v25 = sdfSphere<R>(f24.p, 0.012, 1u);
        R v26 = f24.apply(v25);
        R v27 = f22.apply(v26);
        R v28 = f21.apply(v27);
        float3 p29 = f1.p - float3(0.0, -0.075, 0.0);
        Frame f30 = rotated(p29, float3(0.0, 1.0, 0.0), 69.0);
        Frame f31 = repeatedPolar(f30.p, 4);
        float3 p32 = f31.p - float3(0.017, 0.0, 0.0);
        Frame f33 = scaledUneven(p32, float3(1.0, 1.15, 1.0));
        R v34 = sdfSphere<R>(f33.p, 0.012, 1u);
        R v35 = f33.apply(v34);
        R v36 = f31.apply(v35);
        R v37 = f30.apply(v36);
        float3 p38 = f1.p - float3(0.0, -0.1, 0.0);
        Frame f39 = rotated(p38, float3(0.0, 1.0, 0.0), 92.0);
        Frame f40 = repeatedPolar(f39.p, 3);
        float3 p41 = f40.p - float3(0.011, 0.0, 0.0);
        Frame f42 = scaledUneven(p41, float3(1.0, 1.15, 1.0));
        R v43 = sdfSphere<R>(f42.p, 0.012, 1u);
        R v44 = f42.apply(v43);
        R v45 = f40.apply(v44);
        R v46 = f39.apply(v45);
        float3 p47 = f1.p - float3(0.0, -0.13, 0.0);
        R v48 = sdfSphere<R>(p47, 0.011, 1u);
        R v49 = R.opUnion(v10, v19);
        R v50 = R.opUnion(v49, v28);
        R v51 = R.opUnion(v50, v37);
        R v52 = R.opUnion(v51, v46);
        R v53 = R.opUnion(v52, v48);
        R v54 = sdfCylinder<R>(f1.p, float3(0.0, 0.02, 0.0), float3(0.0, -0.11, 0.0), 0.0025, 0.0, 2u);
        float3 q55 = f1.p;
        float3 c56 = float3(0.0, 0.02, 0.0);
        float3 c57 = float3(0.0, 0.04, 0.0);
        float3 c58 = float3(0.01, 0.05, 0.0);
        CurveHit h59 = CurveHit.start();
        h59 = no_diff(curveQuadratic(h59, q55, c56, c57, c58));
        R v60 = sdfWire<R>(q55, h59, 0.003, 0.003 * 0.6667, 2u);
        R v61 = R.opUnion(v54, v60);
        R v62 = R.opUnion(v53, v61);
        R v63 = f1.apply(v62);
        return v63;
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
