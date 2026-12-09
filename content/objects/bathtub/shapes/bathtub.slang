// Generated from content/_objects/bathtub/shapes/bathtub.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "enamel" 2 "brass" (0 unused).
import sdf;

public struct SlimeBathtub : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.33 + 0.015)), float3((0.33 + 0.015), min(0.12 + 0.015, (0.33 + 0.015)), (0.33 + 0.015)));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.2, 1.0), b0.hi * float3(1.0, 1.2, 1.0)), max(b0.lo * float3(1.0, 1.2, 1.0), b0.hi * float3(1.0, 1.2, 1.0)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.33 + 0.02, 0.02, 0.33 + 0.02));
        Aabb b3 = b2.moved(float3(0.0, 0.12, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.grown(float3(0.21, 0.0, 0.0));
        Aabb b6 = b5.moved(float3(0.0, 0.6, 0.0));
        float3 c7 = float3(0.0, 0.22, 0.0);
        float3 c8 = float3(0.04, 0.1, 0.03);
        float3 c9 = float3(0.06, 0.0, 0.05);
        Aabb b10 = Aabb.around(c7, c9, 0.0).join(Aabb.around(c8, c8, 0.0));
        Aabb b11 = b10.grown(float3((0.035 * max(1.0, 0.5143))));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b13 = b12.moved(float3(0.06, 0.012, 0.05));
        Aabb b14 = b11.join(b13);
        Aabb b15 = b14.moved(float3(0.55, 0.0, 0.2));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = Aabb.around(float3(-0.7, 0.72, 0.0), float3(-0.7, 0.86, 0.0), 0.018);
        float3 c19 = float3(-0.7, 0.86, 0.0);
        float3 c20 = float3(-0.7, 0.92, 0.0);
        float3 c21 = float3(-0.6, 0.88, 0.0);
        Aabb b22 = Aabb.around(c19, c21, 0.0).join(Aabb.around(c20, c20, 0.0));
        Aabb b23 = b22.grown(float3((0.016 * max(1.0, 0.875))));
        Aabb b24 = b17.join(b18);
        Aabb b25 = b24.join(b23);
        Aabb b26 = b6.join(b25);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.6, 0.0);
        float3 p1 = elongated(p0, float3(0.21, 0.0, 0.0));
        Frame f2 = scaledUneven(p1, float3(1.0, 1.2, 1.0));
        R v3 = sdfBowl<R>(f2.p, 0.33, 0.12, 0.015, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p1 - float3(0.0, 0.12, 0.0);
        R v6 = sdfTorus<R>(p5, 0.33, 0.02, 1u);
        R v7 = R.opUnion(v4, v6);
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f9 = mirrorAcross(f8.p, float3(0.0, 0.0, 1.0));
        float3 p10 = f9.p - float3(0.55, 0.0, 0.2);
        float3 q11 = p10;
        float3 c12 = float3(0.0, 0.22, 0.0);
        float3 c13 = float3(0.04, 0.1, 0.03);
        float3 c14 = float3(0.06, 0.0, 0.05);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveQuadratic(h15, q11, c12, c13, c14));
        R v16 = sdfWire<R>(q11, h15, 0.035, 0.035 * 0.5143, 2u);
        float3 p17 = p10 - float3(0.06, 0.012, 0.05);
        R v18 = sdfSphere<R>(p17, 0.022, 2u);
        R v19 = R.opUnion(v16, v18);
        R v20 = f9.apply(v19);
        R v21 = f8.apply(v20);
        R v22 = sdfCylinder<R>(p, float3(-0.7, 0.72, 0.0), float3(-0.7, 0.86, 0.0), 0.018, 0.006, 2u);
        float3 q23 = p;
        float3 c24 = float3(-0.7, 0.86, 0.0);
        float3 c25 = float3(-0.7, 0.92, 0.0);
        float3 c26 = float3(-0.6, 0.88, 0.0);
        CurveHit h27 = CurveHit.start();
        h27 = no_diff(curveQuadratic(h27, q23, c24, c25, c26));
        R v28 = sdfWire<R>(q23, h27, 0.016, 0.016 * 0.875, 2u);
        R v29 = R.opUnion(v21, v22);
        R v30 = R.opUnion(v29, v28);
        R v31 = R.opUnion(v7, v30);
        return v31;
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
