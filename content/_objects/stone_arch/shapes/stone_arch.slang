// Generated from stone_arch.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" (0 unused).
import sdf;

public struct SlimeStoneArch : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.35, 0.15, 0.35));
        Aabb b1 = b0.moved(float3(1.2, 0.15, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.3, 0.19, 0.3));
        Aabb b3 = b2.grown(float3(0.0, 0.4, 0.0) * (float3(1.0, 4.0, 1.0) - 1.0) * 0.5);
        Aabb b4 = b3.moved(float3(1.2, 1.15, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.34, 0.06, 0.33));
        Aabb b6 = b5.moved(float3(1.2, 2.04, 0.0));
        Aabb b7 = b1.join(b4);
        Aabb b8 = b7.join(b6);
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = Aabb.centered(float3(0.0), float3(float2(1.5), 0.0));
        Aabb b11 = Aabb(float3(b10.lo.xy, -0.3), float3(b10.hi.xy, 0.3));
        Aabb b12 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b13 = overlap(b11, b12);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.18, 0.23, 0.33));
        Aabb b15 = b14.moved(float3(0.0, 1.3, 0.0));
        Aabb b16 = b13.join(b15);
        Aabb b17 = b16.moved(float3(0.0, 2.1, 0.0));
        Aabb b18 = b9.join(b17);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(1.2, 0.15, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.35, 0.15, 0.35), 0.02, 1u);
        float3 p3 = f0.p - float3(1.2, 1.15, 0.0);
        float3 p4 = repeatCentered(p3, float3(0.0, 0.4, 0.0), float3(1.0, 4.0, 1.0));
        R v5 = sdfBox<R>(p4, float3(0.3, 0.19, 0.3), 0.03, 1u);
        float3 p6 = f0.p - float3(1.2, 2.04, 0.0);
        R v7 = sdfBox<R>(p6, float3(0.34, 0.06, 0.33), 0.01, 1u);
        R v8 = R.opUnion(v2, v5);
        R v9 = R.opUnion(v8, v7);
        R v10 = f0.apply(v9);
        float3 p11 = p - float3(0.0, 2.1, 0.0);
        Extrusion e12 = extruded(p11, 0.3);
        R v13 = sdfCircle<R>(e12.p, 1.5, 1u);
        R v14 = sdfCircle<R>(e12.p, 0.9, 1u);
        R v15 = R.opSubtract(v13, v14);
        R v16 = e12.apply(v15);
        R v17 = sdfPlane<R>(p11, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v18 = R.opIntersect(v16, v17);
        float3 p19 = p11 - float3(0.0, 1.3, 0.0);
        R v20 = sdfBox<R>(p19, float3(0.18, 0.23, 0.33), 0.02, 1u);
        R v21 = R.opUnion(v18, v20);
        R v22 = R.opUnion(v10, v21);
        return v22;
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
