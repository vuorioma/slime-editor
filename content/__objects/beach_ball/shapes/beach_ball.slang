// Generated from content/_objects/beach_ball/shapes/beach_ball.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "yellow" 3 "blue" 4 "red" (0 unused).
import sdf;

public struct SlimeBeachBall : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.07, 0.03, 0.07));
        Aabb b1 = b0.moved(float3(0.0, 0.18, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.07, 0.03, 0.07));
        Aabb b3 = b2.moved(float3(0.0, -0.18, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b6 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 1.0, 0.0), 60.0));
        Aabb b8 = overlap(b5, b7);
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 1.0, 0.0), 60.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), 60.0));
        Aabb b13 = overlap(b10, b12);
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), 240.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b16 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 1.0, 0.0), 60.0));
        Aabb b18 = overlap(b15, b17);
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 120.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b21 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 60.0));
        Aabb b23 = overlap(b20, b22);
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 1.0, 0.0), 300.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b26 = b24.join(b25);
        Aabb b27 = b19.join(b26);
        Aabb b28 = b14.join(b27);
        Aabb b29 = b9.join(b28);
        Aabb b30 = b4.join(b29);
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.012, 0.006, 0.012));
        Aabb b32 = b31.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b33 = b32.moved(float3(0.0, 0.0, 0.2));
        Aabb b34 = b30.join(b33);
        Aabb b35 = b34.moved(float3(0.0, 0.2, 0.0));
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.2, 0.0);
        float3 p1 = p0 - float3(0.0, 0.18, 0.0);
        R v2 = sdfCylinder<R>(p1, 0.07, 0.03, 0.0, 1u);
        float3 p3 = p0 - float3(0.0, -0.18, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.07, 0.03, 0.0, 1u);
        R v5 = R.opUnion(v2, v4);
        Frame f6 = rotated(p0, float3(0.0, 1.0, 0.0), 60.0);
        R v7 = sdfPlane<R>(f6.p, float3(0.0, 0.0, 1.0), 0.0, 2u);
        Frame f8 = rotated(f6.p, float3(0.0, 1.0, 0.0), 60.0);
        R v9 = sdfPlane<R>(f8.p, float3(0.0, 0.0, -1.0), 0.0, 2u);
        R v10 = f8.apply(v9);
        R v11 = R.opIntersect(v7, v10);
        R v12 = f6.apply(v11);
        Frame f13 = rotated(p0, float3(0.0, 1.0, 0.0), 240.0);
        R v14 = sdfPlane<R>(f13.p, float3(0.0, 0.0, 1.0), 0.0, 2u);
        Frame f15 = rotated(f13.p, float3(0.0, 1.0, 0.0), 60.0);
        R v16 = sdfPlane<R>(f15.p, float3(0.0, 0.0, -1.0), 0.0, 2u);
        R v17 = f15.apply(v16);
        R v18 = R.opIntersect(v14, v17);
        R v19 = f13.apply(v18);
        Frame f20 = rotated(p0, float3(0.0, 1.0, 0.0), 120.0);
        R v21 = sdfPlane<R>(f20.p, float3(0.0, 0.0, 1.0), 0.0, 3u);
        Frame f22 = rotated(f20.p, float3(0.0, 1.0, 0.0), 60.0);
        R v23 = sdfPlane<R>(f22.p, float3(0.0, 0.0, -1.0), 0.0, 3u);
        R v24 = f22.apply(v23);
        R v25 = R.opIntersect(v21, v24);
        R v26 = f20.apply(v25);
        Frame f27 = rotated(p0, float3(0.0, 1.0, 0.0), 300.0);
        R v28 = sdfPlane<R>(f27.p, float3(0.0, 0.0, 1.0), 0.0, 3u);
        Frame f29 = rotated(f27.p, float3(0.0, 1.0, 0.0), 60.0);
        R v30 = sdfPlane<R>(f29.p, float3(0.0, 0.0, -1.0), 0.0, 3u);
        R v31 = f29.apply(v30);
        R v32 = R.opIntersect(v28, v31);
        R v33 = f27.apply(v32);
        R v34 = sdfSphere<R>(p0, 0.2, 4u);
        R v35 = R.opUnion(v33, v34);
        R v36 = R.opUnion(v26, v35);
        R v37 = R.opUnion(v19, v36);
        R v38 = R.opUnion(v12, v37);
        R v39 = R.opUnion(v5, v38);
        float3 p40 = p0 - float3(0.0, 0.0, 0.2);
        Frame f41 = rotated(p40, float3(1.0, 0.0, 0.0), 90.0);
        R v42 = sdfCylinder<R>(f41.p, 0.012, 0.006, 0.004, 1u);
        R v43 = f41.apply(v42);
        R v44 = R.opUnion(v39, v43);
        return v44;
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
