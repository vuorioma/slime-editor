// Generated from birdcage.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "bird" 3 "beak" 4 "eye" (0 unused).
import sdf;

public struct SealBirdcage : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.18, 0.02, 0.18));
        Aabb b1 = b0.moved(float3(0.0, 0.02, 0.0));
        Aabb b2 = Aabb(min(min(float3(0.17, 0.04, 0.0), float3(0.19, 0.42, 0.0)), float3(0.0, 0.5, 0.0)), max(max(float3(0.17, 0.04, 0.0), float3(0.19, 0.42, 0.0)), float3(0.0, 0.5, 0.0))).grown(float3(max(0.003, 0.003)));
        Aabb b3 = b2.aroundY();
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.177 + 0.003, 0.003, 0.177 + 0.003));
        Aabb b5 = b4.moved(float3(0.0, 0.16, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.181 + 0.003, 0.003, 0.181 + 0.003));
        Aabb b7 = b6.moved(float3(0.0, 0.3, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.03 + 0.004, 0.004, 0.03 + 0.004));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.moved(float3(0.0, 0.53, 0.0));
        Aabb b11 = Aabb.around(float3(-0.17, 0.2, 0.0), float3(0.17, 0.2, 0.0), 0.005);
        Aabb b12 = b1.join(b3);
        Aabb b13 = b12.join(b5);
        Aabb b14 = b13.join(b7);
        Aabb b15 = b14.join(b10);
        Aabb b16 = b15.join(b11);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b18 = Aabb(min(b17.lo * float3(1.4, 1.0, 1.0), b17.hi * float3(1.4, 1.0, 1.0)), max(b17.lo * float3(1.4, 1.0, 1.0), b17.hi * float3(1.4, 1.0, 1.0)));
        Aabb b19 = b18.moved(float3(0.0, 0.04, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.018));
        Aabb b21 = b20.moved(float3(0.03, 0.07, 0.0));
        Aabb b22 = Aabb(min(min(float3(-0.02, 0.04, 0.0), float3(-0.05, 0.04, 0.0)), float3(-0.07, 0.03, 0.0)), max(max(float3(-0.02, 0.04, 0.0), float3(-0.05, 0.04, 0.0)), float3(-0.07, 0.03, 0.0))).grown(float3(max(0.012, 0.004)));
        Aabb b23 = b19.join(b21);
        Aabb b24 = b23.join(b22);
        Aabb b25 = Aabb.centered(float3(0.0), float3(max(0.006, 0.0), 0.007, max(0.006, 0.0)));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b27 = b26.moved(float3(0.05, 0.07, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.003));
        Aabb b29 = b28.moved(float3(0.038, 0.076, 0.012));
        Aabb b30 = b29.mirrored(false, false, true);
        Aabb b31 = b24.join(b27);
        Aabb b32 = b31.join(b30);
        Aabb b33 = b32.moved(float3(0.02, 0.2, 0.0));
        Aabb b34 = b16.join(b33);
        return b34;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.18, 0.02, 0.01, 1u);
        Frame f2 = repeatedPolar(p, 24);
        R v3 = sdfCurve<R>(f2.p, float3(0.17, 0.04, 0.0), float3(0.19, 0.42, 0.0), float3(0.0, 0.5, 0.0), 0.003, 0.003, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p - float3(0.0, 0.16, 0.0);
        R v6 = sdfTorus<R>(p5, 0.177, 0.003, 1u);
        float3 p7 = p - float3(0.0, 0.3, 0.0);
        R v8 = sdfTorus<R>(p7, 0.181, 0.003, 1u);
        float3 p9 = p - float3(0.0, 0.53, 0.0);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v11 = sdfTorus<R>(f10.p, 0.03, 0.004, 1u);
        R v12 = f10.apply(v11);
        R v13 = sdfCylinder<R>(p, float3(-0.17, 0.2, 0.0), float3(0.17, 0.2, 0.0), 0.005, 0.0, 1u);
        R v14 = R.opUnion(v1, v4);
        R v15 = R.opUnion(v14, v6);
        R v16 = R.opUnion(v15, v8);
        R v17 = R.opUnion(v16, v12);
        R v18 = R.opUnion(v17, v13);
        float3 p19 = p - float3(0.02, 0.2, 0.0);
        float3 p20 = p19 - float3(0.0, 0.04, 0.0);
        Frame f21 = scaledUneven(p20, float3(1.4, 1.0, 1.0));
        R v22 = sdfSphere<R>(f21.p, 0.025, 2u);
        R v23 = f21.apply(v22);
        float3 p24 = p19 - float3(0.03, 0.07, 0.0);
        R v25 = sdfSphere<R>(p24, 0.018, 2u);
        R v26 = sdfCurve<R>(p19, float3(-0.02, 0.04, 0.0), float3(-0.05, 0.04, 0.0), float3(-0.07, 0.03, 0.0), 0.012, 0.004, 2u);
        R v27 = R.opUnion(v23, v25);
        R v28 = R.opUnion(v27, v26);
        float3 p29 = p19 - float3(0.05, 0.07, 0.0);
        Frame f30 = rotated(p29, float3(0.0, 0.0, 1.0), -90.0);
        R v31 = sdfCone<R>(f30.p, 0.007, 0.006, 0.0, 3u);
        R v32 = f30.apply(v31);
        Frame f33 = mirrorAcross(p19, float3(0.0, 0.0, 1.0));
        float3 p34 = f33.p - float3(0.038, 0.076, 0.012);
        R v35 = sdfSphere<R>(p34, 0.003, 4u);
        R v36 = f33.apply(v35);
        R v37 = R.opUnion(v28, v32);
        R v38 = R.opUnion(v37, v36);
        R v39 = R.opUnion(v18, v38);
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
