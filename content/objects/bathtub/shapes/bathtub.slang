// Generated from bathtub.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "enamel" 2 "brass" (0 unused).
import sdf;

public struct SealBathtub : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.33 + 0.015)), float3((0.33 + 0.015), min(0.12 + 0.015, (0.33 + 0.015)), (0.33 + 0.015)));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.2, 1.0), b0.hi * float3(1.0, 1.2, 1.0)), max(b0.lo * float3(1.0, 1.2, 1.0), b0.hi * float3(1.0, 1.2, 1.0)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.33 + 0.02, 0.02, 0.33 + 0.02));
        Aabb b3 = b2.moved(float3(0.0, 0.12, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.grown(float3(0.21, 0.0, 0.0));
        Aabb b6 = b5.moved(float3(0.0, 0.6, 0.0));
        Aabb b7 = Aabb(min(min(float3(0.0, 0.22, 0.0), float3(0.04, 0.1, 0.03)), float3(0.06, 0.0, 0.05)), max(max(float3(0.0, 0.22, 0.0), float3(0.04, 0.1, 0.03)), float3(0.06, 0.0, 0.05))).grown(float3(max(0.035, 0.018)));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b9 = b8.moved(float3(0.06, 0.012, 0.05));
        Aabb b10 = b7.join(b9);
        Aabb b11 = b10.moved(float3(0.55, 0.0, 0.2));
        Aabb b12 = b11.mirrored(true, false, false);
        Aabb b13 = b12.mirrored(false, false, true);
        Aabb b14 = Aabb.around(float3(-0.7, 0.72, 0.0), float3(-0.7, 0.86, 0.0), 0.018);
        Aabb b15 = Aabb(min(min(float3(-0.7, 0.86, 0.0), float3(-0.7, 0.92, 0.0)), float3(-0.6, 0.88, 0.0)), max(max(float3(-0.7, 0.86, 0.0), float3(-0.7, 0.92, 0.0)), float3(-0.6, 0.88, 0.0))).grown(float3(max(0.016, 0.014)));
        Aabb b16 = b13.join(b14);
        Aabb b17 = b16.join(b15);
        Aabb b18 = b6.join(b17);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.6, 0.0);
        float3 p1 = elongated(p0, float3(0.21, 0.0, 0.0));
        Frame f2 = scaledUneven(p1, float3(1.0, 1.2, 1.0));
        R v3 = sdfBowl<R>(f2.p, 0.33, 0.12, 0.015, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p1 - float3(0.0, 0.12, 0.0);
        R v6 = sdfTorus<R>(p5, 0.33, 0.02, 1u);
        R v7 = R.opUnion(v4, v6);
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f9 = mirrorAcross(f8.p, float3(0.0, 0.0, 1.0));
        float3 p10 = f9.p - float3(0.55, 0.0, 0.2);
        R v11 = sdfCurve<R>(p10, float3(0.0, 0.22, 0.0), float3(0.04, 0.1, 0.03), float3(0.06, 0.0, 0.05), 0.035, 0.018, 2u);
        float3 p12 = p10 - float3(0.06, 0.012, 0.05);
        R v13 = sdfSphere<R>(p12, 0.022, 2u);
        R v14 = R.opUnion(v11, v13);
        R v15 = f9.apply(v14);
        R v16 = f8.apply(v15);
        R v17 = sdfCylinder<R>(p, float3(-0.7, 0.72, 0.0), float3(-0.7, 0.86, 0.0), 0.018, 0.006, 2u);
        R v18 = sdfCurve<R>(p, float3(-0.7, 0.86, 0.0), float3(-0.7, 0.92, 0.0), float3(-0.6, 0.88, 0.0), 0.016, 0.014, 2u);
        R v19 = R.opUnion(v16, v17);
        R v20 = R.opUnion(v19, v18);
        R v21 = R.opUnion(v7, v20);
        return v21;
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
