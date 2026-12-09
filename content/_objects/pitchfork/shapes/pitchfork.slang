// Generated from pitchfork.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" (0 unused).
import sdf;

public struct SlimePitchfork : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.42, 0.0), float3(0.0, 1.5, 0.0), 0.015);
        Aabb b1 = Aabb.around(float3(0.0, 0.36, 0.0), float3(0.0, 0.45, 0.0), 0.018);
        float3 c2 = float3(0.0, 0.37, 0.0);
        float3 c3 = float3(0.0, 0.33, 0.0);
        float3 c4 = float3(0.0, 0.3, 0.0);
        Aabb b5 = Aabb.around(c2, c4, 0.0).join(Aabb.around(c3, c3, 0.0));
        Aabb b6 = b5.grown(float3((0.012 * max(1.0, 0.8333))));
        float3 c7 = float3(0.0, 0.31, 0.0);
        float3 c8 = float3(-0.077, 0.27, 0.0);
        float3 c9 = float3(-0.07, 0.0, 0.02);
        Aabb b10 = Aabb.around(c7, c9, 0.0).join(Aabb.around(c8, c8, 0.0));
        Aabb b11 = b10.grown(float3((0.006 * max(1.0, 0.5))));
        float3 c12 = float3(0.0, 0.31, 0.0);
        float3 c13 = float3(0.0, 0.27, 0.0);
        float3 c14 = float3(0.0, 0.0, 0.02);
        Aabb b15 = Aabb.around(c12, c14, 0.0).join(Aabb.around(c13, c13, 0.0));
        Aabb b16 = b15.grown(float3((0.006 * max(1.0, 0.5))));
        float3 c17 = float3(0.0, 0.31, 0.0);
        float3 c18 = float3(0.077, 0.27, 0.0);
        float3 c19 = float3(0.07, 0.0, 0.02);
        Aabb b20 = Aabb.around(c17, c19, 0.0).join(Aabb.around(c18, c18, 0.0));
        Aabb b21 = b20.grown(float3((0.006 * max(1.0, 0.5))));
        Aabb b22 = b1.join(b6);
        Aabb b23 = b22.join(b11);
        Aabb b24 = b23.join(b16);
        Aabb b25 = b24.join(b21);
        Aabb b26 = b0.join(b25);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(0.0, 0.42, 0.0), float3(0.0, 1.5, 0.0), 0.015, 0.005, 1u);
        R v1 = sdfCylinder<R>(p, float3(0.0, 0.36, 0.0), float3(0.0, 0.45, 0.0), 0.018, 0.003, 2u);
        float3 q2 = p;
        float3 c3 = float3(0.0, 0.37, 0.0);
        float3 c4 = float3(0.0, 0.33, 0.0);
        float3 c5 = float3(0.0, 0.3, 0.0);
        CurveHit h6 = CurveHit.start();
        h6 = no_diff(curveQuadratic(h6, q2, c3, c4, c5));
        R v7 = sdfWire<R>(q2, h6, 0.012, 0.012 * 0.8333, 2u);
        float3 q8 = p;
        float3 c9 = float3(0.0, 0.31, 0.0);
        float3 c10 = float3(-0.077, 0.27, 0.0);
        float3 c11 = float3(-0.07, 0.0, 0.02);
        CurveHit h12 = CurveHit.start();
        h12 = no_diff(curveQuadratic(h12, q8, c9, c10, c11));
        R v13 = sdfWire<R>(q8, h12, 0.006, 0.006 * 0.5, 2u);
        float3 q14 = p;
        float3 c15 = float3(0.0, 0.31, 0.0);
        float3 c16 = float3(0.0, 0.27, 0.0);
        float3 c17 = float3(0.0, 0.0, 0.02);
        CurveHit h18 = CurveHit.start();
        h18 = no_diff(curveQuadratic(h18, q14, c15, c16, c17));
        R v19 = sdfWire<R>(q14, h18, 0.006, 0.006 * 0.5, 2u);
        float3 q20 = p;
        float3 c21 = float3(0.0, 0.31, 0.0);
        float3 c22 = float3(0.077, 0.27, 0.0);
        float3 c23 = float3(0.07, 0.0, 0.02);
        CurveHit h24 = CurveHit.start();
        h24 = no_diff(curveQuadratic(h24, q20, c21, c22, c23));
        R v25 = sdfWire<R>(q20, h24, 0.006, 0.006 * 0.5, 2u);
        R v26 = R.opUnion(v1, v7);
        R v27 = R.opUnion(v26, v13);
        R v28 = R.opUnion(v27, v19);
        R v29 = R.opUnion(v28, v25);
        R v30 = R.opUnion(v0, v29);
        return v30;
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
