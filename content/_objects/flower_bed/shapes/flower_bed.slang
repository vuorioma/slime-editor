// Generated from flower_bed.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "soil" 3 "stem" 4 "bloom" (0 unused).
import sdf;

public struct SlimeFlowerBed : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.8, 0.09, 0.3));
        Aabb b1 = b0.moved(float3(0.0, 0.09, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.76, 0.02, 0.26));
        Aabb b3 = b2.moved(float3(0.0, 0.12, 0.0));
        Aabb b4 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.3, 0.0), 0.004);
        float3 c5 = float3(0.0, 0.02, 0.0);
        float3 c6 = float3(0.03, 0.08, 0.0);
        float3 c7 = float3(0.045, 0.15, 0.0);
        Aabb b8 = Aabb.around(c5, c7, 0.0).join(Aabb.around(c6, c6, 0.0));
        Aabb b9 = b8.grown(float3((0.008 * max(1.0, 0.0))));
        float3 c10 = float3(0.0, 0.03, 0.0);
        float3 c11 = float3(-0.025, 0.09, 0.01);
        float3 c12 = float3(-0.04, 0.17, 0.02);
        Aabb b13 = Aabb.around(c10, c12, 0.0).join(Aabb.around(c11, c11, 0.0));
        Aabb b14 = b13.grown(float3((0.008 * max(1.0, 0.0))));
        Aabb b15 = b4.join(b9);
        Aabb b16 = b15.join(b14);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b18 = b17.grown(float3(0.0015));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 1.4, 1.0), b18.hi * float3(1.0, 1.4, 1.0)), max(b18.lo * float3(1.0, 1.4, 1.0), b18.hi * float3(1.0, 1.4, 1.0)));
        Aabb b20 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b21 = overlap(b19, b20);
        Aabb b22 = b21.moved(float3(0.0, 0.33, 0.0));
        Aabb b23 = b16.join(b22);
        Aabb b24 = b23.aroundY().grown(float3(0.01, 0.0, 0.005) + float3(0.12, 0.0, 0.1) * (float3(12.0, 1.0, 5.0) - 1.0) * 0.5);
        Aabb b25 = b24.moved(float3(0.0, 0.14, 0.0));
        Aabb b26 = b1.join(b3);
        Aabb b27 = b26.join(b25);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.09, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.8, 0.09, 0.3), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.12, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.75, 0.1, 0.25), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(0.0, 0.12, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.76, 0.02, 0.26), 0.0, 2u);
        float3 p7 = p - float3(0.0, 0.14, 0.0);
        Frame f8 = scattered(p7, float3(0.12, 0.0, 0.1), float3(12.0, 1.0, 5.0), float3(0.01, 0.0, 0.005), 180.0, 0.0);
        R v9 = sdfCylinder<R>(f8.p, float3(0.0, 0.0, 0.0), float3(0.0, 0.3, 0.0), 0.004, 0.0, 3u);
        float3 q10 = f8.p;
        float3 c11 = float3(0.0, 0.02, 0.0);
        float3 c12 = float3(0.03, 0.08, 0.0);
        float3 c13 = float3(0.045, 0.15, 0.0);
        CurveHit h14 = CurveHit.start();
        h14 = no_diff(curveQuadratic(h14, q10, c11, c12, c13));
        R v15 = sdfWire<R>(q10, h14, 0.008, 0.008 * 0.0, 3u);
        float3 q16 = f8.p;
        float3 c17 = float3(0.0, 0.03, 0.0);
        float3 c18 = float3(-0.025, 0.09, 0.01);
        float3 c19 = float3(-0.04, 0.17, 0.02);
        CurveHit h20 = CurveHit.start();
        h20 = no_diff(curveQuadratic(h20, q16, c17, c18, c19));
        R v21 = sdfWire<R>(q16, h20, 0.008, 0.008 * 0.0, 3u);
        R v22 = R.opUnion(v9, v15);
        R v23 = R.opUnion(v22, v21);
        float3 p24 = f8.p - float3(0.0, 0.33, 0.0);
        Frame f25 = scaledUneven(p24, float3(1.0, 1.4, 1.0));
        R v26 = sdfSphere<R>(f25.p, 0.022, 4u);
        R v27 = onion(v26, 0.0015);
        R v28 = f25.apply(v27);
        R v29 = sdfPlane<R>(p24, float3(0.0, 1.0, 0.0), 0.02, 4u);
        R v30 = R.opIntersect(v28, v29);
        R v31 = R.opUnion(v23, v30);
        R v32 = f8.apply(v31);
        R v33 = R.opUnion(v4, v6);
        R v34 = R.opUnion(v33, v32);
        return v34;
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

    // The box of a part on a bone, where the bone is now; at rest without a pose.
    static Aabb boneBox(Bone bone, Aabb box) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return box;
        BoneMatrix m = pose.bone(bone.index);
        return box.turned(m.linear()).moved(m.translation());
    }

    // The box of a part in the box overlap of two.
    static Aabb overlap(Aabb a, Aabb b) { return Aabb(max(a.lo, b.lo), min(a.hi, b.hi)); }
}
