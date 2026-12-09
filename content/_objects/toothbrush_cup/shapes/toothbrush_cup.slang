// Generated from toothbrush_cup.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "ceramic" 2 "blue" 3 "bristle" 4 "green" 5 "tube" (0 unused).
import sdf;

public struct SlimeToothbrushCup : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.035, 0.05, 0.035));
        Aabb b1 = b0.moved(float3(0.0, 0.05, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.17, 0.0), length(float2(0.006, 0.004)));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.006, 0.013, 0.003));
        Aabb b4 = b3.moved(float3(0.0, 0.18, 0.003));
        Aabb b5 = b2.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.005, 0.011, 0.006));
        Aabb b7 = b6.moved(float3(0.0, 0.18, 0.01));
        Aabb b8 = b5.join(b7);
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), -10.0));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b11 = Aabb.around(float3(0.0, 0.01, 0.0), float3(0.0, 0.17, 0.0), length(float2(0.006, 0.004)));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.006, 0.013, 0.003));
        Aabb b13 = b12.moved(float3(0.0, 0.18, 0.003));
        Aabb b14 = b11.join(b13);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.005, 0.011, 0.006));
        Aabb b16 = b15.moved(float3(0.0, 0.18, 0.01));
        Aabb b17 = b14.join(b16);
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -12.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 160.0));
        Aabb b20 = b10.join(b19);
        Aabb b21 = b20.moved(float3(0.0, 0.008, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.016, 0.08, 0.016));
        Aabb b23 = Aabb(min(b22.lo * float3(1.0, 1.0, 0.45), b22.hi * float3(1.0, 1.0, 0.45)), max(b22.lo * float3(1.0, 1.0, 0.45), b22.hi * float3(1.0, 1.0, 0.45)));
        Aabb b24 = b23.moved(float3(0.0, 0.09, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.008, 0.006, 0.008));
        Aabb b26 = b25.moved(float3(0.0, 0.175, 0.0));
        Aabb b27 = b24.join(b26);
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 0.0, 1.0), -8.0));
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 1.0, 0.0), 270.0));
        Aabb b30 = b1.join(b21);
        Aabb b31 = b30.join(b29);
        return b31;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.035, 0.05, 0.008, 1u);
        float3 p2 = p - float3(0.0, 0.058, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.03, 0.05, 0.006, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(0.0, 0.008, 0.0);
        Frame f6 = rotated(p5, float3(0.0, 1.0, 0.0), 20.0);
        Frame f7 = rotated(f6.p, float3(0.0, 0.0, 1.0), -10.0);
        R v8 = sdfBeam<R>(f7.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.17, 0.0), float2(0.006, 0.004), 0.003, 2u);
        float3 p9 = f7.p - float3(0.0, 0.18, 0.003);
        R v10 = sdfBox<R>(p9, float3(0.006, 0.013, 0.003), 0.002, 2u);
        R v11 = R.opUnion(v8, v10);
        float3 p12 = f7.p - float3(0.0, 0.18, 0.01);
        R v13 = sdfBox<R>(p12, float3(0.005, 0.011, 0.006), 0.002, 3u);
        R v14 = R.opUnion(v11, v13);
        R v15 = f7.apply(v14);
        R v16 = f6.apply(v15);
        Frame f17 = rotated(p5, float3(0.0, 1.0, 0.0), 160.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), -12.0);
        R v19 = sdfBeam<R>(f18.p, float3(0.0, 0.01, 0.0), float3(0.0, 0.17, 0.0), float2(0.006, 0.004), 0.003, 4u);
        float3 p20 = f18.p - float3(0.0, 0.18, 0.003);
        R v21 = sdfBox<R>(p20, float3(0.006, 0.013, 0.003), 0.002, 4u);
        R v22 = R.opUnion(v19, v21);
        float3 p23 = f18.p - float3(0.0, 0.18, 0.01);
        R v24 = sdfBox<R>(p23, float3(0.005, 0.011, 0.006), 0.002, 3u);
        R v25 = R.opUnion(v22, v24);
        R v26 = f18.apply(v25);
        R v27 = f17.apply(v26);
        R v28 = R.opUnion(v16, v27);
        Frame f29 = rotated(p, float3(0.0, 1.0, 0.0), 270.0);
        Frame f30 = rotated(f29.p, float3(0.0, 0.0, 1.0), -8.0);
        float3 p31 = f30.p - float3(0.0, 0.09, 0.0);
        Frame f32 = scaledUneven(p31, float3(1.0, 1.0, 0.45));
        R v33 = sdfCylinder<R>(f32.p, 0.016, 0.08, 0.004, 5u);
        R v34 = f32.apply(v33);
        float3 p35 = f30.p - float3(0.0, 0.175, 0.0);
        R v36 = sdfCylinder<R>(p35, 0.008, 0.006, 0.002, 5u);
        R v37 = R.opUnion(v34, v36);
        R v38 = f30.apply(v37);
        R v39 = f29.apply(v38);
        R v40 = R.opUnion(v4, v28);
        R v41 = R.opUnion(v40, v39);
        return v41;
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
