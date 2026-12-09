// Generated from bucket.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "wood" (0 unused).
import sdf;

public struct SlimeBucket : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(max(0.1, 0.13), 0.125), 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.125, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.13 + 0.004, 0.004, 0.13 + 0.004));
        Aabb b5 = b4.moved(float3(0.0, 0.25, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.1165 + 0.0025, 0.0025, 0.1165 + 0.0025));
        Aabb b7 = b6.moved(float3(0.0, 0.08, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.1235 + 0.0025, 0.0025, 0.1235 + 0.0025));
        Aabb b9 = b8.moved(float3(0.0, 0.17, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.004, 0.015, 0.015));
        Aabb b11 = b10.moved(float3(0.13, 0.23, 0.0));
        Aabb b12 = b11.mirrored(true, false, false);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.135 + 0.0025, 0.0025, 0.135 + 0.0025));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b15 = b14.moved(float3(0.0, 0.23, 0.0));
        Aabb b16 = b3.join(b5);
        Aabb b17 = b16.join(b7);
        Aabb b18 = b17.join(b9);
        Aabb b19 = b18.join(b12);
        Aabb b20 = b19.join(b15);
        Aabb b21 = Aabb.around(float3(-0.04, 0.365, 0.0), float3(0.04, 0.365, 0.0), 0.012);
        Aabb b22 = b20.join(b21);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.125, 0.0);
        Frame f1 = revolved(p0, 0.0);
        R v2 = sdfIsoscelesTrapezoid<R>(f1.p, 0.1, 0.13, 0.125, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.131, 0.0);
        Frame f5 = revolved(p4, 0.0);
        R v6 = sdfIsoscelesTrapezoid<R>(f5.p, 0.095, 0.125, 0.125, 1u);
        R v7 = f5.apply(v6);
        R v8 = R.opSubtract(v3, v7);
        float3 p9 = p - float3(0.0, 0.25, 0.0);
        R v10 = sdfTorus<R>(p9, 0.13, 0.004, 1u);
        float3 p11 = p - float3(0.0, 0.08, 0.0);
        R v12 = sdfTorus<R>(p11, 0.1165, 0.0025, 1u);
        float3 p13 = p - float3(0.0, 0.17, 0.0);
        R v14 = sdfTorus<R>(p13, 0.1235, 0.0025, 1u);
        Frame f15 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p16 = f15.p - float3(0.13, 0.23, 0.0);
        R v17 = sdfBox<R>(p16, float3(0.004, 0.015, 0.015), 0.003, 1u);
        R v18 = f15.apply(v17);
        float3 p19 = p - float3(0.0, 0.23, 0.0);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), -90.0);
        R v21 = sdfCappedTorus<R>(f20.p, 0.135, 0.0025, 90.0, 1u);
        R v22 = f20.apply(v21);
        R v23 = R.opUnion(v8, v10);
        R v24 = R.opUnion(v23, v12);
        R v25 = R.opUnion(v24, v14);
        R v26 = R.opUnion(v25, v18);
        R v27 = R.opUnion(v26, v22);
        R v28 = sdfCylinder<R>(p, float3(-0.04, 0.365, 0.0), float3(0.04, 0.365, 0.0), 0.012, 0.004, 2u);
        R v29 = R.opUnion(v27, v28);
        return v29;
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
