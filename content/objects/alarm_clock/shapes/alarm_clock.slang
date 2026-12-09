// Generated from content/_objects/alarm_clock/shapes/alarm_clock.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "metal" 2 "dial" 3 "mark" 4 "hand" (0 unused).
import sdf;

public struct SlimeAlarmClock : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06, 0.02, 0.06));
        Aabb b1 = b0.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.058 + 0.0025, 0.0025, 0.058 + 0.0025));
        Aabb b3 = b2.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b4 = b3.moved(float3(0.0, 0.0, 0.021));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b6 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b7 = overlap(b5, b6);
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b9 = b8.moved(float3(0.035, 0.07, 0.0));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb.around(float3(0.0, 0.06, 0.0), float3(0.0, 0.095, 0.0), 0.003);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.005));
        Aabb b13 = b12.moved(float3(0.0, 0.097, 0.0));
        Aabb b14 = Aabb.around(float3(0.03, -0.04, 0.0), float3(0.045, -0.068, 0.0), 0.005);
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.007));
        Aabb b17 = b16.moved(float3(0.045, -0.068, 0.0));
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = b1.join(b4);
        Aabb b20 = b19.join(b10);
        Aabb b21 = b20.join(b11);
        Aabb b22 = b21.join(b13);
        Aabb b23 = b22.join(b15);
        Aabb b24 = b23.join(b18);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.053, 0.001, 0.053));
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b27 = b26.moved(float3(0.0, 0.0, 0.02));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.005, 5e-04, 0.0015));
        Aabb b29 = b28.moved(float3(0.045, 0.0, 0.0));
        Aabb b30 = b29.aroundY();
        Aabb b31 = b30.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b32 = b31.moved(float3(0.0, 0.0, 0.0215));
        Aabb b33 = Aabb.centered(float3(0.0), float3(0.0015, 0.02, 5e-04));
        Aabb b34 = b33.moved(float3(0.0, 0.02, 0.0));
        Aabb b35 = b34.turned(rotationAbout(float3(0.0, 0.0, 1.0), -60.0));
        Aabb b36 = b35.moved(float3(0.0, 0.0, 0.023));
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.002, 0.014, 5e-04));
        Aabb b38 = b37.moved(float3(0.0, 0.013, 0.0));
        Aabb b39 = b38.turned(rotationAbout(float3(0.0, 0.0, 1.0), 75.0));
        Aabb b40 = b39.moved(float3(0.0, 0.0, 0.024));
        Aabb b41 = b36.join(b40);
        Aabb b42 = b24.join(b27);
        Aabb b43 = b42.join(b32);
        Aabb b44 = b43.join(b41);
        Aabb b45 = b44.moved(float3(0.0, 0.075, 0.0));
        return b45;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.075, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        R v2 = sdfCylinder<R>(f1.p, 0.06, 0.02, 0.006, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p0 - float3(0.0, 0.0, 0.021);
        Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), 90.0);
        R v6 = sdfTorus<R>(f5.p, 0.058, 0.0025, 1u);
        R v7 = f5.apply(v6);
        Frame f8 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        float3 p9 = f8.p - float3(0.035, 0.07, 0.0);
        Frame f10 = rotated(p9, float3(0.0, 0.0, 1.0), -30.0);
        R v11 = sdfSphere<R>(f10.p, 0.025, 1u);
        R v12 = sdfPlane<R>(f10.p, float3(0.0, -1.0, 0.0), -0.005, 1u);
        R v13 = R.opIntersect(v11, v12);
        R v14 = f10.apply(v13);
        R v15 = f8.apply(v14);
        R v16 = sdfCylinder<R>(p0, float3(0.0, 0.06, 0.0), float3(0.0, 0.095, 0.0), 0.003, 0.0, 1u);
        float3 p17 = p0 - float3(0.0, 0.097, 0.0);
        R v18 = sdfSphere<R>(p17, 0.005, 1u);
        Frame f19 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        R v20 = sdfCylinder<R>(f19.p, float3(0.03, -0.04, 0.0), float3(0.045, -0.068, 0.0), 0.005, 0.0, 1u);
        R v21 = f19.apply(v20);
        Frame f22 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        float3 p23 = f22.p - float3(0.045, -0.068, 0.0);
        R v24 = sdfSphere<R>(p23, 0.007, 1u);
        R v25 = f22.apply(v24);
        R v26 = R.opUnion(v3, v7);
        R v27 = R.opUnion(v26, v15);
        R v28 = R.opUnion(v27, v16);
        R v29 = R.opUnion(v28, v18);
        R v30 = R.opUnion(v29, v21);
        R v31 = R.opUnion(v30, v25);
        float3 p32 = p0 - float3(0.0, 0.0, 0.02);
        Frame f33 = rotated(p32, float3(1.0, 0.0, 0.0), 90.0);
        R v34 = sdfCylinder<R>(f33.p, 0.053, 0.001, 0.0, 2u);
        R v35 = f33.apply(v34);
        float3 p36 = p0 - float3(0.0, 0.0, 0.0215);
        Frame f37 = rotated(p36, float3(1.0, 0.0, 0.0), 90.0);
        Frame f38 = repeatedPolar(f37.p, 12);
        float3 p39 = f38.p - float3(0.045, 0.0, 0.0);
        R v40 = sdfBox<R>(p39, float3(0.005, 5e-04, 0.0015), 0.0, 3u);
        R v41 = f38.apply(v40);
        R v42 = f37.apply(v41);
        float3 p43 = p0 - float3(0.0, 0.0, 0.023);
        Frame f44 = rotated(p43, float3(0.0, 0.0, 1.0), -60.0);
        float3 p45 = f44.p - float3(0.0, 0.02, 0.0);
        R v46 = sdfBox<R>(p45, float3(0.0015, 0.02, 5e-04), 5e-04, 4u);
        R v47 = f44.apply(v46);
        float3 p48 = p0 - float3(0.0, 0.0, 0.024);
        Frame f49 = rotated(p48, float3(0.0, 0.0, 1.0), 75.0);
        float3 p50 = f49.p - float3(0.0, 0.013, 0.0);
        R v51 = sdfBox<R>(p50, float3(0.002, 0.014, 5e-04), 5e-04, 4u);
        R v52 = f49.apply(v51);
        R v53 = R.opUnion(v47, v52);
        R v54 = R.opUnion(v31, v35);
        R v55 = R.opUnion(v54, v42);
        R v56 = R.opUnion(v55, v53);
        return v56;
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
