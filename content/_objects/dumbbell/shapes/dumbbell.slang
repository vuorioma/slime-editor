// Generated from dumbbell.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rubber" 2 "chrome" (0 unused).
import sdf;

public struct SlimeDumbbell : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.055 * 1.15470054, 0.035, 0.055));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b3 = b2.moved(float3(0.11, 0.0, 0.0));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = Aabb.around(float3(-0.08, 0.0, 0.0), float3(0.08, 0.0, 0.0), 0.016);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.016 + 0.0015, 0.0015, 0.016 + 0.0015));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b8 = b7.grown(float3(0.012, 0.0, 0.0) * (float3(11.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b5.join(b8);
        Aabb b10 = b4.join(b9);
        Aabb b11 = b10.moved(float3(0.0, 0.055, 0.0));
        return b11;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.055, 0.0);
        Frame f1 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        float3 p2 = f1.p - float3(0.11, 0.0, 0.0);
        Frame f3 = rotated(p2, float3(0.0, 0.0, 1.0), 90.0);
        Frame f4 = rotated(f3.p, float3(0.0, 1.0, 0.0), 30.0);
        R v5 = sdfHexPrism<R>(f4.p, 0.055, 0.035, 1u);
        R v6 = f4.apply(v5);
        R v7 = f3.apply(v6);
        R v8 = f1.apply(v7);
        R v9 = sdfCylinder<R>(p0, float3(-0.08, 0.0, 0.0), float3(0.08, 0.0, 0.0), 0.016, 0.0, 2u);
        float3 p10 = repeatCentered(p0, float3(0.012, 0.0, 0.0), float3(11.0, 1.0, 1.0));
        Frame f11 = rotated(p10, float3(0.0, 0.0, 1.0), 90.0);
        R v12 = sdfTorus<R>(f11.p, 0.016, 0.0015, 2u);
        R v13 = f11.apply(v12);
        R v14 = R.opUnion(v9, v13);
        R v15 = R.opUnion(v8, v14);
        return v15;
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
