// Generated from perfume_bottle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "perfume" 2 "gold" 3 "tube" 4 "bulb" (0 unused).
import sdf;

public struct SlimePerfumeBottle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.02 * 1.15470054, 0.04, 0.02));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 1.0, 0.6), b0.hi * float3(1.0, 1.0, 0.6)), max(b0.lo * float3(1.0, 1.0, 0.6), b0.hi * float3(1.0, 1.0, 0.6)));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 1.0, 0.0), 22.5));
        Aabb b3 = b2.moved(float3(0.0, 0.04, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.011, 0.007, 0.011));
        Aabb b5 = b4.moved(float3(0.0, 0.087, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.006, 0.006, 0.006));
        Aabb b7 = b6.moved(float3(0.0, 0.1, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.002, 0.015, 0.002));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b10 = b9.moved(float3(0.02, 0.105, 0.0));
        Aabb b11 = b5.join(b7);
        Aabb b12 = b11.join(b10);
        float3 c13 = float3(0.035, 0.105, 0.0);
        float3 c14 = float3(0.08, 0.11, 0.0);
        float3 c15 = float3(0.09, 0.04, 0.02);
        Aabb b16 = Aabb.around(c13, c15, 0.0).join(Aabb.around(c14, c14, 0.0));
        Aabb b17 = b16.grown(float3((0.0025 * max(1.0, 1.0))));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 1.3, 1.0), b18.hi * float3(1.0, 1.3, 1.0)), max(b18.lo * float3(1.0, 1.3, 1.0), b18.hi * float3(1.0, 1.3, 1.0)));
        Aabb b20 = b19.moved(float3(0.09, 0.025, 0.02));
        Aabb b21 = Aabb.centered(float3(0.0), float3(max(0.008, 0.001), 0.01, max(0.008, 0.001)));
        Aabb b22 = b21.moved(float3(0.09, 0.0, 0.02));
        Aabb b23 = b20.join(b22);
        Aabb b24 = b3.join(b12);
        Aabb b25 = b24.join(b17);
        Aabb b26 = b25.join(b23);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), 22.5);
        Frame f2 = scaledUneven(f1.p, float3(1.0, 1.0, 0.6));
        R v3 = sdfHexPrism<R>(f2.p, 0.02, 0.04, 1u);
        R v4 = f2.apply(v3);
        R v5 = f1.apply(v4);
        float3 p6 = p - float3(0.0, 0.087, 0.0);
        R v7 = sdfCylinder<R>(p6, 0.011, 0.007, 0.002, 2u);
        float3 p8 = p - float3(0.0, 0.1, 0.0);
        R v9 = sdfCylinder<R>(p8, 0.006, 0.006, 0.002, 2u);
        float3 p10 = p - float3(0.02, 0.105, 0.0);
        Frame f11 = rotated(p10, float3(0.0, 0.0, 1.0), 90.0);
        R v12 = sdfCylinder<R>(f11.p, 0.002, 0.015, 0.0, 2u);
        R v13 = f11.apply(v12);
        R v14 = R.opUnion(v7, v9);
        R v15 = R.opUnion(v14, v13);
        float3 q16 = p;
        float3 c17 = float3(0.035, 0.105, 0.0);
        float3 c18 = float3(0.08, 0.11, 0.0);
        float3 c19 = float3(0.09, 0.04, 0.02);
        CurveHit h20 = CurveHit.start();
        h20 = no_diff(curveQuadratic(h20, q16, c17, c18, c19));
        R v21 = sdfWire<R>(q16, h20, 0.0025, 0.0025 * 1.0, 3u);
        float3 p22 = p - float3(0.09, 0.025, 0.02);
        Frame f23 = scaledUneven(p22, float3(1.0, 1.3, 1.0));
        R v24 = sdfSphere<R>(f23.p, 0.016, 4u);
        R v25 = f23.apply(v24);
        float3 p26 = p - float3(0.09, 0.0, 0.02);
        R v27 = sdfCone<R>(p26, 0.01, 0.008, 0.001, 4u);
        R v28 = R.opUnion(v25, v27);
        R v29 = R.opUnion(v5, v15);
        R v30 = R.opUnion(v29, v21);
        R v31 = R.opUnion(v30, v28);
        return v31;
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
