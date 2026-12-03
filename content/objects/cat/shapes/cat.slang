// Generated from cat.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fur" 2 "eye" 3 "nose" (0 unused).
import sdf;

public struct SealCat : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.075));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.2, 1.1), b0.hi * float3(1.0, 1.2, 1.1)), max(b0.lo * float3(1.0, 1.2, 1.1), b0.hi * float3(1.0, 1.2, 1.1)));
        Aabb b2 = b1.moved(float3(0.0, 0.09, -0.01));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b4 = b3.moved(float3(0.0, 0.21, 0.02));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 0.7, 0.7), b5.hi * float3(1.0, 0.7, 0.7)), max(b5.lo * float3(1.0, 0.7, 0.7), b5.hi * float3(1.0, 0.7, 0.7)));
        Aabb b7 = b6.moved(float3(0.0, 0.195, 0.065));
        Aabb b8 = Aabb.centered(float3(0.0), float3(max(0.022, 0.0), 0.025, max(0.022, 0.0)));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), -15.0));
        Aabb b10 = b9.moved(float3(0.035, 0.26, 0.01));
        Aabb b11 = Aabb.around(float3(0.03, 0.12, 0.05), float3(0.035, 0.015, 0.07), 0.018);
        Aabb b12 = b10.join(b11);
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = b2.join(b4);
        Aabb b15 = b14.join(b7);
        Aabb b16 = b15.join(b13);
        Aabb b17 = b16.grown(float3(0.02 * 0.25));
        Aabb b18 = Aabb(min(min(float3(-0.05, 0.03, -0.06), float3(-0.14, 0.02, 0.04)), float3(-0.04, 0.012, 0.11)), max(max(float3(-0.05, 0.03, -0.06), float3(-0.14, 0.02, 0.04)), float3(-0.04, 0.012, 0.11))).grown(float3(max(0.018, 0.012)));
        Aabb b19 = b17.join(b18);
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.01));
        Aabb b21 = Aabb(min(b20.lo * float3(0.8, 1.0, 0.5), b20.hi * float3(0.8, 1.0, 0.5)), max(b20.lo * float3(0.8, 1.0, 0.5), b20.hi * float3(0.8, 1.0, 0.5)));
        Aabb b22 = b21.moved(float3(0.022, 0.22, 0.066));
        Aabb b23 = b22.mirrored(true, false, false);
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.005));
        Aabb b25 = b24.moved(float3(0.0, 0.2, 0.088));
        Aabb b26 = b19.join(b23);
        Aabb b27 = b26.join(b25);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.09, -0.01);
        Frame f1 = scaledUneven(p0, float3(1.0, 1.2, 1.1));
        R v2 = sdfSphere<R>(f1.p, 0.075, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.21, 0.02);
        R v5 = sdfSphere<R>(p4, 0.055, 1u);
        float3 p6 = p - float3(0.0, 0.195, 0.065);
        Frame f7 = scaledUneven(p6, float3(1.0, 0.7, 0.7));
        R v8 = sdfSphere<R>(f7.p, 0.03, 1u);
        R v9 = f7.apply(v8);
        Frame f10 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p11 = f10.p - float3(0.035, 0.26, 0.01);
        Frame f12 = rotated(p11, float3(0.0, 0.0, 1.0), -15.0);
        R v13 = sdfCone<R>(f12.p, 0.025, 0.022, 0.0, 1u);
        R v14 = f12.apply(v13);
        R v15 = sdfCapsule<R>(f10.p, float3(0.03, 0.12, 0.05), float3(0.035, 0.015, 0.07), 0.018, 1u);
        R v16 = R.opUnion(v14, v15);
        R v17 = f10.apply(v16);
        R v18 = R.opSmoothUnion(v3, v5, 0.02);
        R v19 = R.opSmoothUnion(v18, v9, 0.02);
        R v20 = R.opSmoothUnion(v19, v17, 0.02);
        R v21 = sdfCurve<R>(p, float3(-0.05, 0.03, -0.06), float3(-0.14, 0.02, 0.04), float3(-0.04, 0.012, 0.11), 0.018, 0.012, 1u);
        R v22 = R.opUnion(v20, v21);
        Frame f23 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p24 = f23.p - float3(0.022, 0.22, 0.066);
        Frame f25 = scaledUneven(p24, float3(0.8, 1.0, 0.5));
        R v26 = sdfSphere<R>(f25.p, 0.01, 2u);
        R v27 = f25.apply(v26);
        R v28 = f23.apply(v27);
        float3 p29 = p - float3(0.0, 0.2, 0.088);
        R v30 = sdfSphere<R>(p29, 0.005, 3u);
        R v31 = R.opUnion(v22, v28);
        R v32 = R.opUnion(v31, v30);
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
