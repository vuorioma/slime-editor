// Generated from content/_objects/beach_umbrella/shapes/beach_umbrella.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "sand" 2 "pole" 3 "white" 4 "red" (0 unused).
import sdf;

public struct SlimeBeachUmbrella : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.25, 1.0), b0.hi * float3(1.0, 0.25, 1.0)), max(b0.lo * float3(1.0, 0.25, 1.0), b0.hi * float3(1.0, 0.25, 1.0)));
        Aabb b2 = Aabb.around(float3(0.0, -0.1, 0.0), float3(0.0, 2.15, 0.0), 0.02);
        Aabb b3 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b4 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 1.0, 0.0), 45.0));
        Aabb b6 = overlap(b3, b5);
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 1.0, 0.0), 22.5));
        Aabb b8 = b7.aroundY();
        Aabb b9 = Aabb.centered(float3(0.0), float3(max(0.9, 0.02), 0.175, max(0.9, 0.02)));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b9, b10);
        Aabb b12 = b11.grown(float3(0.003 * 1.0));
        Aabb b13 = b8.join(b12);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b15 = Aabb(min(b14.lo * float3(0.3, 1.0, 1.0), b14.hi * float3(0.3, 1.0, 1.0)), max(b14.lo * float3(0.3, 1.0, 1.0), b14.hi * float3(0.3, 1.0, 1.0)));
        Aabb b16 = b15.moved(float3(0.85, -0.17, 0.0));
        Aabb b17 = b16.aroundY();
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b19 = b18.moved(float3(0.0, 0.18, 0.0));
        Aabb b20 = b13.join(b17);
        Aabb b21 = b20.join(b19);
        Aabb b22 = b21.moved(float3(0.0, 1.9, 0.0));
        Aabb b23 = b2.join(b22);
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 0.0, 1.0), -8.0));
        Aabb b25 = b1.join(b24);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = scaledUneven(p, float3(1.0, 0.25, 1.0));
        R v1 = sdfSphere<R>(f0.p, 0.25, 1u);
        R v2 = f0.apply(v1);
        Frame f3 = rotated(p, float3(0.0, 0.0, 1.0), -8.0);
        R v4 = sdfCylinder<R>(f3.p, float3(0.0, -0.1, 0.0), float3(0.0, 2.15, 0.0), 0.02, 0.0, 2u);
        float3 p5 = f3.p - float3(0.0, 1.9, 0.0);
        Frame f6 = repeatedPolar(p5, 4);
        Frame f7 = rotated(f6.p, float3(0.0, 1.0, 0.0), 22.5);
        R v8 = sdfPlane<R>(f7.p, float3(0.0, 0.0, 1.0), 0.0, 3u);
        Frame f9 = rotated(f7.p, float3(0.0, 1.0, 0.0), 45.0);
        R v10 = sdfPlane<R>(f9.p, float3(0.0, 0.0, -1.0), 0.0, 3u);
        R v11 = f9.apply(v10);
        R v12 = R.opIntersect(v8, v11);
        R v13 = f7.apply(v12);
        R v14 = f6.apply(v13);
        R v15 = sdfCone<R>(p5, 0.175, 0.9, 0.02, 4u);
        R v16 = sdfPlane<R>(p5, float3(0.0, 1.0, 0.0), 0.15, 4u);
        R v17 = R.opIntersect(v15, v16);
        R v18 = skinned(v17, 0.003, 0.0);
        R v19 = R.opUnion(v14, v18);
        Frame f20 = repeatedPolar(p5, 16);
        float3 p21 = f20.p - float3(0.85, -0.17, 0.0);
        Frame f22 = scaledUneven(p21, float3(0.3, 1.0, 1.0));
        R v23 = sdfSphere<R>(f22.p, 0.06, 4u);
        R v24 = f22.apply(v23);
        R v25 = f20.apply(v24);
        float3 p26 = p5 - float3(0.0, 0.18, 0.0);
        R v27 = sdfSphere<R>(p26, 0.035, 2u);
        R v28 = R.opUnion(v19, v25);
        R v29 = R.opUnion(v28, v27);
        R v30 = R.opUnion(v4, v29);
        R v31 = f3.apply(v30);
        R v32 = R.opUnion(v2, v31);
        return v32;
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
