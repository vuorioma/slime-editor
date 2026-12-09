// Generated from content/_objects/apple_crate/shapes/apple_crate.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "apple" (0 unused).
import sdf;

public struct SlimeAppleCrate : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.24, 0.01, 0.165));
        Aabb b1 = b0.moved(float3(0.0, 0.01, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.015, 0.15, 0.015));
        Aabb b3 = b2.moved(float3(0.235, 0.15, 0.16));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.25, 0.035, 0.006));
        Aabb b7 = b6.grown(float3(0.0, 0.1, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b8 = b7.moved(float3(0.0, 0.07, 0.165));
        Aabb b9 = b8.mirrored(false, false, true);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.006, 0.035, 0.175));
        Aabb b11 = b10.grown(float3(0.0, 0.1, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.moved(float3(0.245, 0.07, 0.0));
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = b1.join(b5);
        Aabb b15 = b14.join(b9);
        Aabb b16 = b15.join(b13);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b18 = b17.aroundY().grown(float3(0.004, 0.01, 0.004) + float3(0.09, 0.0, 0.09) * (float3(5.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b19 = b18.moved(float3(0.0, 0.21, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b21 = b20.aroundY().grown(float3(0.004, 0.012, 0.004) + float3(0.09, 0.0, 0.09) * (float3(4.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b22 = b21.moved(float3(0.0, 0.27, 0.0));
        Aabb b23 = b19.join(b22);
        Aabb b24 = b16.join(b23);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.01, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.24, 0.01, 0.165), 0.0, 1u);
        Frame f2 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f3 = mirrorAcross(f2.p, float3(0.0, 0.0, 1.0));
        float3 p4 = f3.p - float3(0.235, 0.15, 0.16);
        R v5 = sdfBox<R>(p4, float3(0.015, 0.15, 0.015), 0.004, 1u);
        R v6 = f3.apply(v5);
        R v7 = f2.apply(v6);
        Frame f8 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p9 = f8.p - float3(0.0, 0.07, 0.165);
        float3 p10 = repeatCentered(p9, float3(0.0, 0.1, 0.0), float3(1.0, 3.0, 1.0));
        R v11 = sdfBox<R>(p10, float3(0.25, 0.035, 0.006), 0.003, 1u);
        R v12 = f8.apply(v11);
        Frame f13 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p14 = f13.p - float3(0.245, 0.07, 0.0);
        float3 p15 = repeatCentered(p14, float3(0.0, 0.1, 0.0), float3(1.0, 3.0, 1.0));
        R v16 = sdfBox<R>(p15, float3(0.006, 0.035, 0.175), 0.003, 1u);
        R v17 = f13.apply(v16);
        R v18 = R.opUnion(v1, v7);
        R v19 = R.opUnion(v18, v12);
        R v20 = R.opUnion(v19, v17);
        float3 p21 = p - float3(0.0, 0.21, 0.0);
        Frame f22 = scattered(p21, float3(0.09, 0.0, 0.09), float3(5.0, 1.0, 3.0), float3(0.004, 0.01, 0.004), 180.0, float(0));
        R v23 = sdfSphere<R>(f22.p, 0.04, 2u);
        float3 p24 = f22.p - float3(0.0, 0.043, 0.0);
        R v25 = sdfSphere<R>(p24, 0.012, 2u);
        R v26 = R.opSmoothSubtract(v23, v25, 0.012);
        R v27 = f22.apply(v26);
        float3 p28 = p - float3(0.0, 0.27, 0.0);
        Frame f29 = scattered(p28, float3(0.09, 0.0, 0.09), float3(4.0, 1.0, 2.0), float3(0.004, 0.012, 0.004), 180.0, float(0));
        R v30 = sdfSphere<R>(f29.p, 0.04, 2u);
        float3 p31 = f29.p - float3(0.0, 0.043, 0.0);
        R v32 = sdfSphere<R>(p31, 0.012, 2u);
        R v33 = R.opSmoothSubtract(v30, v32, 0.012);
        R v34 = f29.apply(v33);
        R v35 = R.opUnion(v27, v34);
        R v36 = R.opUnion(v20, v35);
        return v36;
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
