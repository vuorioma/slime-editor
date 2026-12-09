// Generated from snail.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "eye" 3 "shell" (0 unused).
import sdf;

public struct SlimeSnail : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.35, 0.5), b0.hi * float3(1.0, 0.35, 0.5)), max(b0.lo * float3(1.0, 0.35, 0.5), b0.hi * float3(1.0, 0.35, 0.5)));
        Aabb b2 = b1.moved(float3(0.0, 0.01, 0.0));
        Aabb b3 = Aabb.around(float3(0.04, 0.015, 0.0), float3(0.05, 0.035, 0.0), 0.012);
        Aabb b4 = b2.join(b3);
        Aabb b5 = b4.grown(float3(0.01 * 0.25));
        Aabb b6 = Aabb.around(float3(0.05, 0.035, 0.004), float3(0.06, 0.06, 0.012), 0.0025);
        Aabb b7 = b6.mirrored(false, false, true);
        Aabb b8 = b5.join(b7);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b10 = b9.moved(float3(0.06, 0.061, 0.012));
        Aabb b11 = b10.mirrored(false, false, true);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.018 + 0.01275, 0.01275, 0.018 + 0.01275));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.moved(float3(0.012, 0.0, 0.0));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.01296 + 0.00918, 0.00918, 0.01296 + 0.00918));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.00864, 0.0, 0.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), 100.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.0093312 + 0.0066096, 0.0066096, 0.0093312 + 0.0066096));
        Aabb b21 = b20.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b22 = b21.moved(float3(0.0062208, 0.0, 0.0));
        Aabb b23 = b22.turned(rotationAbout(float3(0.0, 0.0, 1.0), 200.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.006718464 + 0.004758912, 0.004758912, 0.006718464 + 0.004758912));
        Aabb b25 = b24.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b26 = b25.moved(float3(0.004478976, 0.0, 0.0));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 300.0));
        Aabb b28 = b15.join(b19);
        Aabb b29 = b28.join(b23);
        Aabb b30 = b29.join(b27);
        Aabb b31 = b30.moved(float3(-0.005, 0.045, 0.0));
        Aabb b32 = b8.join(b11);
        Aabb b33 = b32.join(b31);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.01, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.35, 0.5));
        R v2 = sdfSphere<R>(f1.p, 0.05, 1u);
        R v3 = f1.apply(v2);
        R v4 = sdfCapsule<R>(p, float3(0.04, 0.015, 0.0), float3(0.05, 0.035, 0.0), 0.012, 1u);
        R v5 = R.opSmoothUnion(v3, v4, 0.01);
        Frame f6 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v7 = sdfCapsule<R>(f6.p, float3(0.05, 0.035, 0.004), float3(0.06, 0.06, 0.012), 0.0025, 1u);
        R v8 = f6.apply(v7);
        R v9 = R.opUnion(v5, v8);
        Frame f10 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p11 = f10.p - float3(0.06, 0.061, 0.012);
        R v12 = sdfSphere<R>(p11, 0.004, 2u);
        R v13 = f10.apply(v12);
        float3 p14 = p - float3(-0.005, 0.045, 0.0);
        Frame f15 = rotated(p14, float3(0.0, 0.0, 1.0), 0.0);
        float3 p16 = f15.p - float3(0.012, 0.0, 0.0);
        Frame f17 = rotated(p16, float3(1.0, 0.0, 0.0), 90.0);
        R v18 = sdfTorus<R>(f17.p, 0.018, 0.01275, 3u);
        R v19 = f17.apply(v18);
        R v20 = f15.apply(v19);
        Frame f21 = rotated(p14, float3(0.0, 0.0, 1.0), 100.0);
        float3 p22 = f21.p - float3(0.00864, 0.0, 0.0);
        Frame f23 = rotated(p22, float3(1.0, 0.0, 0.0), 90.0);
        R v24 = sdfTorus<R>(f23.p, 0.01296, 0.00918, 3u);
        R v25 = f23.apply(v24);
        R v26 = f21.apply(v25);
        Frame f27 = rotated(p14, float3(0.0, 0.0, 1.0), 200.0);
        float3 p28 = f27.p - float3(0.0062208, 0.0, 0.0);
        Frame f29 = rotated(p28, float3(1.0, 0.0, 0.0), 90.0);
        R v30 = sdfTorus<R>(f29.p, 0.0093312, 0.0066096, 3u);
        R v31 = f29.apply(v30);
        R v32 = f27.apply(v31);
        Frame f33 = rotated(p14, float3(0.0, 0.0, 1.0), 300.0);
        float3 p34 = f33.p - float3(0.004478976, 0.0, 0.0);
        Frame f35 = rotated(p34, float3(1.0, 0.0, 0.0), 90.0);
        R v36 = sdfTorus<R>(f35.p, 0.006718464, 0.004758912, 3u);
        R v37 = f35.apply(v36);
        R v38 = f33.apply(v37);
        R v39 = R.opUnion(v20, v26);
        R v40 = R.opUnion(v39, v32);
        R v41 = R.opUnion(v40, v38);
        R v42 = R.opUnion(v9, v13);
        R v43 = R.opUnion(v42, v41);
        return v43;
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
