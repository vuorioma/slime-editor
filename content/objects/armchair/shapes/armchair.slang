// Generated from content/_objects/armchair/shapes/armchair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fabric" 2 "wood" (0 unused).
import sdf;

public struct SlimeArmchair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.325, 0.1, 0.35));
        Aabb b1 = b0.moved(float3(0.0, 0.27, 0.02));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.3, 0.06, 0.31));
        Aabb b3 = b2.moved(float3(0.0, 0.42, 0.05));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.07, 0.21, 0.36));
        Aabb b5 = b4.moved(float3(0.36, 0.38, 0.02));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.085, 0.36, 0.085));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.moved(float3(0.36, 0.6, 0.02));
        Aabb b9 = b5.join(b8);
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.38, 0.35, 0.09));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), -8.0));
        Aabb b13 = b12.moved(float3(0.0, 0.65, -0.3));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.07, 0.18, 0.1));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 1.0, 0.0), -20.0));
        Aabb b16 = b15.moved(float3(0.34, 0.78, -0.22));
        Aabb b17 = b16.mirrored(true, false, false);
        Aabb b18 = b1.join(b3);
        Aabb b19 = b18.join(b10);
        Aabb b20 = b19.join(b13);
        Aabb b21 = b20.join(b17);
        Aabb b22 = Aabb.centered(float3(0.0), float3(max(0.025, 0.018), 0.045, max(0.025, 0.018)));
        Aabb b23 = b22.moved(float3(0.33, 0.045, 0.3));
        Aabb b24 = b23.mirrored(true, false, false);
        Aabb b25 = b24.mirrored(false, false, true);
        Aabb b26 = b21.join(b25);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.27, 0.02);
        R v1 = sdfBox<R>(p0, float3(0.325, 0.1, 0.35), 0.05, 1u);
        float3 p2 = p - float3(0.0, 0.42, 0.05);
        R v3 = sdfBox<R>(p2, float3(0.3, 0.06, 0.31), 0.05, 1u);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.36, 0.38, 0.02);
        R v6 = sdfBox<R>(p5, float3(0.07, 0.21, 0.36), 0.06, 1u);
        float3 p7 = f4.p - float3(0.36, 0.6, 0.02);
        Frame f8 = rotated(p7, float3(1.0, 0.0, 0.0), 90.0);
        R v9 = sdfCylinder<R>(f8.p, 0.085, 0.36, 0.04, 1u);
        R v10 = f8.apply(v9);
        R v11 = R.opUnion(v6, v10);
        R v12 = f4.apply(v11);
        float3 p13 = p - float3(0.0, 0.65, -0.3);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), -8.0);
        R v15 = sdfBox<R>(f14.p, float3(0.38, 0.35, 0.09), 0.07, 1u);
        R v16 = f14.apply(v15);
        Frame f17 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p18 = f17.p - float3(0.34, 0.78, -0.22);
        Frame f19 = rotated(p18, float3(0.0, 1.0, 0.0), -20.0);
        R v20 = sdfBox<R>(f19.p, float3(0.07, 0.18, 0.1), 0.05, 1u);
        R v21 = f19.apply(v20);
        R v22 = f17.apply(v21);
        R v23 = R.opUnion(v1, v3);
        R v24 = R.opUnion(v23, v12);
        R v25 = R.opUnion(v24, v16);
        R v26 = R.opUnion(v25, v22);
        Frame f27 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f28 = mirrorAcross(f27.p, float3(0.0, 0.0, 1.0));
        float3 p29 = f28.p - float3(0.33, 0.045, 0.3);
        R v30 = sdfCone<R>(p29, 0.045, 0.025, 0.018, 2u);
        R v31 = f28.apply(v30);
        R v32 = f27.apply(v31);
        R v33 = R.opUnion(v26, v32);
        return v33;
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
