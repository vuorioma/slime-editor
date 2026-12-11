// Generated from fluted_column.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "concrete" (0 unused).
import sdf;

public struct SlimeFlutedColumn : IShape {
    public struct Params {
        public float radius;
        public float height;
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(prm.radius, ((prm.height - 0.24)) * 0.5, prm.radius));
        Aabb b1 = b0.moved(float3(0, (0.12 + (0.5 * (prm.height - 0.24))), 0));
        Aabb b2 = Aabb.centered(float3(0.0), (float3((2.6 * prm.radius), 0.12, (2.6 * prm.radius))) * 0.5);
        Aabb b3 = b2.moved(float3(0, ((0.5 * prm.height) - 0.06), 0));
        Aabb b4 = Aabb.centered(float3(0.0), float3((1.02 * prm.radius) + 0.035, 0.035, (1.02 * prm.radius) + 0.035));
        Aabb b5 = b4.moved(float3(0, ((0.5 * prm.height) - 0.12 - 0.03), 0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = b6.mirrored(false, true, false);
        Aabb b8 = b7.moved(float3(0, (0.5 * prm.height), 0));
        Aabb b9 = b1.join(b8);
        return b9;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - no_diff(float3(0, (0.12 + (0.5 * (prm.height - 0.24))), 0));
        R v1 = sdfCylinder<R>(p0, prm.radius, ((prm.height - 0.24)) * 0.5, 0.0, 1u);
        Frame f2 = repeatedPolar(p0, 16);
        float3 p3 = f2.p - no_diff(float3((1.22 * prm.radius), 0, 0));
        R v4 = sdfCylinder<R>(p3, (0.12 * prm.radius), (((prm.height - 0.24) - 0.1)) * 0.5, 0.0, 1u);
        R v5 = f2.apply(v4);
        R v6 = R.opSmoothSubtract(v1, v5, 0.01);
        float3 p7 = p - no_diff(float3(0, (0.5 * prm.height), 0));
        Frame f8 = mirrorAcross(p7, float3(0.0, 1.0, 0.0));
        float3 p9 = f8.p - no_diff(float3(0, ((0.5 * prm.height) - 0.06), 0));
        R v10 = sdfBox<R>(p9, (no_diff(float3((2.6 * prm.radius), 0.12, (2.6 * prm.radius)))) * 0.5, 0.015, 1u);
        float3 p11 = f8.p - no_diff(float3(0, ((0.5 * prm.height) - 0.12 - 0.03), 0));
        R v12 = sdfTorus<R>(p11, (1.02 * prm.radius), 0.035, 1u);
        R v13 = R.opUnion(v10, v12);
        R v14 = f8.apply(v13);
        R v15 = R.opUnion(v6, v14);
        return v15;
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
