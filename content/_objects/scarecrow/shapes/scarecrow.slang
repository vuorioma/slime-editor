// Generated from scarecrow.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "sack" 3 "dark" 4 "straw" 5 "shirt" (0 unused).
import sdf;

public struct SlimeScarecrow : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 1.75, 0.0), length(float2(0.03, 0.03)));
        Aabb b1 = Aabb.around(float3(-0.7, 1.4, 0.0), float3(0.7, 1.4, 0.0), length(float2(0.025, 0.025)));
        Aabb b2 = b0.join(b1);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.13));
        Aabb b4 = Aabb(min(b3.lo * float3(1.0, 1.15, 1.0), b3.hi * float3(1.0, 1.15, 1.0)), max(b3.lo * float3(1.0, 1.15, 1.0), b3.hi * float3(1.0, 1.15, 1.0)));
        Aabb b5 = b4.grown(float3(abs(0.008)));
        Aabb b6 = b5.moved(float3(0.0, 1.68, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.018));
        Aabb b8 = b7.moved(float3(0.045, 1.71, 0.12));
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.04, 0.006, 0.005));
        Aabb b11 = b10.moved(float3(0.0, 1.63, 0.125));
        Aabb b12 = b9.join(b11);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.26, 0.0075, 0.26));
        Aabb b14 = b13.moved(float3(0.0, 1.8, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(max(0.14, 0.1), 0.06, max(0.14, 0.1)));
        Aabb b16 = b15.moved(float3(0.0, 1.86, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(max(0.07, 0.02), 0.05, max(0.07, 0.02)));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b19 = b18.moved(float3(0.62, 1.4, 0.0));
        Aabb b20 = b19.mirrored(true, false, false);
        Aabb b21 = b14.join(b16);
        Aabb b22 = b21.join(b20);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.17, 0.25, 0.09));
        Aabb b24 = Aabb(float3(b23.lo.x * max(1.15, 0.9), b23.lo.y, b23.lo.z * max(1.15, 0.9)), float3(b23.hi.x * max(1.15, 0.9), b23.hi.y, b23.hi.z * max(1.15, 0.9)));
        Aabb b25 = b24.moved(float3(0.0, 1.2, 0.0));
        Aabb b26 = Aabb.around(float3(-0.56, 1.4, 0.0), float3(0.56, 1.4, 0.0), 0.08);
        Aabb b27 = b25.join(b26);
        Aabb b28 = b27.grown(float3(abs(0.01)));
        Aabb b29 = b2.join(b6);
        Aabb b30 = b29.join(b12);
        Aabb b31 = b30.join(b22);
        Aabb b32 = b31.join(b28);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfBeam<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 1.75, 0.0), float2(0.03, 0.03), 0.006, 1u);
        R v1 = sdfBeam<R>(p, float3(-0.7, 1.4, 0.0), float3(0.7, 1.4, 0.0), float2(0.025, 0.025), 0.006, 1u);
        R v2 = R.opUnion(v0, v1);
        float3 p3 = p - float3(0.0, 1.68, 0.0);
        Frame f4 = scaledUneven(p3, float3(1.0, 1.15, 1.0));
        R v5 = sdfSphere<R>(f4.p, 0.13, 2u);
        R v6 = f4.apply(v5);
        R v7 = withNoise3(v6, p3, 0.008, 10.0, 2, noise3Factor(0.008, 10.0, 2));
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p9 = f8.p - float3(0.045, 1.71, 0.12);
        R v10 = sdfSphere<R>(p9, 0.018, 3u);
        R v11 = f8.apply(v10);
        float3 p12 = p - float3(0.0, 1.63, 0.125);
        R v13 = sdfBox<R>(p12, float3(0.04, 0.006, 0.005), 0.0, 3u);
        R v14 = R.opUnion(v11, v13);
        float3 p15 = p - float3(0.0, 1.8, 0.0);
        R v16 = sdfCylinder<R>(p15, 0.26, 0.0075, 0.006, 4u);
        float3 p17 = p - float3(0.0, 1.86, 0.0);
        R v18 = sdfCone<R>(p17, 0.06, 0.14, 0.1, 4u);
        Frame f19 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p20 = f19.p - float3(0.62, 1.4, 0.0);
        Frame f21 = rotated(p20, float3(0.0, 0.0, 1.0), 90.0);
        R v22 = sdfCone<R>(f21.p, 0.05, 0.07, 0.02, 4u);
        R v23 = f21.apply(v22);
        R v24 = f19.apply(v23);
        R v25 = R.opUnion(v16, v18);
        R v26 = R.opUnion(v25, v24);
        float3 p27 = p - float3(0.0, 1.2, 0.0);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.17, 0.25, 0.09));
        Frame f29 = tapered(p27, 1.15, 0.9, 0.25, no_diff(taperFactor(1.15, 0.9, 0.25, length(max(abs(b28.lo.xz), abs(b28.hi.xz))))));
        R v30 = sdfBox<R>(f29.p, float3(0.17, 0.25, 0.09), 0.06, 5u);
        R v31 = f29.apply(v30);
        R v32 = sdfCylinder<R>(p, float3(-0.56, 1.4, 0.0), float3(0.56, 1.4, 0.0), 0.08, 0.03, 5u);
        R v33 = R.opUnion(v31, v32);
        R v34 = withNoise3(v33, p, 0.01, 8.0, 2, noise3Factor(0.01, 8.0, 2));
        R v35 = R.opUnion(v2, v7);
        R v36 = R.opUnion(v35, v14);
        R v37 = R.opUnion(v36, v26);
        R v38 = R.opUnion(v37, v34);
        return v38;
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
