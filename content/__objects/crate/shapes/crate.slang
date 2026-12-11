// Generated from crate.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" (0 unused).
import sdf;

public struct SlimeCrate : IShape {
    public struct Params {
        public float size;
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), (float3(prm.size)) * 0.5);
        return b0;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfBox<R>(p, (no_diff(float3(prm.size))) * 0.5, 0.02, 1u);
        float3 p1 = repeatCentered(p, no_diff(float3(0, (0.25 * prm.size), 0)), float3(1.0, 3.0, 1.0));
        R v2 = sdfBox<R>(p1, (no_diff(float3((prm.size + 0.02), 0.012, (prm.size + 0.02)))) * 0.5, 0.0, 1u);
        R v3 = sdfBox<R>(p, (no_diff(float3((prm.size - 0.016)))) * 0.5, 0.0, 1u);
        R v4 = R.opSubtract(v2, v3);
        float3 p5 = repeatCentered(p, no_diff(float3((20.25 * prm.size), 0, 0)), float3(3.0, 1.0, 1.0));
        R v6 = sdfBox<R>(p5, (no_diff(float3(0.012, (prm.size + 0.02), (prm.size + 0.02)))) * 0.5, 0.0, 1u);
        float3 p7 = p - no_diff(float3(0, (0.5 * prm.size), 0));
        R v8 = sdfBox<R>(p7, (no_diff(float3((prm.size + 0.02), 0.02, (prm.size + 0.02)))) * 0.5, 0.0, 1u);
        R v9 = R.opIntersect(v6, v8);
        R v10 = sdfBox<R>(p, (no_diff(float3((prm.size - 0.016)))) * 0.5, 0.0, 1u);
        R v11 = R.opSubtract(v9, v10);
        R v12 = R.opSubtract(v0, v4);
        R v13 = R.opSubtract(v12, v11);
        return v13;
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
