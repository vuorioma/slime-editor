// Generated from content/_objects/avocado/shapes/avocado.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "flesh" 2 "pale" 3 "peel" 4 "stone" (0 unused).
import sdf;

public struct SlimeAvocado : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.028));
        Aabb b2 = Aabb(min(b1.lo * float3(1.1, 1.0, 1.0), b1.hi * float3(1.1, 1.0, 1.0)), max(b1.lo * float3(1.1, 1.0, 1.0), b1.hi * float3(1.1, 1.0, 1.0)));
        Aabb b3 = b2.moved(float3(0.01, 0.0, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b5 = overlap(b3, b4);
        Aabb b6 = Aabb(float3(-0.035, -0.035, 0.0), float3(0.035, 1.7320508 * (0.035 - 0.02) + 0.02, 0.0));
        float r7 = max(abs(b6.lo.x + 0.0), abs(b6.hi.x + 0.0));
        Aabb b8 = Aabb(float3(-r7, b6.lo.y, -r7), float3(r7, b6.hi.y, r7));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b10 = b9.grown(float3(abs(7e-04)));
        Aabb b11 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b12 = overlap(b10, b11);
        Aabb b13 = b5.join(b12);
        Aabb b14 = b0.join(b13);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b16 = Aabb(min(b15.lo * float3(1.1, 1.0, 1.0), b15.hi * float3(1.1, 1.0, 1.0)), max(b15.lo * float3(1.1, 1.0, 1.0), b15.hi * float3(1.1, 1.0, 1.0)));
        Aabb b17 = b16.moved(float3(0.012, 0.0, 0.0));
        Aabb b18 = b14.join(b17);
        Aabb b19 = b18.moved(float3(0.0, 0.035, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.028));
        Aabb b22 = Aabb(min(b21.lo * float3(1.1, 1.0, 1.0), b21.hi * float3(1.1, 1.0, 1.0)), max(b21.lo * float3(1.1, 1.0, 1.0), b21.hi * float3(1.1, 1.0, 1.0)));
        Aabb b23 = b22.moved(float3(0.01, 0.0, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b25 = overlap(b23, b24);
        Aabb b26 = Aabb(float3(-0.035, -0.035, 0.0), float3(0.035, 1.7320508 * (0.035 - 0.02) + 0.02, 0.0));
        float r27 = max(abs(b26.lo.x + 0.0), abs(b26.hi.x + 0.0));
        Aabb b28 = Aabb(float3(-r27, b26.lo.y, -r27), float3(r27, b26.hi.y, r27));
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b30 = b29.grown(float3(abs(7e-04)));
        Aabb b31 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b32 = overlap(b30, b31);
        Aabb b33 = b25.join(b32);
        Aabb b34 = b20.join(b33);
        Aabb b35 = b34.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b36 = b35.moved(float3(0.0, 0.0, 0.08));
        Aabb b37 = b19.join(b36);
        return b37;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        R v1 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.005, 1u);
        float3 p2 = p0 - float3(0.01, 0.0, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.1, 1.0, 1.0));
        R v4 = sdfSphere<R>(f3.p, 0.028, 2u);
        R v5 = f3.apply(v4);
        R v6 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.003, 2u);
        R v7 = R.opIntersect(v5, v6);
        Frame f8 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        Frame f9 = revolved(f8.p, 0.0);
        R v10 = sdfEgg<R>(f9.p, 0.035, 0.02, 3u);
        R v11 = f9.apply(v10);
        R v12 = f8.apply(v11);
        R v13 = withNoise3(v12, p0, 7e-04, 80.0, 1, noise3Factor(7e-04, 80.0, 1));
        R v14 = sdfPlane<R>(p0, float3(0.0, 1.0, 0.0), 0.0, 3u);
        R v15 = R.opIntersect(v13, v14);
        R v16 = R.opUnion(v7, v15);
        R v17 = R.opUnion(v1, v16);
        float3 p18 = p0 - float3(0.012, 0.0, 0.0);
        Frame f19 = scaledUneven(p18, float3(1.1, 1.0, 1.0));
        R v20 = sdfSphere<R>(f19.p, 0.02, 4u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v17, v21);
        float3 p23 = p - float3(0.0, 0.0, 0.08);
        Frame f24 = rotated(p23, float3(1.0, 0.0, 0.0), 180.0);
        R v25 = sdfPlane<R>(f24.p, float3(0.0, -1.0, 0.0), 0.005, 1u);
        float3 p26 = f24.p - float3(0.01, 0.0, 0.0);
        Frame f27 = scaledUneven(p26, float3(1.1, 1.0, 1.0));
        R v28 = sdfSphere<R>(f27.p, 0.028, 2u);
        R v29 = f27.apply(v28);
        R v30 = sdfPlane<R>(f24.p, float3(0.0, -1.0, 0.0), 0.003, 2u);
        R v31 = R.opIntersect(v29, v30);
        Frame f32 = rotated(f24.p, float3(0.0, 0.0, 1.0), -90.0);
        Frame f33 = revolved(f32.p, 0.0);
        R v34 = sdfEgg<R>(f33.p, 0.035, 0.02, 3u);
        R v35 = f33.apply(v34);
        R v36 = f32.apply(v35);
        R v37 = withNoise3(v36, f24.p, 7e-04, 80.0, 1, noise3Factor(7e-04, 80.0, 1));
        R v38 = sdfPlane<R>(f24.p, float3(0.0, 1.0, 0.0), 0.0, 3u);
        R v39 = R.opIntersect(v37, v38);
        R v40 = R.opUnion(v31, v39);
        R v41 = R.opUnion(v25, v40);
        R v42 = f24.apply(v41);
        R v43 = R.opUnion(v22, v42);
        return v43;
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
