// Generated from content/_objects/beehive/shapes/beehive.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "painted" 3 "dark" 4 "roof" (0 unused).
import sdf;

public struct SlimeBeehive : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.025, 0.15, 0.025));
        Aabb b1 = b0.moved(float3(0.2, 0.15, 0.2));
        Aabb b2 = b1.mirrored(true, false, false);
        Aabb b3 = b2.mirrored(false, false, true);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.25, 0.0125, 0.28));
        Aabb b5 = b4.moved(float3(0.0, 0.31, 0.03));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.24, 0.115, 0.24));
        Aabb b8 = b7.grown(float3(0.0, 0.24, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 0.68, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.15, 0.009, 0.01));
        Aabb b11 = b10.moved(float3(0.0, 0.338, 0.24));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.27, 0.015, 0.28));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 4.0));
        Aabb b14 = b13.moved(float3(0.0, 1.07, 0.0));
        Aabb b15 = b6.join(b9);
        Aabb b16 = b15.join(b11);
        Aabb b17 = b16.join(b14);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f1 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p2 = f1.p - float3(0.2, 0.15, 0.2);
        R v3 = sdfBox<R>(p2, float3(0.025, 0.15, 0.025), 0.004, 1u);
        R v4 = f1.apply(v3);
        R v5 = f0.apply(v4);
        float3 p6 = p - float3(0.0, 0.31, 0.03);
        R v7 = sdfBox<R>(p6, float3(0.25, 0.0125, 0.28), 0.004, 1u);
        R v8 = R.opUnion(v5, v7);
        float3 p9 = p - float3(0.0, 0.68, 0.0);
        float3 p10 = repeatCentered(p9, float3(0.0, 0.24, 0.0), float3(1.0, 3.0, 1.0));
        R v11 = sdfBox<R>(p10, float3(0.24, 0.115, 0.24), 0.004, 2u);
        Frame f12 = mirrorAcross(p10, float3(1.0, 0.0, 0.0));
        float3 p13 = f12.p - float3(0.24, 0.04, 0.0);
        R v14 = sdfBox<R>(p13, float3(0.01, 0.0125, 0.06), 0.006, 2u);
        R v15 = f12.apply(v14);
        R v16 = R.opSubtract(v11, v15);
        float3 p17 = p - float3(0.0, 0.338, 0.24);
        R v18 = sdfBox<R>(p17, float3(0.15, 0.009, 0.01), 0.0, 3u);
        float3 p19 = p - float3(0.0, 1.07, 0.0);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 4.0);
        R v21 = sdfBox<R>(f20.p, float3(0.27, 0.015, 0.28), 0.006, 4u);
        R v22 = f20.apply(v21);
        R v23 = R.opUnion(v8, v16);
        R v24 = R.opUnion(v23, v18);
        R v25 = R.opUnion(v24, v22);
        return v25;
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
