// Generated from oak_tree.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "bark" 2 "leaves" (0 unused).
import sdf;

public struct SealOakTree : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 2.2, 0.0), max(0.32, 0.2));
        Aabb b1 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.6, 0.0), max(0.5, 0.0));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.grown(float3(abs(0.04)));
        Aabb b4 = Aabb(min(min(float3(0.0, 2.0, 0.0), float3(0.6, 2.6, 0.1)), float3(1.3, 3.4, 0.3)), max(max(float3(0.0, 2.0, 0.0), float3(0.6, 2.6, 0.1)), float3(1.3, 3.4, 0.3))).grown(float3(max(0.16, 0.06)));
        Aabb b5 = Aabb(min(min(float3(0.0, 2.1, 0.0), float3(-0.5, 2.8, -0.2)), float3(-1.2, 3.5, -0.5)), max(max(float3(0.0, 2.1, 0.0), float3(-0.5, 2.8, -0.2)), float3(-1.2, 3.5, -0.5))).grown(float3(max(0.15, 0.06)));
        Aabb b6 = Aabb(min(min(float3(0.0, 2.2, 0.0), float3(0.2, 3.0, -0.6)), float3(0.3, 3.7, -1.2)), max(max(float3(0.0, 2.2, 0.0), float3(0.2, 3.0, -0.6)), float3(0.3, 3.7, -1.2))).grown(float3(max(0.13, 0.05)));
        Aabb b7 = Aabb(min(min(float3(0.0, 2.2, 0.0), float3(0.0, 3.2, 0.2)), float3(-0.2, 4.2, 0.6)), max(max(float3(0.0, 2.2, 0.0), float3(0.0, 3.2, 0.2)), float3(-0.2, 4.2, 0.6))).grown(float3(max(0.14, 0.05)));
        Aabb b8 = b3.join(b4);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b9.join(b6);
        Aabb b11 = b10.join(b7);
        Aabb b12 = Aabb.centered(float3(0.0), float3(1.5));
        Aabb b13 = b12.moved(float3(0.0, 4.3, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(1.1));
        Aabb b15 = b14.moved(float3(1.3, 3.8, 0.4));
        Aabb b16 = Aabb.centered(float3(0.0), float3(1.15));
        Aabb b17 = b16.moved(float3(-1.3, 3.9, -0.5));
        Aabb b18 = Aabb.centered(float3(0.0), float3(1.0));
        Aabb b19 = b18.moved(float3(0.3, 3.9, -1.3));
        Aabb b20 = Aabb.centered(float3(0.0), float3(1.05));
        Aabb b21 = b20.moved(float3(-0.3, 4.0, 1.2));
        Aabb b22 = b13.join(b15);
        Aabb b23 = b22.join(b17);
        Aabb b24 = b23.join(b19);
        Aabb b25 = b24.join(b21);
        Aabb b26 = b25.grown(float3(0.6 * 0.25));
        Aabb b27 = b26.grown(float3(abs(0.25)));
        Aabb b28 = b11.join(b27);
        return b28;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCone<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 2.2, 0.0), 0.32, 0.2, 1u);
        R v1 = sdfCone<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 0.6, 0.0), 0.5, 0.0, 1u);
        R v2 = R.opUnion(v0, v1);
        R v3 = withNoise3(v2, p, 0.04, 3.0, 2, noise3Factor(0.04, 3.0, 2));
        R v4 = sdfCurve<R>(p, float3(0.0, 2.0, 0.0), float3(0.6, 2.6, 0.1), float3(1.3, 3.4, 0.3), 0.16, 0.06, 1u);
        R v5 = sdfCurve<R>(p, float3(0.0, 2.1, 0.0), float3(-0.5, 2.8, -0.2), float3(-1.2, 3.5, -0.5), 0.15, 0.06, 1u);
        R v6 = sdfCurve<R>(p, float3(0.0, 2.2, 0.0), float3(0.2, 3.0, -0.6), float3(0.3, 3.7, -1.2), 0.13, 0.05, 1u);
        R v7 = sdfCurve<R>(p, float3(0.0, 2.2, 0.0), float3(0.0, 3.2, 0.2), float3(-0.2, 4.2, 0.6), 0.14, 0.05, 1u);
        R v8 = R.opUnion(v3, v4);
        R v9 = R.opUnion(v8, v5);
        R v10 = R.opUnion(v9, v6);
        R v11 = R.opUnion(v10, v7);
        float3 p12 = p - float3(0.0, 4.3, 0.0);
        R v13 = sdfSphere<R>(p12, 1.5, 2u);
        float3 p14 = p - float3(1.3, 3.8, 0.4);
        R v15 = sdfSphere<R>(p14, 1.1, 2u);
        float3 p16 = p - float3(-1.3, 3.9, -0.5);
        R v17 = sdfSphere<R>(p16, 1.15, 2u);
        float3 p18 = p - float3(0.3, 3.9, -1.3);
        R v19 = sdfSphere<R>(p18, 1.0, 2u);
        float3 p20 = p - float3(-0.3, 4.0, 1.2);
        R v21 = sdfSphere<R>(p20, 1.05, 2u);
        R v22 = R.opSmoothUnion(v13, v15, 0.6);
        R v23 = R.opSmoothUnion(v22, v17, 0.6);
        R v24 = R.opSmoothUnion(v23, v19, 0.6);
        R v25 = R.opSmoothUnion(v24, v21, 0.6);
        R v26 = withNoise3(v25, p, 0.25, 1.6, 3, noise3Factor(0.25, 1.6, 3));
        R v27 = R.opUnion(v11, v26);
        return v27;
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
