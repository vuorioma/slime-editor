// Generated from content/_objects/abacus/shapes/abacus.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" 3 "red" 4 "orange" 5 "yellow" 6 "green" 7 "blue" (0 unused).
import sdf;

public struct SlimeAbacus : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.01, 0.15, 0.015));
        Aabb b1 = b0.moved(float3(0.14, 0.16, 0.0));
        Aabb b2 = b1.mirrored(true, false, false);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.015, 0.01, 0.06));
        Aabb b4 = b3.moved(float3(0.14, 0.01, 0.0));
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = b2.join(b5);
        Aabb b7 = Aabb.around(float3(-0.13, 0.0, 0.0), float3(0.13, 0.0, 0.0), 0.002);
        Aabb b8 = b7.grown(float3(0.0, 0.025, 0.0) * (float3(1.0, 10.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 0.165, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b11 = Aabb(min(b10.lo * float3(0.8, 1.0, 1.0), b10.hi * float3(0.8, 1.0, 1.0)), max(b10.lo * float3(0.8, 1.0, 1.0), b10.hi * float3(0.8, 1.0, 1.0)));
        Aabb b12 = b11.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(-0.05, 0.0525, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b15 = Aabb(min(b14.lo * float3(0.8, 1.0, 1.0), b14.hi * float3(0.8, 1.0, 1.0)), max(b14.lo * float3(0.8, 1.0, 1.0), b14.hi * float3(0.8, 1.0, 1.0)));
        Aabb b16 = b15.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b17 = b16.moved(float3(0.0, 0.0775, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b19 = Aabb(min(b18.lo * float3(0.8, 1.0, 1.0), b18.hi * float3(0.8, 1.0, 1.0)), max(b18.lo * float3(0.8, 1.0, 1.0), b18.hi * float3(0.8, 1.0, 1.0)));
        Aabb b20 = b19.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b21 = b20.moved(float3(0.05, 0.1025, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b23 = Aabb(min(b22.lo * float3(0.8, 1.0, 1.0), b22.hi * float3(0.8, 1.0, 1.0)), max(b22.lo * float3(0.8, 1.0, 1.0), b22.hi * float3(0.8, 1.0, 1.0)));
        Aabb b24 = b23.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b25 = b24.moved(float3(-0.05, 0.1275, 0.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b27 = Aabb(min(b26.lo * float3(0.8, 1.0, 1.0), b26.hi * float3(0.8, 1.0, 1.0)), max(b26.lo * float3(0.8, 1.0, 1.0), b26.hi * float3(0.8, 1.0, 1.0)));
        Aabb b28 = b27.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b29 = b28.moved(float3(0.0, 0.1525, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b31 = Aabb(min(b30.lo * float3(0.8, 1.0, 1.0), b30.hi * float3(0.8, 1.0, 1.0)), max(b30.lo * float3(0.8, 1.0, 1.0), b30.hi * float3(0.8, 1.0, 1.0)));
        Aabb b32 = b31.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b33 = b32.moved(float3(0.05, 0.1775, 0.0));
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b35 = Aabb(min(b34.lo * float3(0.8, 1.0, 1.0), b34.hi * float3(0.8, 1.0, 1.0)), max(b34.lo * float3(0.8, 1.0, 1.0), b34.hi * float3(0.8, 1.0, 1.0)));
        Aabb b36 = b35.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b37 = b36.moved(float3(-0.05, 0.2025, 0.0));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b39 = Aabb(min(b38.lo * float3(0.8, 1.0, 1.0), b38.hi * float3(0.8, 1.0, 1.0)), max(b38.lo * float3(0.8, 1.0, 1.0), b38.hi * float3(0.8, 1.0, 1.0)));
        Aabb b40 = b39.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b41 = b40.moved(float3(0.0, 0.2275, 0.0));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b43 = Aabb(min(b42.lo * float3(0.8, 1.0, 1.0), b42.hi * float3(0.8, 1.0, 1.0)), max(b42.lo * float3(0.8, 1.0, 1.0), b42.hi * float3(0.8, 1.0, 1.0)));
        Aabb b44 = b43.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b45 = b44.moved(float3(0.05, 0.2525, 0.0));
        Aabb b46 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b47 = Aabb(min(b46.lo * float3(0.8, 1.0, 1.0), b46.hi * float3(0.8, 1.0, 1.0)), max(b46.lo * float3(0.8, 1.0, 1.0), b46.hi * float3(0.8, 1.0, 1.0)));
        Aabb b48 = b47.grown(float3(0.016, 0.0, 0.0) * (float3(10.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b49 = b48.moved(float3(-0.05, 0.2775, 0.0));
        Aabb b50 = b6.join(b9);
        Aabb b51 = b50.join(b13);
        Aabb b52 = b51.join(b17);
        Aabb b53 = b52.join(b21);
        Aabb b54 = b53.join(b25);
        Aabb b55 = b54.join(b29);
        Aabb b56 = b55.join(b33);
        Aabb b57 = b56.join(b37);
        Aabb b58 = b57.join(b41);
        Aabb b59 = b58.join(b45);
        Aabb b60 = b59.join(b49);
        return b60;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.14, 0.16, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.01, 0.15, 0.015), 0.004, 1u);
        R v3 = f0.apply(v2);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.14, 0.01, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.015, 0.01, 0.06), 0.004, 1u);
        R v7 = f4.apply(v6);
        R v8 = R.opUnion(v3, v7);
        float3 p9 = p - float3(0.0, 0.165, 0.0);
        float3 p10 = repeatCentered(p9, float3(0.0, 0.025, 0.0), float3(1.0, 10.0, 1.0));
        R v11 = sdfCylinder<R>(p10, float3(-0.13, 0.0, 0.0), float3(0.13, 0.0, 0.0), 0.002, 0.0, 2u);
        float3 p12 = p - float3(-0.05, 0.0525, 0.0);
        float3 p13 = repeatCentered(p12, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f14 = scaledUneven(p13, float3(0.8, 1.0, 1.0));
        R v15 = sdfSphere<R>(f14.p, 0.009, 3u);
        R v16 = f14.apply(v15);
        float3 p17 = p - float3(0.0, 0.0775, 0.0);
        float3 p18 = repeatCentered(p17, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f19 = scaledUneven(p18, float3(0.8, 1.0, 1.0));
        R v20 = sdfSphere<R>(f19.p, 0.009, 4u);
        R v21 = f19.apply(v20);
        float3 p22 = p - float3(0.05, 0.1025, 0.0);
        float3 p23 = repeatCentered(p22, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f24 = scaledUneven(p23, float3(0.8, 1.0, 1.0));
        R v25 = sdfSphere<R>(f24.p, 0.009, 5u);
        R v26 = f24.apply(v25);
        float3 p27 = p - float3(-0.05, 0.1275, 0.0);
        float3 p28 = repeatCentered(p27, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f29 = scaledUneven(p28, float3(0.8, 1.0, 1.0));
        R v30 = sdfSphere<R>(f29.p, 0.009, 6u);
        R v31 = f29.apply(v30);
        float3 p32 = p - float3(0.0, 0.1525, 0.0);
        float3 p33 = repeatCentered(p32, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f34 = scaledUneven(p33, float3(0.8, 1.0, 1.0));
        R v35 = sdfSphere<R>(f34.p, 0.009, 7u);
        R v36 = f34.apply(v35);
        float3 p37 = p - float3(0.05, 0.1775, 0.0);
        float3 p38 = repeatCentered(p37, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f39 = scaledUneven(p38, float3(0.8, 1.0, 1.0));
        R v40 = sdfSphere<R>(f39.p, 0.009, 3u);
        R v41 = f39.apply(v40);
        float3 p42 = p - float3(-0.05, 0.2025, 0.0);
        float3 p43 = repeatCentered(p42, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f44 = scaledUneven(p43, float3(0.8, 1.0, 1.0));
        R v45 = sdfSphere<R>(f44.p, 0.009, 4u);
        R v46 = f44.apply(v45);
        float3 p47 = p - float3(0.0, 0.2275, 0.0);
        float3 p48 = repeatCentered(p47, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f49 = scaledUneven(p48, float3(0.8, 1.0, 1.0));
        R v50 = sdfSphere<R>(f49.p, 0.009, 5u);
        R v51 = f49.apply(v50);
        float3 p52 = p - float3(0.05, 0.2525, 0.0);
        float3 p53 = repeatCentered(p52, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f54 = scaledUneven(p53, float3(0.8, 1.0, 1.0));
        R v55 = sdfSphere<R>(f54.p, 0.009, 6u);
        R v56 = f54.apply(v55);
        float3 p57 = p - float3(-0.05, 0.2775, 0.0);
        float3 p58 = repeatCentered(p57, float3(0.016, 0.0, 0.0), float3(10.0, 1.0, 1.0));
        Frame f59 = scaledUneven(p58, float3(0.8, 1.0, 1.0));
        R v60 = sdfSphere<R>(f59.p, 0.009, 7u);
        R v61 = f59.apply(v60);
        R v62 = R.opUnion(v8, v11);
        R v63 = R.opUnion(v62, v16);
        R v64 = R.opUnion(v63, v21);
        R v65 = R.opUnion(v64, v26);
        R v66 = R.opUnion(v65, v31);
        R v67 = R.opUnion(v66, v36);
        R v68 = R.opUnion(v67, v41);
        R v69 = R.opUnion(v68, v46);
        R v70 = R.opUnion(v69, v51);
        R v71 = R.opUnion(v70, v56);
        R v72 = R.opUnion(v71, v61);
        return v72;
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
