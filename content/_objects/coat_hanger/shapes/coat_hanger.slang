// Generated from coat_hanger.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wire" (0 unused).
import sdf;

public struct SlimeCoatHanger : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        float3 c0 = float3(0.0, 0.13, 0.0);
        float3 c1 = float3(0.0, 0.16, 0.0);
        float3 c2 = float3(0.015, 0.175, 0.0);
        float3 c3 = float3(0.03, 0.16, 0.0);
        float3 c4 = float3(0.028, 0.14, 0.0);
        float3 c5 = float3(0.0, 0.12, 0.0);
        float3 c6 = float3(0.005, 0.105, 0.0);
        float3 c7 = float3(0.21, -0.02, 0.0);
        float3 c8 = float3(0.2, -0.04, 0.0);
        float3 c9 = float3(-0.2, -0.04, 0.0);
        float3 c10 = float3(-0.21, -0.02, 0.0);
        float3 c11 = float3(-0.005, 0.105, 0.0);
        float3 c12 = float3(0.005, 0.1, 0.0);
        Aabb b13 = Aabb.around(c0, c1, 0.0).join(Aabb.around(c1, c2, 0.0)).join(Aabb.around(c2, c3, 0.0)).join(Aabb.around(c3, c4, 0.0)).join(Aabb.around(c4, c5, 0.0)).join(Aabb.around(c5, c6, 0.0)).join(Aabb.around(c6, c7, 0.0)).join(Aabb.around(c7, c8, 0.0)).join(Aabb.around(c8, c9, 0.0)).join(Aabb.around(c9, c10, 0.0)).join(Aabb.around(c10, c11, 0.0)).join(Aabb.around(c11, c12, 0.0));
        Aabb b14 = b13.grown(float3((0.0018 * max(1.0, 1.0))));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b16 = b15.moved(float3(0.0, 0.0018, 0.0));
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0018, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        float3 q2 = f1.p;
        float3 c3 = float3(0.0, 0.13, 0.0);
        float3 c4 = float3(0.0, 0.16, 0.0);
        float3 c5 = float3(0.015, 0.175, 0.0);
        float3 c6 = float3(0.03, 0.16, 0.0);
        float3 c7 = float3(0.028, 0.14, 0.0);
        float3 c8 = float3(0.0, 0.12, 0.0);
        float3 c9 = float3(0.005, 0.105, 0.0);
        float3 c10 = float3(0.21, -0.02, 0.0);
        float3 c11 = float3(0.2, -0.04, 0.0);
        float3 c12 = float3(-0.2, -0.04, 0.0);
        float3 c13 = float3(-0.21, -0.02, 0.0);
        float3 c14 = float3(-0.005, 0.105, 0.0);
        float3 c15 = float3(0.005, 0.1, 0.0);
        CurveHit h16 = CurveHit.start();
        h16 = no_diff(curveLine(h16, q2, c3, c4));
        h16 = no_diff(curveLine(h16, q2, c4, c5));
        h16 = no_diff(curveLine(h16, q2, c5, c6));
        h16 = no_diff(curveLine(h16, q2, c6, c7));
        h16 = no_diff(curveLine(h16, q2, c7, c8));
        h16 = no_diff(curveLine(h16, q2, c8, c9));
        h16 = no_diff(curveLine(h16, q2, c9, c10));
        h16 = no_diff(curveLine(h16, q2, c10, c11));
        h16 = no_diff(curveLine(h16, q2, c11, c12));
        h16 = no_diff(curveLine(h16, q2, c12, c13));
        h16 = no_diff(curveLine(h16, q2, c13, c14));
        h16 = no_diff(curveLine(h16, q2, c14, c15));
        R v17 = sdfWire<R>(q2, h16, 0.0018, 0.0018 * 1.0, 1u);
        R v18 = f1.apply(v17);
        return v18;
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
