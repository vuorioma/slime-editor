// Generated from content/_objects/basketball/shapes/basketball.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "seam" 2 "leather" (0 unused).
import sdf;

public struct SlimeBasketball : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.003, 0.15, 0.15));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.15, 0.15, 0.003));
        Aabb b2 = Aabb.around(float3(-0.2, 0.0, 0.0), float3(0.2, 0.0, 0.0), 0.09);
        Aabb b3 = b2.grown(float3(0.003 * 1.0));
        Aabb b4 = b0.join(b1);
        Aabb b5 = b4.join(b3);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.12));
        Aabb b7 = b6.grown(float3(abs(6e-04)));
        Aabb b8 = b5.join(b7);
        Aabb b9 = b8.moved(float3(0.0, 0.12, 0.0));
        return b9;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.12, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.003, 0.15, 0.15), 0.0, 1u);
        R v2 = sdfBox<R>(p0, float3(0.15, 0.15, 0.003), 0.0, 1u);
        R v3 = sdfCylinder<R>(p0, float3(-0.2, 0.0, 0.0), float3(0.2, 0.0, 0.0), 0.09, 0.0, 1u);
        R v4 = skinned(v3, 0.003, 0.0);
        R v5 = R.opUnion(v1, v2);
        R v6 = R.opUnion(v5, v4);
        R v7 = sdfSphere<R>(p0, 0.12, 2u);
        R v8 = withNoise3(v7, p0, 6e-04, 120.0, 1, noise3Factor(6e-04, 120.0, 1));
        R v9 = R.opUnion(v6, v8);
        return v9;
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

    // smoothstep, differentiable, for a function's point.
    [Differentiable]
    static float smoothstepD(float a, float b, float x) {
        float t = clamp((x - a) / (b - a), 0.0, 1.0);
        return t * t * (3.0 - 2.0 * t);
    }
    [Differentiable]
    static float2 smoothstepD(float2 a, float2 b, float2 x) {
        float2 t = clamp((x - a) / (b - a), 0.0, 1.0);
        return t * t * (3.0 - 2.0 * t);
    }
    [Differentiable]
    static float3 smoothstepD(float3 a, float3 b, float3 x) {
        float3 t = clamp((x - a) / (b - a), 0.0, 1.0);
        return t * t * (3.0 - 2.0 * t);
    }

    // The box of a part in the box overlap of two.
    static Aabb overlap(Aabb a, Aabb b) { return Aabb(max(a.lo, b.lo), min(a.hi, b.hi)); }
}
