// Generated from manhole_cover.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paving" 2 "iron" 3 "slot" (0 unused).
import sdf;

public struct SlimeManholeCover : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.145, 0.02, 0.145));
        Aabb b1 = b0.grown(float3(0.3, 0.0, 0.3) * (float3(4.0, 1.0, 4.0) - 1.0) * 0.5);
        Aabb b2 = b1.moved(float3(0.0, 0.02, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.4, 0.025, 0.4));
        Aabb b4 = b3.moved(float3(0.0, 0.025, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.348, 0.005, 0.348));
        Aabb b6 = b5.moved(float3(0.0, 0.035, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.3 + 0.003, 0.003, 0.3 + 0.003));
        Aabb b8 = b7.moved(float3(0.0, 0.042, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.2 + 0.003, 0.003, 0.2 + 0.003));
        Aabb b10 = b9.moved(float3(0.0, 0.042, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.1 + 0.003, 0.003, 0.1 + 0.003));
        Aabb b12 = b11.moved(float3(0.0, 0.042, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.14, 0.004, 0.005));
        Aabb b14 = b13.moved(float3(0.2, 0.0, 0.0));
        Aabb b15 = b14.aroundY();
        Aabb b16 = b15.moved(float3(0.0, 0.042, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.035, 0.006, 0.035));
        Aabb b18 = b17.moved(float3(0.0, 0.045, 0.0));
        Aabb b19 = b4.join(b6);
        Aabb b20 = b19.join(b8);
        Aabb b21 = b20.join(b10);
        Aabb b22 = b21.join(b12);
        Aabb b23 = b22.join(b16);
        Aabb b24 = b23.join(b18);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.03, 0.002, 0.008));
        Aabb b26 = b25.moved(float3(0.26, 0.0, 0.0));
        Aabb b27 = b26.mirrored(true, false, false);
        Aabb b28 = b27.moved(float3(0.0, 0.041, 0.0));
        Aabb b29 = b2.join(b24);
        Aabb b30 = b29.join(b28);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        float3 p1 = repeatCentered(p0, float3(0.3, 0.0, 0.3), float3(4.0, 1.0, 4.0));
        R v2 = sdfBox<R>(p1, float3(0.145, 0.02, 0.145), 0.01, 1u);
        float3 p3 = p - float3(0.0, 0.025, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.4, 0.025, 0.0, 2u);
        float3 p5 = p - float3(0.0, 0.04, 0.0);
        R v6 = sdfCylinder<R>(p5, 0.35, 0.025, 0.0, 2u);
        R v7 = R.opSubtract(v4, v6);
        float3 p8 = p - float3(0.0, 0.035, 0.0);
        R v9 = sdfCylinder<R>(p8, 0.348, 0.005, 0.0, 2u);
        float3 p10 = p - float3(0.0, 0.042, 0.0);
        R v11 = sdfTorus<R>(p10, 0.3, 0.003, 2u);
        float3 p12 = p - float3(0.0, 0.042, 0.0);
        R v13 = sdfTorus<R>(p12, 0.2, 0.003, 2u);
        float3 p14 = p - float3(0.0, 0.042, 0.0);
        R v15 = sdfTorus<R>(p14, 0.1, 0.003, 2u);
        float3 p16 = p - float3(0.0, 0.042, 0.0);
        Frame f17 = repeatedPolar(p16, 12);
        float3 p18 = f17.p - float3(0.2, 0.0, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.14, 0.004, 0.005), 0.0, 2u);
        R v20 = f17.apply(v19);
        float3 p21 = p - float3(0.0, 0.045, 0.0);
        R v22 = sdfCylinder<R>(p21, 0.035, 0.006, 0.004, 2u);
        R v23 = R.opUnion(v7, v9);
        R v24 = R.opUnion(v23, v11);
        R v25 = R.opUnion(v24, v13);
        R v26 = R.opUnion(v25, v15);
        R v27 = R.opUnion(v26, v20);
        R v28 = R.opUnion(v27, v22);
        float3 p29 = p - float3(0.0, 0.041, 0.0);
        Frame f30 = mirrorAcross(p29, float3(1.0, 0.0, 0.0));
        float3 p31 = f30.p - float3(0.26, 0.0, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.03, 0.002, 0.008), 0.0, 3u);
        R v33 = f30.apply(v32);
        R v34 = R.opUnion(v2, v28);
        R v35 = R.opUnion(v34, v33);
        return v35;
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
