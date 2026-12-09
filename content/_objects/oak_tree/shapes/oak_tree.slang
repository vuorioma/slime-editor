// Generated from oak_tree.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "bark" 2 "leaves" (0 unused).
import sdf;

public struct SlimeOakTree : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 2.2, 0.0), max(0.32, 0.2));
        Aabb b1 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.6, 0.0), max(0.5, 0.0));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.grown(float3(abs(0.04)));
        float3 c4 = float3(0.0, 2.0, 0.0);
        float3 c5 = float3(0.6, 2.6, 0.1);
        float3 c6 = float3(1.3, 3.4, 0.3);
        Aabb b7 = Aabb.around(c4, c6, 0.0).join(Aabb.around(c5, c5, 0.0));
        Aabb b8 = b7.grown(float3((0.16 * max(1.0, 0.375))));
        float3 c9 = float3(0.0, 2.1, 0.0);
        float3 c10 = float3(-0.5, 2.8, -0.2);
        float3 c11 = float3(-1.2, 3.5, -0.5);
        Aabb b12 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0));
        Aabb b13 = b12.grown(float3((0.15 * max(1.0, 0.4))));
        float3 c14 = float3(0.0, 2.2, 0.0);
        float3 c15 = float3(0.2, 3.0, -0.6);
        float3 c16 = float3(0.3, 3.7, -1.2);
        Aabb b17 = Aabb.around(c14, c16, 0.0).join(Aabb.around(c15, c15, 0.0));
        Aabb b18 = b17.grown(float3((0.13 * max(1.0, 0.3846))));
        float3 c19 = float3(0.0, 2.2, 0.0);
        float3 c20 = float3(0.0, 3.2, 0.2);
        float3 c21 = float3(-0.2, 4.2, 0.6);
        Aabb b22 = Aabb.around(c19, c21, 0.0).join(Aabb.around(c20, c20, 0.0));
        Aabb b23 = b22.grown(float3((0.14 * max(1.0, 0.3571))));
        Aabb b24 = b3.join(b8);
        Aabb b25 = b24.join(b13);
        Aabb b26 = b25.join(b18);
        Aabb b27 = b26.join(b23);
        Aabb b28 = Aabb.centered(float3(0.0), float3(1.5));
        Aabb b29 = b28.moved(float3(0.0, 4.3, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(1.1));
        Aabb b31 = b30.moved(float3(1.3, 3.8, 0.4));
        Aabb b32 = Aabb.centered(float3(0.0), float3(1.15));
        Aabb b33 = b32.moved(float3(-1.3, 3.9, -0.5));
        Aabb b34 = Aabb.centered(float3(0.0), float3(1.0));
        Aabb b35 = b34.moved(float3(0.3, 3.9, -1.3));
        Aabb b36 = Aabb.centered(float3(0.0), float3(1.05));
        Aabb b37 = b36.moved(float3(-0.3, 4.0, 1.2));
        Aabb b38 = b29.join(b31);
        Aabb b39 = b38.join(b33);
        Aabb b40 = b39.join(b35);
        Aabb b41 = b40.join(b37);
        Aabb b42 = b41.grown(float3(0.6 * 0.25));
        Aabb b43 = b42.grown(float3(abs(0.25)));
        Aabb b44 = b27.join(b43);
        return b44;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCone<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 2.2, 0.0), 0.32, 0.2, 1u);
        R v1 = sdfCone<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 0.6, 0.0), 0.5, 0.0, 1u);
        R v2 = R.opUnion(v0, v1);
        R v3 = withNoise3(v2, p, 0.04, 3.0, 2, noise3Factor(0.04, 3.0, 2));
        float3 q4 = p;
        float3 c5 = float3(0.0, 2.0, 0.0);
        float3 c6 = float3(0.6, 2.6, 0.1);
        float3 c7 = float3(1.3, 3.4, 0.3);
        CurveHit h8 = CurveHit.start();
        h8 = no_diff(curveQuadratic(h8, q4, c5, c6, c7));
        R v9 = sdfWire<R>(q4, h8, 0.16, 0.16 * 0.375, 1u);
        float3 q10 = p;
        float3 c11 = float3(0.0, 2.1, 0.0);
        float3 c12 = float3(-0.5, 2.8, -0.2);
        float3 c13 = float3(-1.2, 3.5, -0.5);
        CurveHit h14 = CurveHit.start();
        h14 = no_diff(curveQuadratic(h14, q10, c11, c12, c13));
        R v15 = sdfWire<R>(q10, h14, 0.15, 0.15 * 0.4, 1u);
        float3 q16 = p;
        float3 c17 = float3(0.0, 2.2, 0.0);
        float3 c18 = float3(0.2, 3.0, -0.6);
        float3 c19 = float3(0.3, 3.7, -1.2);
        CurveHit h20 = CurveHit.start();
        h20 = no_diff(curveQuadratic(h20, q16, c17, c18, c19));
        R v21 = sdfWire<R>(q16, h20, 0.13, 0.13 * 0.3846, 1u);
        float3 q22 = p;
        float3 c23 = float3(0.0, 2.2, 0.0);
        float3 c24 = float3(0.0, 3.2, 0.2);
        float3 c25 = float3(-0.2, 4.2, 0.6);
        CurveHit h26 = CurveHit.start();
        h26 = no_diff(curveQuadratic(h26, q22, c23, c24, c25));
        R v27 = sdfWire<R>(q22, h26, 0.14, 0.14 * 0.3571, 1u);
        R v28 = R.opUnion(v3, v9);
        R v29 = R.opUnion(v28, v15);
        R v30 = R.opUnion(v29, v21);
        R v31 = R.opUnion(v30, v27);
        float3 p32 = p - float3(0.0, 4.3, 0.0);
        R v33 = sdfSphere<R>(p32, 1.5, 2u);
        float3 p34 = p - float3(1.3, 3.8, 0.4);
        R v35 = sdfSphere<R>(p34, 1.1, 2u);
        float3 p36 = p - float3(-1.3, 3.9, -0.5);
        R v37 = sdfSphere<R>(p36, 1.15, 2u);
        float3 p38 = p - float3(0.3, 3.9, -1.3);
        R v39 = sdfSphere<R>(p38, 1.0, 2u);
        float3 p40 = p - float3(-0.3, 4.0, 1.2);
        R v41 = sdfSphere<R>(p40, 1.05, 2u);
        R v42 = R.opSmoothUnion(v33, v35, 0.6);
        R v43 = R.opSmoothUnion(v42, v37, 0.6);
        R v44 = R.opSmoothUnion(v43, v39, 0.6);
        R v45 = R.opSmoothUnion(v44, v41, 0.6);
        R v46 = withNoise3(v45, p, 0.25, 1.6, 3, noise3Factor(0.25, 1.6, 3));
        R v47 = R.opUnion(v31, v46);
        return v47;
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
