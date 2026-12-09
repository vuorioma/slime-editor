// Generated from content/_objects/axe/shapes/axe.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "edge" 3 "steel" (0 unused).
import sdf;

public struct SlimeAxe : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.012, 0.016), 0.0));
        Aabb b1 = b0.grown(float3(0.003));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.35), float3(b1.hi.xy, 0.35));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b4 = b3.moved(float3(0.0, 0.018, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.125, 0.03, 0.0175));
        Aabb b6 = b5.moved(float3(0.335, 0.018, -0.18));
        Aabb b7 = Aabb(min(min(min(min(min(min(min(min(float3(float2(-0.035, -0.035), 0.0), float3(float2(0.035, -0.035), 0.0)), float3(float2(0.04, 0.04), 0.0)), float3(float2(0.1, 0.15), 0.0)), float3(float2(0.085, 0.178), 0.0)), float3(float2(0.0, 0.185), 0.0)), float3(float2(-0.085, 0.172), 0.0)), float3(float2(-0.095, 0.145), 0.0)), float3(float2(-0.035, 0.04), 0.0)), max(max(max(max(max(max(max(max(float3(float2(-0.035, -0.035), 0.0), float3(float2(0.035, -0.035), 0.0)), float3(float2(0.04, 0.04), 0.0)), float3(float2(0.1, 0.15), 0.0)), float3(float2(0.085, 0.178), 0.0)), float3(float2(0.0, 0.185), 0.0)), float3(float2(-0.085, 0.172), 0.0)), float3(float2(-0.095, 0.145), 0.0)), float3(float2(-0.035, 0.04), 0.0)));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.015), float3(b7.hi.xy, 0.015));
        Aabb b9 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b8, b9);
        Aabb b12 = overlap(b11, b10);
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b14 = b13.moved(float3(0.335, 0.018, 0.0));
        Aabb b15 = b6.join(b14);
        Aabb b16 = b4.join(b15);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.018, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.35);
        R v3 = sdfEllipse<R>(e2.p, float2(0.012, 0.016), 1u);
        R v4 = rounded(v3, 0.003);
        R v5 = e2.apply(v4);
        R v6 = f1.apply(v5);
        float3 p7 = p - float3(0.335, 0.018, -0.18);
        R v8 = sdfBox<R>(p7, float3(0.125, 0.03, 0.0175), 0.0, 2u);
        float3 p9 = p - float3(0.335, 0.018, 0.0);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e11 = extruded(f10.p, 0.015);
        float2 corners12[9] = { float2(-0.035, -0.035), float2(0.035, -0.035), float2(0.04, 0.04), float2(0.1, 0.15), float2(0.085, 0.178), float2(0.0, 0.185), float2(-0.085, 0.172), float2(-0.095, 0.145), float2(-0.035, 0.04) };
        R v13 = sdfPolygon<R, 9>(e11.p, corners12, 3u);
        R v14 = e11.apply(v13);
        R v15 = sdfPlane<R>(f10.p, float3(0.0, 0.08959802, 0.995978), 0.01843, 3u);
        R v16 = sdfPlane<R>(f10.p, float3(0.0, 0.08959802, -0.995978), 0.01843, 3u);
        R v17 = R.opIntersect(v14, v15);
        R v18 = R.opIntersect(v17, v16);
        R v19 = f10.apply(v18);
        R v20 = R.opUnion(v8, v19);
        R v21 = R.opUnion(v6, v20);
        return v21;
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
