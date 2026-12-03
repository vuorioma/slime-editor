// Generated from corn_cob.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "kernel" 2 "husk" (0 unused).
import sdf;

public struct SealCornCob : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.02, 0.08, 0.02));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.0055));
        Aabb b2 = Aabb(min(b1.lo * float3(0.6, 1.0, 1.0), b1.hi * float3(0.6, 1.0, 1.0)), max(b1.lo * float3(0.6, 1.0, 1.0), b1.hi * float3(0.6, 1.0, 1.0)));
        Aabb b3 = b2.moved(float3(0.021, 0.0, 0.0));
        Aabb b4 = b3.grown(float3(0.0, 0.009, 0.0) * (float3(1.0, 18.0, 1.0) - 1.0) * 0.5);
        Aabb b5 = b4.aroundY();
        Aabb b6 = b0.join(b5);
        Aabb b7 = Aabb(float3(b6.lo.x * max(1.0, 0.7), b6.lo.y, b6.lo.z * max(1.0, 0.7)), float3(b6.hi.x * max(1.0, 0.7), b6.hi.y, b6.hi.z * max(1.0, 0.7)));
        Aabb b8 = Aabb(min(min(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0)), max(max(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0))).grown(float3(max(0.012, 0.003)));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b10 = Aabb(min(min(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0)), max(max(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0))).grown(float3(max(0.012, 0.003)));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 120.0));
        Aabb b12 = Aabb(min(min(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0)), max(max(float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0)), float3(0.03, -0.2, 0.0))).grown(float3(max(0.012, 0.003)));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), 240.0));
        Aabb b14 = b9.join(b11);
        Aabb b15 = b14.join(b13);
        Aabb b16 = b7.join(b15);
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b18 = b17.moved(float3(0.0, 0.025, 0.0));
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.02, 0.08, 0.02));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.0055));
        Aabb b4 = Aabb(min(b3.lo * float3(0.6, 1.0, 1.0), b3.hi * float3(0.6, 1.0, 1.0)), max(b3.lo * float3(0.6, 1.0, 1.0), b3.hi * float3(0.6, 1.0, 1.0)));
        Aabb b5 = b4.moved(float3(0.021, 0.0, 0.0));
        Aabb b6 = b5.grown(float3(0.0, 0.009, 0.0) * (float3(1.0, 18.0, 1.0) - 1.0) * 0.5);
        Aabb b7 = b6.aroundY();
        Aabb b8 = b2.join(b7);
        Frame f9 = tapered(f1.p, 1.0, 0.7, 0.08, no_diff(taperFactor(1.0, 0.7, 0.08, length(max(abs(b8.lo.xz), abs(b8.hi.xz))))));
        R v10 = sdfCylinder<R>(f9.p, 0.02, 0.08, 0.0, 1u);
        Frame f11 = repeatedPolar(f9.p, 14);
        float3 p12 = repeatCentered(f11.p, float3(0.0, 0.009, 0.0), float3(1.0, 18.0, 1.0));
        float3 p13 = p12 - float3(0.021, 0.0, 0.0);
        Frame f14 = scaledUneven(p13, float3(0.6, 1.0, 1.0));
        R v15 = sdfSphere<R>(f14.p, 0.0055, 1u);
        R v16 = f14.apply(v15);
        R v17 = f11.apply(v16);
        R v18 = R.opUnion(v10, v17);
        R v19 = f9.apply(v18);
        Frame f20 = rotated(f1.p, float3(0.0, 1.0, 0.0), 0.0);
        R v21 = sdfCurve<R>(f20.p, float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0), float3(0.03, -0.2, 0.0), 0.012, 0.003, 2u);
        R v22 = f20.apply(v21);
        Frame f23 = rotated(f1.p, float3(0.0, 1.0, 0.0), 120.0);
        R v24 = sdfCurve<R>(f23.p, float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0), float3(0.03, -0.2, 0.0), 0.012, 0.003, 2u);
        R v25 = f23.apply(v24);
        Frame f26 = rotated(f1.p, float3(0.0, 1.0, 0.0), 240.0);
        R v27 = sdfCurve<R>(f26.p, float3(0.02, -0.08, 0.0), float3(0.05, -0.12, 0.0), float3(0.03, -0.2, 0.0), 0.012, 0.003, 2u);
        R v28 = f26.apply(v27);
        R v29 = R.opUnion(v22, v25);
        R v30 = R.opUnion(v29, v28);
        R v31 = R.opUnion(v19, v30);
        R v32 = f1.apply(v31);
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
