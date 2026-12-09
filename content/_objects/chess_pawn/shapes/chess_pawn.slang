// Generated from chess_pawn.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" (0 unused).
import sdf;

public struct SlimeChessPawn : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.017, 0.0), 0.0)), float3(float2(0.017, 0.004), 0.0)), float3(float2(0.015, 0.006), 0.0)), float3(float2(0.016, 0.009), 0.0)), float3(float2(0.013, 0.012), 0.0)), float3(float2(0.008, 0.02), 0.0)), float3(float2(0.006, 0.034), 0.0)), float3(float2(0.011, 0.036), 0.0)), float3(float2(0.011, 0.039), 0.0)), float3(float2(0.007, 0.041), 0.0)), float3(float2(0.0, 0.041), 0.0)), max(max(max(max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.017, 0.0), 0.0)), float3(float2(0.017, 0.004), 0.0)), float3(float2(0.015, 0.006), 0.0)), float3(float2(0.016, 0.009), 0.0)), float3(float2(0.013, 0.012), 0.0)), float3(float2(0.008, 0.02), 0.0)), float3(float2(0.006, 0.034), 0.0)), float3(float2(0.011, 0.036), 0.0)), float3(float2(0.011, 0.039), 0.0)), float3(float2(0.007, 0.041), 0.0)), float3(float2(0.0, 0.041), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b4 = b3.moved(float3(0.0, 0.052, 0.0));
        Aabb b5 = b2.join(b4);
        return b5;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[12] = { float2(0.0, 0.0), float2(0.017, 0.0), float2(0.017, 0.004), float2(0.015, 0.006), float2(0.016, 0.009), float2(0.013, 0.012), float2(0.008, 0.02), float2(0.006, 0.034), float2(0.011, 0.036), float2(0.011, 0.039), float2(0.007, 0.041), float2(0.0, 0.041) };
        R v2 = sdfPolygon<R, 12>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.052, 0.0);
        R v5 = sdfSphere<R>(p4, 0.012, 1u);
        R v6 = R.opUnion(v3, v5);
        return v6;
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
