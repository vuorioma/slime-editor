// Generated from frog.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "belly" 2 "skin" 3 "eye" 4 "mouth" (0 unused).
import sdf;

public struct SlimeFrog : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b1 = Aabb(min(b0.lo * float3(1.3, 0.8, 1.0), b0.hi * float3(1.3, 0.8, 1.0)), max(b0.lo * float3(1.3, 0.8, 1.0), b0.hi * float3(1.3, 0.8, 1.0)));
        Aabb b2 = b1.moved(float3(0.0, 0.035, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b4 = Aabb(min(b3.lo * float3(1.4, 0.7, 0.7), b3.hi * float3(1.4, 0.7, 0.7)), max(b3.lo * float3(1.4, 0.7, 0.7), b3.hi * float3(1.4, 0.7, 0.7)));
        Aabb b5 = b4.moved(float3(-0.025, 0.02, 0.04));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b7 = Aabb(min(b6.lo * float3(1.6, 0.4, 0.6), b6.hi * float3(1.6, 0.4, 0.6)), max(b6.lo * float3(1.6, 0.4, 0.6), b6.hi * float3(1.6, 0.4, 0.6)));
        Aabb b8 = b7.moved(float3(0.012, 0.01, 0.055));
        Aabb b9 = Aabb.around(float3(0.035, 0.03, 0.025), float3(0.05, 0.005, 0.035), 0.008);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.014));
        Aabb b11 = b10.moved(float3(0.035, 0.065, 0.02));
        Aabb b12 = b5.join(b8);
        Aabb b13 = b12.join(b9);
        Aabb b14 = b13.join(b11);
        Aabb b15 = b14.mirrored(false, false, true);
        Aabb b16 = b2.join(b15);
        Aabb b17 = b16.grown(float3(0.012 * 0.25));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b19 = b18.moved(float3(0.042, 0.068, 0.022));
        Aabb b20 = b19.mirrored(false, false, true);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.03 + 0.001, 0.001, 0.03 + 0.001));
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b23 = b22.moved(float3(0.05, 0.04, 0.0));
        Aabb b24 = b17.join(b20);
        Aabb b25 = b24.join(b23);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.3, 0.8, 1.0));
        R v2 = sdfSphere<R>(f1.p, 0.04, 2u);
        R v3 = f1.apply(v2);
        Frame f4 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p5 = f4.p - float3(-0.025, 0.02, 0.04);
        Frame f6 = scaledUneven(p5, float3(1.4, 0.7, 0.7));
        R v7 = sdfSphere<R>(f6.p, 0.025, 2u);
        R v8 = f6.apply(v7);
        float3 p9 = f4.p - float3(0.012, 0.01, 0.055);
        Frame f10 = scaledUneven(p9, float3(1.6, 0.4, 0.6));
        R v11 = sdfSphere<R>(f10.p, 0.02, 2u);
        R v12 = f10.apply(v11);
        R v13 = sdfCapsule<R>(f4.p, float3(0.035, 0.03, 0.025), float3(0.05, 0.005, 0.035), 0.008, 2u);
        float3 p14 = f4.p - float3(0.035, 0.065, 0.02);
        R v15 = sdfSphere<R>(p14, 0.014, 2u);
        R v16 = R.opUnion(v8, v12);
        R v17 = R.opUnion(v16, v13);
        R v18 = R.opUnion(v17, v15);
        R v19 = f4.apply(v18);
        R v20 = R.opSmoothUnion(v3, v19, 0.012);
        float3 p21 = p - float3(0.03, 0.015, 0.0);
        Frame f22 = scaledUneven(p21, float3(1.0, 0.6, 1.0));
        float v23 = sdfSphere<float>(f22.p, 0.04, 0u);
        float v24 = f22.apply(v23);
        R v25 = v24 < 0.0 ? v20.withSlot(1u) : v20;
        Frame f26 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p27 = f26.p - float3(0.042, 0.068, 0.022);
        R v28 = sdfSphere<R>(p27, 0.008, 3u);
        R v29 = f26.apply(v28);
        float3 p30 = p - float3(0.05, 0.04, 0.0);
        Frame f31 = rotated(p30, float3(1.0, 0.0, 0.0), 90.0);
        R v32 = sdfCappedTorus<R>(f31.p, 0.03, 0.001, 60.0, 4u);
        R v33 = f31.apply(v32);
        R v34 = R.opUnion(v25, v29);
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
