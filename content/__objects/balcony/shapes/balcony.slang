// Generated from content/_objects/balcony/shapes/balcony.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wall" 2 "stone" (0 unused).
import sdf;

public struct SlimeBalcony : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.2, 1.8, 0.15));
        Aabb b1 = b0.moved(float3(0.0, 1.8, -0.15));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1.0, 0.06, 0.4));
        Aabb b3 = b2.moved(float3(0.0, 2.45, 0.4));
        Aabb b4 = Aabb.centered(float3(0.0), float3(float2(0.15, 0.15), 0.0));
        Aabb b5 = Aabb(float3(b4.lo.xy, -0.07), float3(b4.hi.xy, 0.07));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        Aabb b7 = b6.moved(float3(0.0, 2.25, 0.15));
        Aabb b8 = b7.grown(float3(0.8, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = Aabb.centered(float3(0.0), float3(1.0, 0.04, 0.05));
        Aabb b10 = b9.moved(float3(0.0, 3.48, 0.76));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.05, 0.04, 0.4));
        Aabb b12 = b11.moved(float3(0.96, 3.48, 0.38));
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = Aabb(min(min(min(min(min(min(float3(float2(0.0, -0.47), 0.0), float3(float2(0.05, -0.47), 0.0)), float3(float2(0.03, -0.35), 0.0)), float3(float2(0.05, -0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.04, 0.45), 0.0)), float3(float2(0.0, 0.45), 0.0)), max(max(max(max(max(max(float3(float2(0.0, -0.47), 0.0), float3(float2(0.05, -0.47), 0.0)), float3(float2(0.03, -0.35), 0.0)), float3(float2(0.05, -0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.04, 0.45), 0.0)), float3(float2(0.0, 0.45), 0.0)));
        float r15 = max(abs(b14.lo.x + 0.0), abs(b14.hi.x + 0.0));
        Aabb b16 = Aabb(float3(-r15, b14.lo.y, -r15), float3(r15, b14.hi.y, r15));
        Aabb b17 = b16.grown(float3(0.16, 0.0, 0.0) * (float3(12.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b18 = b17.moved(float3(0.0, 2.98, 0.76));
        Aabb b19 = Aabb(min(min(min(min(min(min(float3(float2(0.0, -0.47), 0.0), float3(float2(0.05, -0.47), 0.0)), float3(float2(0.03, -0.35), 0.0)), float3(float2(0.05, -0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.04, 0.45), 0.0)), float3(float2(0.0, 0.45), 0.0)), max(max(max(max(max(max(float3(float2(0.0, -0.47), 0.0), float3(float2(0.05, -0.47), 0.0)), float3(float2(0.03, -0.35), 0.0)), float3(float2(0.05, -0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.04, 0.45), 0.0)), float3(float2(0.0, 0.45), 0.0)));
        float r20 = max(abs(b19.lo.x + 0.0), abs(b19.hi.x + 0.0));
        Aabb b21 = Aabb(float3(-r20, b19.lo.y, -r20), float3(r20, b19.hi.y, r20));
        Aabb b22 = b21.grown(float3(0.0, 0.0, 0.16) * (float3(1.0, 1.0, 5.0) - 1.0) * 0.5);
        Aabb b23 = b22.moved(float3(0.96, 2.98, 0.38));
        Aabb b24 = b23.mirrored(true, false, false);
        Aabb b25 = b3.join(b8);
        Aabb b26 = b25.join(b10);
        Aabb b27 = b26.join(b13);
        Aabb b28 = b27.join(b18);
        Aabb b29 = b28.join(b24);
        Aabb b30 = b1.join(b29);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.8, -0.15);
        R v1 = sdfBox<R>(p0, float3(1.2, 1.8, 0.15), 0.0, 1u);
        float3 p2 = p - float3(0.0, 2.45, 0.4);
        R v3 = sdfBox<R>(p2, float3(1.0, 0.06, 0.4), 0.02, 2u);
        float3 p4 = repeatCentered(p, float3(0.8, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        float3 p5 = p4 - float3(0.0, 2.25, 0.15);
        Frame f6 = rotated(p5, float3(0.0, 1.0, 0.0), -90.0);
        Extrusion e7 = extruded(f6.p, 0.07);
        R v8 = sdfRectangle<R>(e7.p, float2(0.15, 0.15), 0.0, 2u);
        float3 p9 = e7.p - float3(float2(0.15, -0.15), 0.0);
        R v10 = sdfCircle<R>(p9, 0.26, 2u);
        R v11 = R.opSubtract(v8, v10);
        R v12 = e7.apply(v11);
        R v13 = f6.apply(v12);
        float3 p14 = p - float3(0.0, 3.48, 0.76);
        R v15 = sdfBox<R>(p14, float3(1.0, 0.04, 0.05), 0.02, 2u);
        Frame f16 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p17 = f16.p - float3(0.96, 3.48, 0.38);
        R v18 = sdfBox<R>(p17, float3(0.05, 0.04, 0.4), 0.02, 2u);
        R v19 = f16.apply(v18);
        float3 p20 = p - float3(0.0, 2.98, 0.76);
        float3 p21 = repeatCentered(p20, float3(0.16, 0.0, 0.0), float3(12.0, 1.0, 1.0));
        Frame f22 = revolved(p21, 0.0);
        float2 corners23[7] = { float2(0.0, -0.47), float2(0.05, -0.47), float2(0.03, -0.35), float2(0.05, -0.1), float2(0.02, 0.2), float2(0.04, 0.45), float2(0.0, 0.45) };
        R v24 = sdfPolygon<R, 7>(f22.p, corners23, 2u);
        R v25 = f22.apply(v24);
        Frame f26 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p27 = f26.p - float3(0.96, 2.98, 0.38);
        float3 p28 = repeatCentered(p27, float3(0.0, 0.0, 0.16), float3(1.0, 1.0, 5.0));
        Frame f29 = revolved(p28, 0.0);
        float2 corners30[7] = { float2(0.0, -0.47), float2(0.05, -0.47), float2(0.03, -0.35), float2(0.05, -0.1), float2(0.02, 0.2), float2(0.04, 0.45), float2(0.0, 0.45) };
        R v31 = sdfPolygon<R, 7>(f29.p, corners30, 2u);
        R v32 = f29.apply(v31);
        R v33 = f26.apply(v32);
        R v34 = R.opUnion(v3, v13);
        R v35 = R.opUnion(v34, v15);
        R v36 = R.opUnion(v35, v19);
        R v37 = R.opUnion(v36, v25);
        R v38 = R.opUnion(v37, v33);
        R v39 = R.opUnion(v1, v38);
        return v39;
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
