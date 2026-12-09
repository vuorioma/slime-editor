// Generated from content/_objects/baseball_bat/shapes/baseball_bat.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "tape" 3 "ball" 4 "stitch" (0 unused).
import sdf;

public struct SlimeBaseballBat : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(min(min(float3(float2(0.0, -0.42), 0.0), float3(float2(0.022, -0.42), 0.0)), float3(float2(0.024, -0.41), 0.0)), float3(float2(0.013, -0.4), 0.0)), float3(float2(0.012, -0.2), 0.0)), float3(float2(0.02, -0.05), 0.0)), float3(float2(0.033, 0.15), 0.0)), float3(float2(0.033, 0.4), 0.0)), float3(float2(0.025, 0.42), 0.0)), float3(float2(0.0, 0.422), 0.0)), max(max(max(max(max(max(max(max(max(float3(float2(0.0, -0.42), 0.0), float3(float2(0.022, -0.42), 0.0)), float3(float2(0.024, -0.41), 0.0)), float3(float2(0.013, -0.4), 0.0)), float3(float2(0.012, -0.2), 0.0)), float3(float2(0.02, -0.05), 0.0)), float3(float2(0.033, 0.15), 0.0)), float3(float2(0.033, 0.4), 0.0)), float3(float2(0.025, 0.42), 0.0)), float3(float2(0.0, 0.422), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b4 = b3.moved(float3(0.0, 0.033, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.0135, 0.075, 0.0135));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b7 = b6.moved(float3(-0.32, 0.033, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.037));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.0365 + 0.00075, 0.00075, 0.0365 + 0.00075));
        Aabb b10 = b9.turned(rotationAbout(float3(1.0, 0.0, 0.0), 30.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.0365 + 0.00075, 0.00075, 0.0365 + 0.00075));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), 60.0));
        Aabb b13 = b10.join(b12);
        Aabb b14 = b8.join(b13);
        Aabb b15 = b14.moved(float3(0.2, 0.037, 0.12));
        Aabb b16 = b4.join(b7);
        Aabb b17 = b16.join(b15);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.033, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        Frame f2 = revolved(f1.p, 0.0);
        float2 corners3[10] = { float2(0.0, -0.42), float2(0.022, -0.42), float2(0.024, -0.41), float2(0.013, -0.4), float2(0.012, -0.2), float2(0.02, -0.05), float2(0.033, 0.15), float2(0.033, 0.4), float2(0.025, 0.42), float2(0.0, 0.422) };
        R v4 = sdfPolygon<R, 10>(f2.p, corners3, 1u);
        R v5 = f2.apply(v4);
        R v6 = f1.apply(v5);
        float3 p7 = p - float3(-0.32, 0.033, 0.0);
        Frame f8 = rotated(p7, float3(0.0, 0.0, 1.0), 90.0);
        R v9 = sdfCylinder<R>(f8.p, 0.0135, 0.075, 0.0, 2u);
        R v10 = f8.apply(v9);
        float3 p11 = p - float3(0.2, 0.037, 0.12);
        R v12 = sdfSphere<R>(p11, 0.037, 3u);
        Frame f13 = rotated(p11, float3(1.0, 0.0, 0.0), 30.0);
        R v14 = sdfTorus<R>(f13.p, 0.0365, 0.00075, 4u);
        R v15 = f13.apply(v14);
        Frame f16 = rotated(p11, float3(0.0, 0.0, 1.0), 60.0);
        R v17 = sdfTorus<R>(f16.p, 0.0365, 0.00075, 4u);
        R v18 = f16.apply(v17);
        R v19 = R.opUnion(v15, v18);
        R v20 = R.opUnion(v12, v19);
        R v21 = R.opUnion(v6, v10);
        R v22 = R.opUnion(v21, v20);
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
