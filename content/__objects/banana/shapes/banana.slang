// Generated from content/_objects/banana/shapes/banana.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "peel" 2 "stem" (0 unused).
import sdf;

public struct SlimeBanana : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.014), 0.0));
        Aabb b1 = b0.grown(float3(0.004));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.1), float3(b1.hi.xy, 0.1));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.1, 0.022, 0.022));
        Aabb b5 = overlap(b3, b4);
        Aabb b6 = Aabb.around(float3(0.09, 0.0, 0.0), float3(0.115, 0.0, 0.0), 0.004);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b8 = b7.moved(float3(-0.098, 0.0, 0.0));
        Aabb b9 = b6.join(b8);
        Aabb b10 = b5.join(b9);
        Aabb b11 = b10.anyRotation();
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b13 = b12.moved(float3(0.0, 0.02, 0.0));
        return b13;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.014), 0.0));
        Aabb b3 = b2.grown(float3(0.004));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.1), float3(b3.hi.xy, 0.1));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.1, 0.022, 0.022));
        Aabb b7 = overlap(b5, b6);
        Aabb b8 = Aabb.around(float3(0.09, 0.0, 0.0), float3(0.115, 0.0, 0.0), 0.004);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b10 = b9.moved(float3(-0.098, 0.0, 0.0));
        Aabb b11 = b8.join(b10);
        Aabb b12 = b7.join(b11);
        Frame f13 = bent(f1.p, 300.0, no_diff(bendFactor(300.0, length(max(abs(b12.lo), abs(b12.hi))))));
        Frame f14 = rotated(f13.p, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e15 = extruded(f14.p, 0.1);
        R v16 = sdfRegularPolygon<R>(e15.p, 0.014, uint(5), 1u);
        R v17 = rounded(v16, 0.004);
        R v18 = e15.apply(v17);
        R v19 = f14.apply(v18);
        R v20 = sdfEllipsoid<R>(f13.p, float3(0.1, 0.022, 0.022), 1u);
        R v21 = R.opIntersect(v19, v20);
        R v22 = sdfCylinder<R>(f13.p, float3(0.09, 0.0, 0.0), float3(0.115, 0.0, 0.0), 0.004, 0.001, 2u);
        float3 p23 = f13.p - float3(-0.098, 0.0, 0.0);
        R v24 = sdfSphere<R>(p23, 0.004, 2u);
        R v25 = R.opUnion(v22, v24);
        R v26 = R.opUnion(v21, v25);
        R v27 = f13.apply(v26);
        R v28 = f1.apply(v27);
        return v28;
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
