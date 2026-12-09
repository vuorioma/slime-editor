// Generated from content/_objects/bed/shapes/bed.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "sheet" 3 "blanket" (0 unused).
import sdf;

public struct SlimeBed : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.5, 0.08, 1.0));
        Aabb b1 = b0.moved(float3(0.0, 0.22, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.035, 0.07, 0.035));
        Aabb b3 = b2.moved(float3(0.45, 0.07, 0.95));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.53, 0.45, 0.03));
        Aabb b7 = b6.moved(float3(0.0, 0.55, -1.0));
        Aabb b8 = b1.join(b5);
        Aabb b9 = b8.join(b7);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.48, 0.1, 0.97));
        Aabb b11 = b10.moved(float3(0.0, 0.4, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.31, 0.06, 0.16));
        Aabb b13 = b12.moved(float3(0.0, 0.55, -0.78));
        Aabb b14 = b11.join(b13);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.5, 0.11, 0.67));
        Aabb b16 = b15.moved(float3(0.0, 0.42, 0.34));
        Aabb b17 = b9.join(b14);
        Aabb b18 = b17.join(b16);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.22, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.5, 0.08, 1.0), 0.01, 1u);
        Frame f2 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f3 = mirrorAcross(f2.p, float3(0.0, 0.0, 1.0));
        float3 p4 = f3.p - float3(0.45, 0.07, 0.95);
        R v5 = sdfBox<R>(p4, float3(0.035, 0.07, 0.035), 0.006, 1u);
        R v6 = f3.apply(v5);
        R v7 = f2.apply(v6);
        float3 p8 = p - float3(0.0, 0.55, -1.0);
        R v9 = sdfBox<R>(p8, float3(0.53, 0.45, 0.03), 0.015, 1u);
        R v10 = R.opUnion(v1, v7);
        R v11 = R.opUnion(v10, v9);
        float3 p12 = p - float3(0.0, 0.4, 0.0);
        R v13 = sdfBox<R>(p12, float3(0.48, 0.1, 0.97), 0.05, 2u);
        float3 p14 = p - float3(0.0, 0.55, -0.78);
        R v15 = sdfBox<R>(p14, float3(0.31, 0.06, 0.16), 0.055, 2u);
        R v16 = R.opUnion(v13, v15);
        float3 p17 = p - float3(0.0, 0.42, 0.34);
        R v18 = sdfBox<R>(p17, float3(0.5, 0.11, 0.67), 0.04, 3u);
        R v19 = R.opUnion(v11, v16);
        R v20 = R.opUnion(v19, v18);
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
