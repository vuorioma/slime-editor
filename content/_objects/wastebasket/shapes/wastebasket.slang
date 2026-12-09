// Generated from wastebasket.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "metal" 2 "paper" (0 unused).
import sdf;

public struct SlimeWastebasket : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.12, 0.003, 0.12));
        Aabb b1 = b0.moved(float3(0.0, 0.003, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.14 + 0.004, 0.004, 0.14 + 0.004));
        Aabb b3 = b2.moved(float3(0.0, 0.32, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.12 + 0.004, 0.004, 0.12 + 0.004));
        Aabb b5 = b4.moved(float3(0.0, 0.01, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.13 + 0.0015, 0.0125, 0.13 + 0.0015));
        Aabb b7 = b6.moved(float3(0.0, 0.16, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.0025, 0.16, 0.0025));
        Aabb b9 = b8.moved(float3(0.14, 0.0, 0.0));
        Aabb b10 = b9.aroundY();
        Aabb b11 = Aabb(float3(b10.lo.x * max(0.86, 1.0), b10.lo.y, b10.lo.z * max(0.86, 1.0)), float3(b10.hi.x * max(0.86, 1.0), b10.hi.y, b10.hi.z * max(0.86, 1.0)));
        Aabb b12 = b11.moved(float3(0.0, 0.16, 0.0));
        Aabb b13 = b1.join(b3);
        Aabb b14 = b13.join(b5);
        Aabb b15 = b14.join(b7);
        Aabb b16 = b15.join(b12);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b18 = b17.grown(float3(abs(0.012)));
        Aabb b19 = b18.moved(float3(0.03, 0.06, -0.02));
        Aabb b20 = b16.join(b19);
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.003, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.12, 0.003, 0.0, 1u);
        float3 p2 = p - float3(0.0, 0.32, 0.0);
        R v3 = sdfTorus<R>(p2, 0.14, 0.004, 1u);
        float3 p4 = p - float3(0.0, 0.01, 0.0);
        R v5 = sdfTorus<R>(p4, 0.12, 0.004, 1u);
        float3 p6 = p - float3(0.0, 0.16, 0.0);
        R v7 = sdfTube<R>(p6, 0.13, 0.0015, 0.0125, 1u);
        float3 p8 = p - float3(0.0, 0.16, 0.0);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.0025, 0.16, 0.0025));
        Aabb b10 = b9.moved(float3(0.14, 0.0, 0.0));
        Aabb b11 = b10.aroundY();
        Frame f12 = tapered(p8, 0.86, 1.0, 0.16, no_diff(taperFactor(0.86, 1.0, 0.16, length(max(abs(b11.lo.xz), abs(b11.hi.xz))))));
        Frame f13 = repeatedPolar(f12.p, 40);
        float3 p14 = f13.p - float3(0.14, 0.0, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.0025, 0.16, 0.0, 1u);
        R v16 = f13.apply(v15);
        R v17 = f12.apply(v16);
        R v18 = R.opUnion(v1, v3);
        R v19 = R.opUnion(v18, v5);
        R v20 = R.opUnion(v19, v7);
        R v21 = R.opUnion(v20, v17);
        float3 p22 = p - float3(0.03, 0.06, -0.02);
        R v23 = sdfSphere<R>(p22, 0.05, 2u);
        R v24 = withNoise3(v23, p22, 0.012, 30.0, 2, noise3Factor(0.012, 30.0, 2));
        R v25 = R.opUnion(v21, v24);
        return v25;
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
