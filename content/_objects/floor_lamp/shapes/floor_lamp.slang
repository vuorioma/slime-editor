// Generated from floor_lamp.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "bulb" 3 "shade" (0 unused).
import sdf;

public struct SlimeFloorLamp : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15, 0.015, 0.15));
        Aabb b1 = b0.moved(float3(0.0, 0.015, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.012, 0.7, 0.012));
        Aabb b3 = b2.moved(float3(0.0, 0.73, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.02));
        Aabb b5 = b4.moved(float3(0.0, 0.7, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.022, 0.03, 0.022));
        Aabb b7 = b6.moved(float3(0.0, 1.43, 0.0));
        Aabb b8 = b1.join(b3);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b9.join(b7);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b12 = b11.moved(float3(0.0, 1.5, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(max(0.23, 0.17), 0.16, max(0.23, 0.17)));
        Aabb b14 = b13.moved(float3(0.0, 1.5, 0.0));
        Aabb b15 = b10.join(b12);
        Aabb b16 = b15.join(b14);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.15, 0.015, 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.73, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.012, 0.7, 0.0, 1u);
        float3 p4 = p - float3(0.0, 0.7, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.02, 0.02, 0.006, 1u);
        float3 p6 = p - float3(0.0, 1.43, 0.0);
        R v7 = sdfCylinder<R>(p6, 0.022, 0.03, 0.006, 1u);
        R v8 = R.opUnion(v1, v3);
        R v9 = R.opUnion(v8, v5);
        R v10 = R.opUnion(v9, v7);
        float3 p11 = p - float3(0.0, 1.5, 0.0);
        R v12 = sdfSphere<R>(p11, 0.04, 2u);
        float3 p13 = p - float3(0.0, 1.5, 0.0);
        R v14 = sdfCone<R>(p13, 0.16, 0.23, 0.17, 3u);
        float3 p15 = p - float3(0.0, 1.5, 0.0);
        R v16 = sdfCone<R>(p15, 0.17, 0.225, 0.165, 3u);
        R v17 = R.opSubtract(v14, v16);
        R v18 = R.opUnion(v10, v12);
        R v19 = R.opUnion(v18, v17);
        return v19;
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
