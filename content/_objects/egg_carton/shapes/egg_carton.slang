// Generated from egg_carton.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "card" 2 "egg" (0 unused).
import sdf;

public struct SlimeEggCarton : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.022 + 0.00075)), float3((0.022 + 0.00075), min(0.0 + 0.00075, (0.022 + 0.00075)), (0.022 + 0.00075)));
        Aabb b1 = b0.moved(float3(0.0, 0.024, 0.0));
        Aabb b2 = b1.grown(float3(0.05, 0.0, 0.05) * (float3(3.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.08, 0.0015, 0.055));
        Aabb b4 = b3.moved(float3(0.0, 0.024, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.08, 0.015, 0.055));
        Aabb b6 = b5.moved(float3(0.0, 0.015, -0.115));
        Aabb b7 = b2.join(b4);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb(float3(-0.021, -0.021, 0.0), float3(0.021, 1.7320508 * (0.021 - 0.016) + 0.016, 0.0));
        float r10 = max(abs(b9.lo.x + 0.0), abs(b9.hi.x + 0.0));
        Aabb b11 = Aabb(float3(-r10, b9.lo.y, -r10), float3(r10, b9.hi.y, r10));
        Aabb b12 = b11.grown(float3(0.05, 0.0, 0.05) * (float3(2.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(-0.025, 0.025, 0.0));
        Aabb b14 = b8.join(b13);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = repeatCentered(p, float3(0.05, 0.0, 0.05), float3(3.0, 1.0, 2.0));
        float3 p1 = p0 - float3(0.0, 0.024, 0.0);
        R v2 = sdfBowl<R>(p1, 0.022, 0.0, 0.00075, 1u);
        float3 p3 = p - float3(0.0, 0.024, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.08, 0.0015, 0.055), 0.0, 1u);
        float3 p5 = repeatCentered(p, float3(0.05, 0.0, 0.05), float3(3.0, 1.0, 2.0));
        R v6 = sdfCylinder<R>(p5, 0.021, 0.01, 0.0, 1u);
        R v7 = R.opSubtract(v4, v6);
        float3 p8 = p - float3(0.0, 0.015, -0.115);
        R v9 = sdfBox<R>(p8, float3(0.08, 0.015, 0.055), 0.0, 1u);
        float3 p10 = p8 - float3(0.0, 0.003, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.078, 0.015, 0.053), 0.0, 1u);
        R v12 = R.opSubtract(v9, v11);
        R v13 = R.opUnion(v2, v7);
        R v14 = R.opUnion(v13, v12);
        float3 p15 = p - float3(-0.025, 0.025, 0.0);
        float3 p16 = repeatCentered(p15, float3(0.05, 0.0, 0.05), float3(2.0, 1.0, 2.0));
        Frame f17 = revolved(p16, 0.0);
        R v18 = sdfEgg<R>(f17.p, 0.021, 0.016, 2u);
        R v19 = f17.apply(v18);
        R v20 = R.opUnion(v14, v19);
        return v20;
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
