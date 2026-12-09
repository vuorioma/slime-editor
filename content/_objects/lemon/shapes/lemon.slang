// Generated from lemon.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "peel" 2 "stem" (0 unused).
import sdf;

public struct SlimeLemon : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.038, 0.029, 0.029));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.045), 0.0));
        float r2 = max(abs(b1.lo.x + 0.0), abs(b1.hi.x + 0.0));
        Aabb b3 = Aabb(float3(-r2, b1.lo.y, -r2), float3(r2, b1.hi.y, r2));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b5 = b0.join(b4);
        Aabb b6 = b5.grown(float3(0.015 * 0.25));
        Aabb b7 = b6.grown(float3(abs(6e-04)));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b9 = b8.moved(float3(0.046, 0.0, 0.0));
        Aabb b10 = b7.join(b9);
        Aabb b11 = b10.moved(float3(0.0, 0.029, 0.0));
        return b11;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.029, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.038, 0.029, 0.029), 1u);
        Frame f2 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        Frame f3 = revolved(f2.p, 0.0);
        R v4 = sdfLens<R>(f3.p, 0.015, 0.045, 1u);
        R v5 = f3.apply(v4);
        R v6 = f2.apply(v5);
        R v7 = R.opSmoothUnion(v1, v6, 0.015);
        R v8 = withNoise3(v7, p0, 6e-04, 90.0, 1, noise3Factor(6e-04, 90.0, 1));
        float3 p9 = p0 - float3(0.046, 0.0, 0.0);
        R v10 = sdfSphere<R>(p9, 0.004, 2u);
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
