// Generated from content/_objects/bell_pepper/shapes/bell_pepper.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "peel" 2 "stem" (0 unused).
import sdf;

public struct SlimeBellPepper : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.4, 1.0), b0.hi * float3(1.0, 1.4, 1.0)), max(b0.lo * float3(1.0, 1.4, 1.0), b0.hi * float3(1.0, 1.4, 1.0)));
        Aabb b2 = b1.moved(float3(0.02, 0.0, 0.0));
        Aabb b3 = b2.aroundY();
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b5 = b4.moved(float3(0.0, 0.015, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = b6.grown(float3(0.02 * 0.25));
        Aabb b8 = b7.moved(float3(0.0, 0.045, 0.0));
        float3 c9 = float3(0.0, 0.09, 0.0);
        float3 c10 = float3(0.0, 0.11, 0.0);
        float3 c11 = float3(0.01, 0.115, 0.0);
        Aabb b12 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0));
        Aabb b13 = b12.grown(float3((0.006 * max(1.0, 0.8333))));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.012, 0.004, 0.012));
        Aabb b15 = b14.moved(float3(0.0, 0.09, 0.0));
        Aabb b16 = b13.join(b15);
        Aabb b17 = b8.join(b16);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.045, 0.0);
        Frame f1 = repeatedPolar(p0, 4);
        float3 p2 = f1.p - float3(0.02, 0.0, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.0, 1.4, 1.0));
        R v4 = sdfSphere<R>(f3.p, 0.03, 1u);
        R v5 = f3.apply(v4);
        R v6 = f1.apply(v5);
        float3 p7 = p0 - float3(0.0, 0.015, 0.0);
        R v8 = sdfSphere<R>(p7, 0.035, 1u);
        R v9 = R.opSmoothUnion(v6, v8, 0.02);
        float3 p10 = p0 - float3(0.0, 0.06, 0.0);
        R v11 = sdfSphere<R>(p10, 0.012, 1u);
        R v12 = R.opSmoothSubtract(v9, v11, 0.01);
        float3 q13 = p;
        float3 c14 = float3(0.0, 0.09, 0.0);
        float3 c15 = float3(0.0, 0.11, 0.0);
        float3 c16 = float3(0.01, 0.115, 0.0);
        CurveHit h17 = CurveHit.start();
        h17 = no_diff(curveQuadratic(h17, q13, c14, c15, c16));
        R v18 = sdfWire<R>(q13, h17, 0.006, 0.006 * 0.8333, 2u);
        float3 p19 = p - float3(0.0, 0.09, 0.0);
        R v20 = sdfCylinder<R>(p19, 0.012, 0.004, 0.003, 2u);
        R v21 = R.opUnion(v18, v20);
        R v22 = R.opUnion(v12, v21);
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
