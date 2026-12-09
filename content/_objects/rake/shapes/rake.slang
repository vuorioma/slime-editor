// Generated from rake.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" (0 unused).
import sdf;

public struct SlimeRake : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(-0.8, 0.016, 0.0), float3(0.74, 0.04, 0.0), 0.014);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.01, 0.01, 0.2));
        Aabb b2 = b1.moved(float3(0.76, 0.05, 0.0));
        float3 c3 = float3(0.0, 0.0, 0.0);
        float3 c4 = float3(0.03, -0.02, 0.0);
        float3 c5 = float3(0.05, -0.045, 0.0);
        Aabb b6 = Aabb.around(c3, c5, 0.0).join(Aabb.around(c4, c4, 0.0));
        Aabb b7 = b6.grown(float3((0.003 * max(1.0, 0.6667))));
        Aabb b8 = b7.grown(float3(0.0, 0.0, 0.034) * (float3(1.0, 1.0, 12.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.76, 0.05, 0.0));
        float3 c10 = float3(0.68, 0.038, 0.0);
        float3 c11 = float3(0.72, 0.06, 0.15);
        float3 c12 = float3(0.76, 0.05, 0.18);
        Aabb b13 = Aabb.around(c10, c12, 0.0).join(Aabb.around(c11, c11, 0.0));
        Aabb b14 = b13.grown(float3((0.004 * max(1.0, 1.0))));
        float3 c15 = float3(0.68, 0.038, 0.0);
        float3 c16 = float3(0.72, 0.06, -0.15);
        float3 c17 = float3(0.76, 0.05, -0.18);
        Aabb b18 = Aabb.around(c15, c17, 0.0).join(Aabb.around(c16, c16, 0.0));
        Aabb b19 = b18.grown(float3((0.004 * max(1.0, 1.0))));
        Aabb b20 = b2.join(b9);
        Aabb b21 = b20.join(b14);
        Aabb b22 = b21.join(b19);
        Aabb b23 = b0.join(b22);
        return b23;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(-0.8, 0.016, 0.0), float3(0.74, 0.04, 0.0), 0.014, 0.004, 1u);
        float3 p1 = p - float3(0.76, 0.05, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.01, 0.01, 0.2), 0.004, 2u);
        float3 p3 = p - float3(0.76, 0.05, 0.0);
        float3 p4 = repeatCentered(p3, float3(0.0, 0.0, 0.034), float3(1.0, 1.0, 12.0));
        float3 q5 = p4;
        float3 c6 = float3(0.0, 0.0, 0.0);
        float3 c7 = float3(0.03, -0.02, 0.0);
        float3 c8 = float3(0.05, -0.045, 0.0);
        CurveHit h9 = CurveHit.start();
        h9 = no_diff(curveQuadratic(h9, q5, c6, c7, c8));
        R v10 = sdfWire<R>(q5, h9, 0.003, 0.003 * 0.6667, 2u);
        float3 q11 = p;
        float3 c12 = float3(0.68, 0.038, 0.0);
        float3 c13 = float3(0.72, 0.06, 0.15);
        float3 c14 = float3(0.76, 0.05, 0.18);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveQuadratic(h15, q11, c12, c13, c14));
        R v16 = sdfWire<R>(q11, h15, 0.004, 0.004 * 1.0, 2u);
        float3 q17 = p;
        float3 c18 = float3(0.68, 0.038, 0.0);
        float3 c19 = float3(0.72, 0.06, -0.15);
        float3 c20 = float3(0.76, 0.05, -0.18);
        CurveHit h21 = CurveHit.start();
        h21 = no_diff(curveQuadratic(h21, q17, c18, c19, c20));
        R v22 = sdfWire<R>(q17, h21, 0.004, 0.004 * 1.0, 2u);
        R v23 = R.opUnion(v2, v10);
        R v24 = R.opUnion(v23, v16);
        R v25 = R.opUnion(v24, v22);
        R v26 = R.opUnion(v0, v25);
        return v26;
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
