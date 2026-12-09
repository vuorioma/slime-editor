// Generated from stove.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "enamel" 2 "dark" 3 "glass" 4 "steel" (0 unused).
import sdf;

public struct SlimeStove : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.3, 0.45, 0.3));
        Aabb b1 = b0.moved(float3(0.0, 0.45, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.25, 0.18, 0.006));
        Aabb b3 = b2.moved(float3(0.0, 0.47, 0.3));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.29, 0.005, 0.29));
        Aabb b5 = b4.moved(float3(0.0, 0.905, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.21, 0.13, 0.002));
        Aabb b8 = b7.moved(float3(0.0, 0.47, 0.307));
        Aabb b9 = Aabb.around(float3(-0.24, 0.7, 0.33), float3(0.24, 0.7, 0.33), 0.012);
        Aabb b10 = Aabb.around(float3(0.22, 0.7, 0.3), float3(0.22, 0.7, 0.33), 0.01);
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.02, 0.01, 0.02));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b15 = b14.moved(float3(0.0, 0.83, 0.305));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.05, 0.01, 0.05));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.06, 0.006, 0.006));
        Aabb b18 = b17.moved(float3(0.07, 0.0, 0.0));
        Aabb b19 = b18.aroundY();
        Aabb b20 = b19.moved(float3(0.0, 0.025, 0.0));
        Aabb b21 = b16.join(b20);
        Aabb b22 = b21.grown(float3(0.26, 0.0, 0.26) * (float3(2.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b23 = b22.moved(float3(0.0, 0.915, 0.0));
        Aabb b24 = b9.join(b11);
        Aabb b25 = b24.join(b15);
        Aabb b26 = b25.join(b23);
        Aabb b27 = b1.join(b6);
        Aabb b28 = b27.join(b8);
        Aabb b29 = b28.join(b26);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.45, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.3, 0.45, 0.3), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.47, 0.3);
        R v3 = sdfBox<R>(p2, float3(0.25, 0.18, 0.006), 0.005, 2u);
        float3 p4 = p - float3(0.0, 0.905, 0.0);
        R v5 = sdfBox<R>(p4, float3(0.29, 0.005, 0.29), 0.004, 2u);
        R v6 = R.opUnion(v3, v5);
        float3 p7 = p - float3(0.0, 0.47, 0.307);
        R v8 = sdfBox<R>(p7, float3(0.21, 0.13, 0.002), 0.002, 3u);
        R v9 = sdfCylinder<R>(p, float3(-0.24, 0.7, 0.33), float3(0.24, 0.7, 0.33), 0.012, 0.004, 4u);
        Frame f10 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v11 = sdfCylinder<R>(f10.p, float3(0.22, 0.7, 0.3), float3(0.22, 0.7, 0.33), 0.01, 0.0, 4u);
        R v12 = f10.apply(v11);
        float3 p13 = p - float3(0.0, 0.83, 0.305);
        float3 p14 = repeatCentered(p13, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        Frame f15 = rotated(p14, float3(1.0, 0.0, 0.0), 90.0);
        R v16 = sdfCylinder<R>(f15.p, 0.02, 0.01, 0.005, 4u);
        R v17 = f15.apply(v16);
        float3 p18 = p - float3(0.0, 0.915, 0.0);
        float3 p19 = repeatCentered(p18, float3(0.26, 0.0, 0.26), float3(2.0, 1.0, 2.0));
        R v20 = sdfCylinder<R>(p19, 0.05, 0.01, 0.006, 4u);
        float3 p21 = p19 - float3(0.0, 0.025, 0.0);
        Frame f22 = repeatedPolar(p21, 4);
        float3 p23 = f22.p - float3(0.07, 0.0, 0.0);
        R v24 = sdfBox<R>(p23, float3(0.06, 0.006, 0.006), 0.003, 4u);
        R v25 = f22.apply(v24);
        R v26 = R.opUnion(v20, v25);
        R v27 = R.opUnion(v9, v12);
        R v28 = R.opUnion(v27, v17);
        R v29 = R.opUnion(v28, v26);
        R v30 = R.opUnion(v1, v6);
        R v31 = R.opUnion(v30, v8);
        R v32 = R.opUnion(v31, v29);
        return v32;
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
