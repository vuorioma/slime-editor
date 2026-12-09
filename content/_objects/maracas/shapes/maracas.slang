// Generated from maracas.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "band" 2 "red" 3 "wood" 4 "green" (0 unused).
import sdf;

public struct SlimeMaracas : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b1 = Aabb(min(b0.lo * float3(1.15, 1.0, 1.0), b0.hi * float3(1.15, 1.0, 1.0)), max(b0.lo * float3(1.15, 1.0, 1.0), b0.hi * float3(1.15, 1.0, 1.0)));
        Aabb b2 = b1.moved(float3(0.17, 0.04, 0.0));
        Aabb b3 = Aabb.around(float3(0.0, 0.012, 0.0), float3(0.14, 0.03, 0.0), 0.011);
        Aabb b4 = b2.join(b3);
        Aabb b5 = b4.moved(float3(-0.1, 0.0, 0.03));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b8 = Aabb(min(b7.lo * float3(1.15, 1.0, 1.0), b7.hi * float3(1.15, 1.0, 1.0)), max(b7.lo * float3(1.15, 1.0, 1.0), b7.hi * float3(1.15, 1.0, 1.0)));
        Aabb b9 = b8.moved(float3(0.17, 0.04, 0.0));
        Aabb b10 = Aabb.around(float3(0.0, 0.012, 0.0), float3(0.14, 0.03, 0.0), 0.011);
        Aabb b11 = b9.join(b10);
        Aabb b12 = b11.moved(float3(-0.1, 0.0, -0.04));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), -25.0));
        Aabb b14 = b6.join(b13);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), 20.0);
        float3 p1 = f0.p - float3(-0.1, 0.0, 0.03);
        float3 p2 = p1 - float3(0.17, 0.04, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.15, 1.0, 1.0));
        R v4 = sdfSphere<R>(f3.p, 0.04, 2u);
        R v5 = f3.apply(v4);
        float3 p6 = p1 - float3(0.17, 0.04, 0.0);
        float v7 = sdfCylinder<float>(p6, float3(-0.006, 0.0, 0.0), float3(0.006, 0.0, 0.0), 0.06, 0.0, 0u);
        R v8 = v7 < 0.0 ? v5.withSlot(1u) : v5;
        R v9 = sdfCylinder<R>(p1, float3(0.0, 0.012, 0.0), float3(0.14, 0.03, 0.0), 0.011, 0.005, 3u);
        R v10 = R.opUnion(v8, v9);
        R v11 = f0.apply(v10);
        Frame f12 = rotated(p, float3(0.0, 1.0, 0.0), -25.0);
        float3 p13 = f12.p - float3(-0.1, 0.0, -0.04);
        float3 p14 = p13 - float3(0.17, 0.04, 0.0);
        Frame f15 = scaledUneven(p14, float3(1.15, 1.0, 1.0));
        R v16 = sdfSphere<R>(f15.p, 0.04, 4u);
        R v17 = f15.apply(v16);
        float3 p18 = p13 - float3(0.17, 0.04, 0.0);
        float v19 = sdfCylinder<float>(p18, float3(-0.006, 0.0, 0.0), float3(0.006, 0.0, 0.0), 0.06, 0.0, 0u);
        R v20 = v19 < 0.0 ? v17.withSlot(1u) : v17;
        R v21 = sdfCylinder<R>(p13, float3(0.0, 0.012, 0.0), float3(0.14, 0.03, 0.0), 0.011, 0.005, 3u);
        R v22 = R.opUnion(v20, v21);
        R v23 = f12.apply(v22);
        R v24 = R.opUnion(v11, v23);
        return v24;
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
