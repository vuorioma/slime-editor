// Generated from coffee_table.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "glass" (0 unused).
import sdf;

public struct SlimeCoffeeTable : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.3, 0.02, 0.3));
        Aabb b1 = b0.grown(float3(0.15, 0.0, 0.0));
        Aabb b2 = b1.moved(float3(0.0, 0.4, 0.0));
        Aabb b3 = Aabb.around(float3(0.45, 0.0, 0.2), float3(0.4, 0.39, 0.17), max(0.012, 0.022));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = b2.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.43, 0.006, 0.19));
        Aabb b8 = b7.moved(float3(0.0, 0.15, 0.0));
        Aabb b9 = b6.join(b8);
        return b9;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.4, 0.0);
        float3 p1 = elongated(p0, float3(0.15, 0.0, 0.0));
        R v2 = sdfCylinder<R>(p1, 0.3, 0.02, 0.012, 1u);
        Frame f3 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f4 = mirrorAcross(f3.p, float3(0.0, 0.0, 1.0));
        R v5 = sdfCone<R>(f4.p, float3(0.45, 0.0, 0.2), float3(0.4, 0.39, 0.17), 0.012, 0.022, 1u);
        R v6 = f4.apply(v5);
        R v7 = f3.apply(v6);
        R v8 = R.opUnion(v2, v7);
        float3 p9 = p - float3(0.0, 0.15, 0.0);
        R v10 = sdfBox<R>(p9, float3(0.43, 0.006, 0.19), 0.004, 2u);
        R v11 = R.opUnion(v8, v10);
        return v11;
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
