// Generated from trumpet.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "pearl" (0 unused).
import sdf;

public struct SealTrumpet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(-0.24, 0.0, 0.0), float3(0.05, 0.0, 0.0), 0.006);
        Aabb b1 = Aabb.centered(float3(0.0), float3(max(0.012, 0.006), 0.01, max(0.012, 0.006)));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b3 = b2.moved(float3(-0.245, 0.0, 0.0));
        Aabb b4 = Aabb(min(min(float3(0.05, 0.0, 0.0), float3(0.14, 0.0, 0.0)), float3(0.14, -0.04, 0.0)), max(max(float3(0.05, 0.0, 0.0), float3(0.14, 0.0, 0.0)), float3(0.14, -0.04, 0.0))).grown(float3(max(0.006, 0.006)));
        Aabb b5 = Aabb(min(min(float3(0.14, -0.04, 0.0), float3(0.14, -0.08, 0.0)), float3(0.05, -0.08, 0.0)), max(max(float3(0.14, -0.04, 0.0), float3(0.14, -0.08, 0.0)), float3(0.05, -0.08, 0.0))).grown(float3(max(0.006, 0.006)));
        Aabb b6 = Aabb.around(float3(0.05, -0.08, 0.0), float3(-0.1, -0.08, 0.0), 0.006);
        Aabb b7 = Aabb(min(min(float3(-0.1, -0.08, 0.0), float3(-0.16, -0.08, 0.0)), float3(-0.16, -0.04, 0.0)), max(max(float3(-0.1, -0.08, 0.0), float3(-0.16, -0.08, 0.0)), float3(-0.16, -0.04, 0.0))).grown(float3(max(0.006, 0.007)));
        Aabb b8 = Aabb(min(min(float3(-0.16, -0.04, 0.0), float3(-0.16, 0.04, 0.0)), float3(-0.08, 0.04, 0.0)), max(max(float3(-0.16, -0.04, 0.0), float3(-0.16, 0.04, 0.0)), float3(-0.08, 0.04, 0.0))).grown(float3(max(0.007, 0.008)));
        Aabb b9 = Aabb.around(float3(-0.08, 0.04, 0.0), float3(0.12, 0.04, 0.0), 0.008);
        Aabb b10 = Aabb.centered(float3(0.0), float3(max(0.01, 0.06), 0.06, max(0.01, 0.06)));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b12 = b11.moved(float3(0.17, 0.04, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.009, 0.045, 0.009));
        Aabb b14 = b13.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b15 = b14.moved(float3(-0.04, -0.02, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.006, 0.01, 0.006));
        Aabb b17 = b16.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b18 = b17.moved(float3(-0.04, 0.035, 0.0));
        Aabb b19 = b0.join(b3);
        Aabb b20 = b19.join(b4);
        Aabb b21 = b20.join(b5);
        Aabb b22 = b21.join(b6);
        Aabb b23 = b22.join(b7);
        Aabb b24 = b23.join(b8);
        Aabb b25 = b24.join(b9);
        Aabb b26 = b25.join(b12);
        Aabb b27 = b26.join(b15);
        Aabb b28 = b27.join(b18);
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.008, 0.003, 0.008));
        Aabb b30 = b29.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b31 = b30.moved(float3(-0.04, 0.048, 0.0));
        Aabb b32 = b28.join(b31);
        Aabb b33 = b32.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b34 = b33.moved(float3(0.0, 0.065, 0.0));
        return b34;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.065, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        R v2 = sdfCapsule<R>(f1.p, float3(-0.24, 0.0, 0.0), float3(0.05, 0.0, 0.0), 0.006, 1u);
        float3 p3 = f1.p - float3(-0.245, 0.0, 0.0);
        Frame f4 = rotated(p3, float3(0.0, 0.0, 1.0), 90.0);
        R v5 = sdfCone<R>(f4.p, 0.01, 0.012, 0.006, 1u);
        R v6 = f4.apply(v5);
        R v7 = sdfCurve<R>(f1.p, float3(0.05, 0.0, 0.0), float3(0.14, 0.0, 0.0), float3(0.14, -0.04, 0.0), 0.006, 0.006, 1u);
        R v8 = sdfCurve<R>(f1.p, float3(0.14, -0.04, 0.0), float3(0.14, -0.08, 0.0), float3(0.05, -0.08, 0.0), 0.006, 0.006, 1u);
        R v9 = sdfCapsule<R>(f1.p, float3(0.05, -0.08, 0.0), float3(-0.1, -0.08, 0.0), 0.006, 1u);
        R v10 = sdfCurve<R>(f1.p, float3(-0.1, -0.08, 0.0), float3(-0.16, -0.08, 0.0), float3(-0.16, -0.04, 0.0), 0.006, 0.007, 1u);
        R v11 = sdfCurve<R>(f1.p, float3(-0.16, -0.04, 0.0), float3(-0.16, 0.04, 0.0), float3(-0.08, 0.04, 0.0), 0.007, 0.008, 1u);
        R v12 = sdfCapsule<R>(f1.p, float3(-0.08, 0.04, 0.0), float3(0.12, 0.04, 0.0), 0.008, 1u);
        float3 p13 = f1.p - float3(0.17, 0.04, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), -90.0);
        R v15 = sdfCone<R>(f14.p, 0.06, 0.01, 0.06, 1u);
        R v16 = sdfCone<R>(f14.p, 0.065, 0.006, 0.057, 1u);
        R v17 = R.opSubtract(v15, v16);
        R v18 = f14.apply(v17);
        float3 p19 = f1.p - float3(-0.04, -0.02, 0.0);
        float3 p20 = repeatCentered(p19, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v21 = sdfCylinder<R>(p20, 0.009, 0.045, 0.002, 1u);
        float3 p22 = f1.p - float3(-0.04, 0.035, 0.0);
        float3 p23 = repeatCentered(p22, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v24 = sdfCylinder<R>(p23, 0.006, 0.01, 0.0, 1u);
        R v25 = R.opUnion(v2, v6);
        R v26 = R.opUnion(v25, v7);
        R v27 = R.opUnion(v26, v8);
        R v28 = R.opUnion(v27, v9);
        R v29 = R.opUnion(v28, v10);
        R v30 = R.opUnion(v29, v11);
        R v31 = R.opUnion(v30, v12);
        R v32 = R.opUnion(v31, v18);
        R v33 = R.opUnion(v32, v21);
        R v34 = R.opUnion(v33, v24);
        float3 p35 = f1.p - float3(-0.04, 0.048, 0.0);
        float3 p36 = repeatCentered(p35, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v37 = sdfCylinder<R>(p36, 0.008, 0.003, 0.002, 2u);
        R v38 = R.opUnion(v34, v37);
        R v39 = f1.apply(v38);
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
