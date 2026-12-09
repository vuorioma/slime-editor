// Generated from music_stand.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "black" 2 "paper" 3 "ink" (0 unused).
import sdf;

public struct SlimeMusicStand : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        float3 c0 = float3(0.0, 0.3, 0.0);
        float3 c1 = float3(0.3, 0.0, 0.0);
        Aabb b2 = Aabb.around(c0, c1, 0.0);
        Aabb b3 = b2.grown(float3((0.006 * max(1.0, 1.0))));
        Aabb b4 = b3.aroundY();
        Aabb b5 = Aabb.around(float3(0.0, 0.3, 0.0), float3(0.0, 1.05, 0.0), 0.01);
        Aabb b6 = Aabb.around(float3(0.0, 0.25, 0.0), float3(0.0, 0.6, 0.0), 0.014);
        float3 c7 = float3(-0.24, -0.12, 0.0);
        float3 c8 = float3(0.24, -0.12, 0.0);
        float3 c9 = float3(0.24, 0.12, 0.0);
        float3 c10 = float3(-0.24, 0.12, 0.0);
        float3 c11 = float3(-0.24, -0.12, 0.0);
        Aabb b12 = Aabb.around(c7, c8, 0.0).join(Aabb.around(c8, c9, 0.0)).join(Aabb.around(c9, c10, 0.0)).join(Aabb.around(c10, c11, 0.0));
        Aabb b13 = b12.grown(float3((0.005 * max(1.0, 1.0))));
        Aabb b14 = Aabb.around(float3(0.0, -0.12, 0.0), float3(0.0, 0.12, 0.0), 0.003);
        Aabb b15 = b14.grown(float3(0.06, 0.0, 0.0) * (float3(9.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.24, 0.004, 0.025));
        Aabb b17 = b16.moved(float3(0.0, -0.13, 0.025));
        Aabb b18 = b13.join(b15);
        Aabb b19 = b18.join(b17);
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b21 = b20.moved(float3(0.0, 1.12, 0.0));
        Aabb b22 = b4.join(b5);
        Aabb b23 = b22.join(b6);
        Aabb b24 = b23.join(b21);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.105, 0.14, 0.001));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 1.0, 0.0), -4.0));
        Aabb b27 = b26.moved(float3(0.11, 0.0, 0.007));
        Aabb b28 = b27.mirrored(true, false, false);
        Aabb b29 = b28.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b30 = b29.moved(float3(0.0, 1.12, 0.0));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.085, 0.006, 5e-04));
        Aabb b32 = b31.grown(float3(0.0, 0.045, 0.0) * (float3(1.0, 5.0, 1.0) - 1.0) * 0.5);
        Aabb b33 = b32.turned(rotationAbout(float3(0.0, 1.0, 0.0), -4.0));
        Aabb b34 = b33.moved(float3(0.11, 0.0, 0.0085));
        Aabb b35 = b34.mirrored(true, false, false);
        Aabb b36 = b35.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b37 = b36.moved(float3(0.0, 1.12, 0.0));
        Aabb b38 = b24.join(b30);
        Aabb b39 = b38.join(b37);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = repeatedPolar(p, 3);
        float3 q1 = f0.p;
        float3 c2 = float3(0.0, 0.3, 0.0);
        float3 c3 = float3(0.3, 0.0, 0.0);
        CurveHit h4 = CurveHit.start();
        h4 = no_diff(curveLine(h4, q1, c2, c3));
        R v5 = sdfWire<R>(q1, h4, 0.006, 0.006 * 1.0, 1u);
        R v6 = f0.apply(v5);
        R v7 = sdfCylinder<R>(p, float3(0.0, 0.3, 0.0), float3(0.0, 1.05, 0.0), 0.01, 0.0, 1u);
        R v8 = sdfCylinder<R>(p, float3(0.0, 0.25, 0.0), float3(0.0, 0.6, 0.0), 0.014, 0.0, 1u);
        float3 p9 = p - float3(0.0, 1.12, 0.0);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), -20.0);
        float3 q11 = f10.p;
        float3 c12 = float3(-0.24, -0.12, 0.0);
        float3 c13 = float3(0.24, -0.12, 0.0);
        float3 c14 = float3(0.24, 0.12, 0.0);
        float3 c15 = float3(-0.24, 0.12, 0.0);
        float3 c16 = float3(-0.24, -0.12, 0.0);
        CurveHit h17 = CurveHit.start();
        h17 = no_diff(curveLine(h17, q11, c12, c13));
        h17 = no_diff(curveLine(h17, q11, c13, c14));
        h17 = no_diff(curveLine(h17, q11, c14, c15));
        h17 = no_diff(curveLine(h17, q11, c15, c16));
        R v18 = sdfWire<R>(q11, h17, 0.005, 0.005 * 1.0, 1u);
        float3 p19 = repeatCentered(f10.p, float3(0.06, 0.0, 0.0), float3(9.0, 1.0, 1.0));
        R v20 = sdfCylinder<R>(p19, float3(0.0, -0.12, 0.0), float3(0.0, 0.12, 0.0), 0.003, 0.0, 1u);
        float3 p21 = f10.p - float3(0.0, -0.13, 0.025);
        R v22 = sdfBox<R>(p21, float3(0.24, 0.004, 0.025), 0.003, 1u);
        R v23 = R.opUnion(v18, v20);
        R v24 = R.opUnion(v23, v22);
        R v25 = f10.apply(v24);
        R v26 = R.opUnion(v6, v7);
        R v27 = R.opUnion(v26, v8);
        R v28 = R.opUnion(v27, v25);
        float3 p29 = p - float3(0.0, 1.12, 0.0);
        Frame f30 = rotated(p29, float3(1.0, 0.0, 0.0), -20.0);
        Frame f31 = mirrorAcross(f30.p, float3(1.0, 0.0, 0.0));
        float3 p32 = f31.p - float3(0.11, 0.0, 0.007);
        Frame f33 = rotated(p32, float3(0.0, 1.0, 0.0), -4.0);
        R v34 = sdfBox<R>(f33.p, float3(0.105, 0.14, 0.001), 0.0, 2u);
        R v35 = f33.apply(v34);
        R v36 = f31.apply(v35);
        R v37 = f30.apply(v36);
        float3 p38 = p - float3(0.0, 1.12, 0.0);
        Frame f39 = rotated(p38, float3(1.0, 0.0, 0.0), -20.0);
        Frame f40 = mirrorAcross(f39.p, float3(1.0, 0.0, 0.0));
        float3 p41 = f40.p - float3(0.11, 0.0, 0.0085);
        Frame f42 = rotated(p41, float3(0.0, 1.0, 0.0), -4.0);
        float3 p43 = repeatCentered(f42.p, float3(0.0, 0.045, 0.0), float3(1.0, 5.0, 1.0));
        R v44 = sdfBox<R>(p43, float3(0.085, 0.006, 5e-04), 0.0, 3u);
        R v45 = f42.apply(v44);
        R v46 = f40.apply(v45);
        R v47 = f39.apply(v46);
        R v48 = R.opUnion(v28, v37);
        R v49 = R.opUnion(v48, v47);
        return v49;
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
