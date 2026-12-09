// Generated from content/_objects/backpack/shapes/backpack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fabric" 2 "strap" 3 "mat" 4 "buckle" (0 unused).
import sdf;

public struct SlimeBackpack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.16, 0.2, 0.1));
        Aabb b1 = b0.moved(float3(0.0, 0.27, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.15, 0.035, 0.12));
        Aabb b3 = b2.turned(rotationAbout(float3(1.0, 0.0, 0.0), 12.0));
        Aabb b4 = b3.moved(float3(0.0, 0.46, 0.02));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.12, 0.1, 0.03));
        Aabb b6 = b5.moved(float3(0.0, 0.24, 0.11));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.025, 0.08, 0.07));
        Aabb b8 = b7.moved(float3(0.16, 0.18, 0.0));
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = b1.join(b4);
        Aabb b11 = b10.join(b6);
        Aabb b12 = b11.join(b9);
        float3 c13 = float3(0.08, 0.44, -0.1);
        float3 c14 = float3(0.11, 0.25, -0.17);
        float3 c15 = float3(0.12, 0.12, -0.1);
        Aabb b16 = Aabb.around(c13, c15, 0.0).join(Aabb.around(c14, c14, 0.0));
        Aabb b17 = b16.grown(float3((0.018 * max(1.0, 1.0))));
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.03 + 0.006, 0.006, 0.03 + 0.006));
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.5, -0.06));
        Aabb b22 = Aabb.around(float3(0.09, 0.24, 0.08), float3(0.09, 0.24, 0.145), length(float2(0.0125, 0.002)));
        Aabb b23 = b22.mirrored(true, false, false);
        Aabb b24 = b18.join(b21);
        Aabb b25 = b24.join(b23);
        Aabb b26 = Aabb.around(float3(-0.2, 0.07, 0.0), float3(0.2, 0.07, 0.0), 0.07);
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.02, 0.015, 0.004));
        Aabb b28 = b27.moved(float3(0.0, 0.38, 0.14));
        Aabb b29 = b12.join(b25);
        Aabb b30 = b29.join(b26);
        Aabb b31 = b30.join(b28);
        return b31;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.27, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.16, 0.2, 0.1), 0.06, 1u);
        float3 p2 = p - float3(0.0, 0.46, 0.02);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 12.0);
        R v4 = sdfBox<R>(f3.p, float3(0.15, 0.035, 0.12), 0.03, 1u);
        R v5 = f3.apply(v4);
        float3 p6 = p - float3(0.0, 0.24, 0.11);
        R v7 = sdfBox<R>(p6, float3(0.12, 0.1, 0.03), 0.025, 1u);
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p9 = f8.p - float3(0.16, 0.18, 0.0);
        R v10 = sdfBox<R>(p9, float3(0.025, 0.08, 0.07), 0.02, 1u);
        R v11 = f8.apply(v10);
        R v12 = R.opUnion(v1, v5);
        R v13 = R.opUnion(v12, v7);
        R v14 = R.opUnion(v13, v11);
        Frame f15 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 q16 = f15.p;
        float3 c17 = float3(0.08, 0.44, -0.1);
        float3 c18 = float3(0.11, 0.25, -0.17);
        float3 c19 = float3(0.12, 0.12, -0.1);
        CurveHit h20 = CurveHit.start();
        h20 = no_diff(curveQuadratic(h20, q16, c17, c18, c19));
        R v21 = sdfWire<R>(q16, h20, 0.018, 0.018 * 1.0, 2u);
        R v22 = f15.apply(v21);
        float3 p23 = p - float3(0.0, 0.5, -0.06);
        Frame f24 = rotated(p23, float3(1.0, 0.0, 0.0), 90.0);
        R v25 = sdfCappedTorus<R>(f24.p, 0.03, 0.006, 100.0, 2u);
        R v26 = f24.apply(v25);
        Frame f27 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v28 = sdfBeam<R>(f27.p, float3(0.09, 0.24, 0.08), float3(0.09, 0.24, 0.145), float2(0.0125, 0.002), 0.0, 2u);
        R v29 = f27.apply(v28);
        R v30 = R.opUnion(v22, v26);
        R v31 = R.opUnion(v30, v29);
        R v32 = sdfCylinder<R>(p, float3(-0.2, 0.07, 0.0), float3(0.2, 0.07, 0.0), 0.07, 0.02, 3u);
        float3 p33 = p - float3(0.0, 0.38, 0.14);
        R v34 = sdfBox<R>(p33, float3(0.02, 0.015, 0.004), 0.003, 4u);
        R v35 = R.opUnion(v14, v31);
        R v36 = R.opUnion(v35, v32);
        R v37 = R.opUnion(v36, v34);
        return v37;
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
