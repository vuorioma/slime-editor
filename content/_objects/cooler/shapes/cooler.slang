// Generated from cooler.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "blue" 2 "white" 3 "grey" (0 unused).
import sdf;

public struct SlimeCooler : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.275, 0.16, 0.175));
        Aabb b1 = b0.moved(float3(0.0, 0.16, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.28, 0.03, 0.18));
        Aabb b3 = b2.moved(float3(0.0, 0.34, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.02, 0.03, 0.03));
        Aabb b5 = b4.moved(float3(0.27, 0.3, 0.0));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = b3.join(b6);
        float3 c8 = float3(0.29, 0.3, 0.0);
        float3 c9 = float3(0.29, 0.37, 0.0);
        float3 c10 = float3(0.2, 0.385, 0.0);
        float3 c11 = float3(-0.2, 0.385, 0.0);
        float3 c12 = float3(-0.29, 0.37, 0.0);
        float3 c13 = float3(-0.29, 0.3, 0.0);
        Aabb b14 = Aabb.around(c8, c9, 0.0).join(Aabb.around(c9, c10, 0.0)).join(Aabb.around(c10, c11, 0.0)).join(Aabb.around(c11, c12, 0.0)).join(Aabb.around(c12, c13, 0.0));
        Aabb b15 = b14.grown(float3((0.01 * max(1.0, 1.0))));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.015, 0.005, 0.015));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.2, 0.05, 0.177));
        Aabb b19 = b15.join(b18);
        Aabb b20 = b1.join(b7);
        Aabb b21 = b20.join(b19);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.16, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.275, 0.16, 0.175), 0.03, 1u);
        float3 p2 = p - float3(0.0, 0.34, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.28, 0.03, 0.18), 0.025, 2u);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.27, 0.3, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.02, 0.03, 0.03), 0.01, 2u);
        R v7 = f4.apply(v6);
        R v8 = R.opUnion(v3, v7);
        float3 q9 = p;
        float3 c10 = float3(0.29, 0.3, 0.0);
        float3 c11 = float3(0.29, 0.37, 0.0);
        float3 c12 = float3(0.2, 0.385, 0.0);
        float3 c13 = float3(-0.2, 0.385, 0.0);
        float3 c14 = float3(-0.29, 0.37, 0.0);
        float3 c15 = float3(-0.29, 0.3, 0.0);
        CurveHit h16 = CurveHit.start();
        h16 = no_diff(curveLine(h16, q9, c10, c11));
        h16 = no_diff(curveLine(h16, q9, c11, c12));
        h16 = no_diff(curveLine(h16, q9, c12, c13));
        h16 = no_diff(curveLine(h16, q9, c13, c14));
        h16 = no_diff(curveLine(h16, q9, c14, c15));
        R v17 = sdfWire<R>(q9, h16, 0.01, 0.01 * 1.0, 3u);
        float3 p18 = p - float3(0.2, 0.05, 0.177);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), 90.0);
        R v20 = sdfCylinder<R>(f19.p, 0.015, 0.005, 0.003, 3u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v17, v21);
        R v23 = R.opUnion(v1, v8);
        R v24 = R.opUnion(v23, v22);
        return v24;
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
