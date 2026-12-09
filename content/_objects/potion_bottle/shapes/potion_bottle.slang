// Generated from potion_bottle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glass" 2 "potion" 3 "cork" 4 "string" 5 "tag" (0 unused).
import sdf;

public struct SlimePotionBottle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b1 = b0.moved(float3(0.0, 0.06, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.017, 0.04, 0.017));
        Aabb b3 = b2.moved(float3(0.0, 0.14, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.grown(float3(0.02 * 0.25));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.018 + 0.004, 0.004, 0.018 + 0.004));
        Aabb b7 = b6.moved(float3(0.0, 0.18, 0.0));
        Aabb b8 = b5.join(b7);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.0545));
        Aabb b10 = b9.moved(float3(0.0, 0.06, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b12 = b11.moved(float3(0.0, 0.07, 0.0));
        Aabb b13 = overlap(b10, b12);
        Aabb b14 = Aabb.centered(float3(0.0), float3(max(0.011, 0.014), 0.015, max(0.011, 0.014)));
        Aabb b15 = b14.moved(float3(0.0, 0.192, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.0175 + 0.0015, 0.0015, 0.0175 + 0.0015));
        Aabb b17 = b16.moved(float3(0.0, 0.165, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.0125, 0.0175, 0.001));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), -20.0));
        Aabb b20 = b19.moved(float3(0.03, 0.135, 0.01));
        Aabb b21 = b8.join(b13);
        Aabb b22 = b21.join(b15);
        Aabb b23 = b22.join(b17);
        Aabb b24 = b23.join(b20);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.06, 0.0);
        R v1 = sdfSphere<R>(p0, 0.06, 1u);
        float3 p2 = p - float3(0.0, 0.14, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.017, 0.04, 0.0, 1u);
        R v4 = R.opSmoothUnion(v1, v3, 0.02);
        float3 p5 = p - float3(0.0, 0.06, 0.0);
        R v6 = sdfSphere<R>(p5, 0.055, 1u);
        float3 p7 = p - float3(0.0, 0.15, 0.0);
        R v8 = sdfCylinder<R>(p7, 0.012, 0.045, 0.0, 1u);
        R v9 = R.opSmoothUnion(v6, v8, 0.02);
        R v10 = R.opSubtract(v4, v9);
        float3 p11 = p - float3(0.0, 0.18, 0.0);
        R v12 = sdfTorus<R>(p11, 0.018, 0.004, 1u);
        R v13 = R.opUnion(v10, v12);
        float3 p14 = p - float3(0.0, 0.06, 0.0);
        R v15 = sdfSphere<R>(p14, 0.0545, 2u);
        float3 p16 = p - float3(0.0, 0.07, 0.0);
        R v17 = sdfPlane<R>(p16, float3(0.0, 1.0, 0.0), 0.0, 2u);
        R v18 = R.opIntersect(v15, v17);
        float3 p19 = p - float3(0.0, 0.192, 0.0);
        R v20 = sdfCone<R>(p19, 0.015, 0.011, 0.014, 3u);
        float3 p21 = p - float3(0.0, 0.165, 0.0);
        R v22 = sdfTorus<R>(p21, 0.0175, 0.0015, 4u);
        float3 p23 = p - float3(0.03, 0.135, 0.01);
        Frame f24 = rotated(p23, float3(0.0, 0.0, 1.0), -20.0);
        R v25 = sdfBox<R>(f24.p, float3(0.0125, 0.0175, 0.001), 0.001, 5u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v13, v18);
        R v28 = R.opUnion(v27, v20);
        R v29 = R.opUnion(v28, v22);
        R v30 = R.opUnion(v29, v26);
        return v30;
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
