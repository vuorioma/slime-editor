// Generated from teddy_bear.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "plush" 2 "pale" 3 "black" (0 unused).
import sdf;

public struct SlimeTeddyBear : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.075, 0.09, 0.065));
        Aabb b1 = b0.moved(float3(0.0, 0.1, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.065));
        Aabb b3 = b2.moved(float3(0.0, 0.22, 0.005));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.024));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 1.0, 0.6), b4.hi * float3(1.0, 1.0, 0.6)), max(b4.lo * float3(1.0, 1.0, 0.6), b4.hi * float3(1.0, 1.0, 0.6)));
        Aabb b6 = b5.moved(float3(0.05, 0.27, -0.005));
        Aabb b7 = Aabb.around(float3(0.06, 0.15, 0.02), float3(0.1, 0.07, 0.07), 0.025);
        Aabb b8 = Aabb.around(float3(0.045, 0.04, 0.03), float3(0.06, 0.03, 0.12), 0.03);
        Aabb b9 = b6.join(b7);
        Aabb b10 = b9.join(b8);
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = b1.join(b3);
        Aabb b13 = b12.join(b11);
        Aabb b14 = b13.grown(float3(0.025 * 0.25));
        Aabb b15 = b14.grown(float3(abs(0.002)));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.028));
        Aabb b17 = Aabb(min(b16.lo * float3(1.0, 0.8, 0.75), b16.hi * float3(1.0, 0.8, 0.75)), max(b16.lo * float3(1.0, 0.8, 0.75), b16.hi * float3(1.0, 0.8, 0.75)));
        Aabb b18 = b17.moved(float3(0.0, 0.205, 0.062));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.024));
        Aabb b20 = Aabb(min(b19.lo * float3(1.0, 1.0, 0.35), b19.hi * float3(1.0, 1.0, 0.35)), max(b19.lo * float3(1.0, 1.0, 0.35), b19.hi * float3(1.0, 1.0, 0.35)));
        Aabb b21 = b20.moved(float3(0.061, 0.03, 0.148));
        Aabb b22 = b21.mirrored(true, false, false);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.014));
        Aabb b24 = Aabb(min(b23.lo * float3(1.0, 1.0, 0.4), b23.hi * float3(1.0, 1.0, 0.4)), max(b23.lo * float3(1.0, 1.0, 0.4), b23.hi * float3(1.0, 1.0, 0.4)));
        Aabb b25 = b24.moved(float3(0.05, 0.27, 0.007));
        Aabb b26 = b25.mirrored(true, false, false);
        Aabb b27 = b18.join(b22);
        Aabb b28 = b27.join(b26);
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.01));
        Aabb b30 = Aabb(min(b29.lo * float3(1.0, 0.7, 0.7), b29.hi * float3(1.0, 0.7, 0.7)), max(b29.lo * float3(1.0, 0.7, 0.7), b29.hi * float3(1.0, 0.7, 0.7)));
        Aabb b31 = b30.moved(float3(0.0, 0.214, 0.085));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.007));
        Aabb b33 = b32.moved(float3(0.025, 0.24, 0.058));
        Aabb b34 = b33.mirrored(true, false, false);
        Aabb b35 = b31.join(b34);
        Aabb b36 = b15.join(b28);
        Aabb b37 = b36.join(b35);
        return b37;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.075, 0.09, 0.065), 1u);
        float3 p2 = p - float3(0.0, 0.22, 0.005);
        R v3 = sdfSphere<R>(p2, 0.065, 1u);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.05, 0.27, -0.005);
        Frame f6 = scaledUneven(p5, float3(1.0, 1.0, 0.6));
        R v7 = sdfSphere<R>(f6.p, 0.024, 1u);
        R v8 = f6.apply(v7);
        R v9 = sdfCapsule<R>(f4.p, float3(0.06, 0.15, 0.02), float3(0.1, 0.07, 0.07), 0.025, 1u);
        R v10 = sdfCapsule<R>(f4.p, float3(0.045, 0.04, 0.03), float3(0.06, 0.03, 0.12), 0.03, 1u);
        R v11 = R.opUnion(v8, v9);
        R v12 = R.opUnion(v11, v10);
        R v13 = f4.apply(v12);
        R v14 = R.opSmoothUnion(v1, v3, 0.025);
        R v15 = R.opSmoothUnion(v14, v13, 0.025);
        R v16 = withNoise3(v15, p, 0.002, 60.0, 1, noise3Factor(0.002, 60.0, 1));
        float3 p17 = p - float3(0.0, 0.205, 0.062);
        Frame f18 = scaledUneven(p17, float3(1.0, 0.8, 0.75));
        R v19 = sdfSphere<R>(f18.p, 0.028, 2u);
        R v20 = f18.apply(v19);
        Frame f21 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p22 = f21.p - float3(0.061, 0.03, 0.148);
        Frame f23 = scaledUneven(p22, float3(1.0, 1.0, 0.35));
        R v24 = sdfSphere<R>(f23.p, 0.024, 2u);
        R v25 = f23.apply(v24);
        R v26 = f21.apply(v25);
        Frame f27 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p28 = f27.p - float3(0.05, 0.27, 0.007);
        Frame f29 = scaledUneven(p28, float3(1.0, 1.0, 0.4));
        R v30 = sdfSphere<R>(f29.p, 0.014, 2u);
        R v31 = f29.apply(v30);
        R v32 = f27.apply(v31);
        R v33 = R.opUnion(v20, v26);
        R v34 = R.opUnion(v33, v32);
        float3 p35 = p - float3(0.0, 0.214, 0.085);
        Frame f36 = scaledUneven(p35, float3(1.0, 0.7, 0.7));
        R v37 = sdfSphere<R>(f36.p, 0.01, 3u);
        R v38 = f36.apply(v37);
        Frame f39 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p40 = f39.p - float3(0.025, 0.24, 0.058);
        R v41 = sdfSphere<R>(p40, 0.007, 3u);
        R v42 = f39.apply(v41);
        R v43 = R.opUnion(v38, v42);
        R v44 = R.opUnion(v16, v34);
        R v45 = R.opUnion(v44, v43);
        return v45;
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
