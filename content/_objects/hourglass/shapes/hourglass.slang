// Generated from hourglass.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "glass" 3 "sand" (0 unused).
import sdf;

public struct SlimeHourglass : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.07, 0.01, 0.07));
        Aabb b1 = b0.moved(float3(0.0, 0.01, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.07, 0.01, 0.07));
        Aabb b3 = b2.moved(float3(0.0, 0.25, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.006, 0.11, 0.006));
        Aabb b5 = b4.moved(float3(0.058, 0.13, 0.0));
        Aabb b6 = b5.aroundY();
        Aabb b7 = b1.join(b3);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.048));
        Aabb b10 = Aabb(min(b9.lo * float3(1.0, 1.2, 1.0), b9.hi * float3(1.0, 1.2, 1.0)), max(b9.lo * float3(1.0, 1.2, 1.0), b9.hi * float3(1.0, 1.2, 1.0)));
        Aabb b11 = b10.moved(float3(0.0, -0.055, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.048));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 1.2, 1.0), b12.hi * float3(1.0, 1.2, 1.0)), max(b12.lo * float3(1.0, 1.2, 1.0), b12.hi * float3(1.0, 1.2, 1.0)));
        Aabb b14 = b13.moved(float3(0.0, 0.055, 0.0));
        Aabb b15 = b11.join(b14);
        Aabb b16 = b15.grown(float3(0.012 * 0.25));
        Aabb b17 = b16.grown(float3(0.001));
        Aabb b18 = b17.moved(float3(0.0, 0.13, 0.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.045));
        Aabb b20 = Aabb(min(b19.lo * float3(1.0, 1.2, 1.0), b19.hi * float3(1.0, 1.2, 1.0)), max(b19.lo * float3(1.0, 1.2, 1.0), b19.hi * float3(1.0, 1.2, 1.0)));
        Aabb b21 = Aabb.centered(float3(0.0), float3(max(0.06, 0.0), 0.03, max(0.06, 0.0)));
        Aabb b22 = b21.moved(float3(0.0, -0.03, 0.0));
        Aabb b23 = overlap(b20, b22);
        Aabb b24 = b23.moved(float3(0.0, 0.073, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.045));
        Aabb b26 = Aabb(min(b25.lo * float3(1.0, 1.2, 1.0), b25.hi * float3(1.0, 1.2, 1.0)), max(b25.lo * float3(1.0, 1.2, 1.0), b25.hi * float3(1.0, 1.2, 1.0)));
        Aabb b27 = Aabb.centered(float3(0.0), float3(max(0.0, 0.05), 0.02, max(0.0, 0.05)));
        Aabb b28 = b27.moved(float3(0.0, -0.04, 0.0));
        Aabb b29 = overlap(b26, b28);
        Aabb b30 = b29.moved(float3(0.0, 0.21, 0.0));
        Aabb b31 = Aabb.around(float3(0.0, 0.13, 0.0), float3(0.0, 0.08, 0.0), 8e-04);
        Aabb b32 = b24.join(b30);
        Aabb b33 = b32.join(b31);
        Aabb b34 = b8.join(b18);
        Aabb b35 = b34.join(b33);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.01, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.07, 0.01, 0.005, 1u);
        float3 p2 = p - float3(0.0, 0.25, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.07, 0.01, 0.005, 1u);
        Frame f4 = repeatedPolar(p, 3);
        float3 p5 = f4.p - float3(0.058, 0.13, 0.0);
        R v6 = sdfCylinder<R>(p5, 0.006, 0.11, 0.0, 1u);
        R v7 = f4.apply(v6);
        R v8 = R.opUnion(v1, v3);
        R v9 = R.opUnion(v8, v7);
        float3 p10 = p - float3(0.0, 0.13, 0.0);
        float3 p11 = p10 - float3(0.0, -0.055, 0.0);
        Frame f12 = scaledUneven(p11, float3(1.0, 1.2, 1.0));
        R v13 = sdfSphere<R>(f12.p, 0.048, 2u);
        R v14 = f12.apply(v13);
        float3 p15 = p10 - float3(0.0, 0.055, 0.0);
        Frame f16 = scaledUneven(p15, float3(1.0, 1.2, 1.0));
        R v17 = sdfSphere<R>(f16.p, 0.048, 2u);
        R v18 = f16.apply(v17);
        R v19 = R.opSmoothUnion(v14, v18, 0.012);
        R v20 = onion(v19, 0.001);
        float3 p21 = p - float3(0.0, 0.073, 0.0);
        Frame f22 = scaledUneven(p21, float3(1.0, 1.2, 1.0));
        R v23 = sdfSphere<R>(f22.p, 0.045, 3u);
        R v24 = f22.apply(v23);
        float3 p25 = p21 - float3(0.0, -0.03, 0.0);
        R v26 = sdfCone<R>(p25, 0.03, 0.06, 0.0, 3u);
        R v27 = R.opIntersect(v24, v26);
        float3 p28 = p - float3(0.0, 0.21, 0.0);
        Frame f29 = scaledUneven(p28, float3(1.0, 1.2, 1.0));
        R v30 = sdfSphere<R>(f29.p, 0.045, 3u);
        R v31 = f29.apply(v30);
        float3 p32 = p28 - float3(0.0, -0.04, 0.0);
        R v33 = sdfCone<R>(p32, 0.02, 0.0, 0.05, 3u);
        R v34 = R.opIntersect(v31, v33);
        R v35 = sdfCylinder<R>(p, float3(0.0, 0.13, 0.0), float3(0.0, 0.08, 0.0), 8e-04, 0.0, 3u);
        R v36 = R.opUnion(v27, v34);
        R v37 = R.opUnion(v36, v35);
        R v38 = R.opUnion(v9, v20);
        R v39 = R.opUnion(v38, v37);
        return v39;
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
