// Generated from headphones.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "band" 2 "cushion" 3 "cup" (0 unused).
import sdf;

public struct SlimeHeadphones : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.085 + 0.006, 0.006, 0.085 + 0.006));
        Aabb b1 = b0.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b2 = b1.moved(float3(0.0, 0.11, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.076 + 0.006, 0.006, 0.076 + 0.006));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b5 = b4.moved(float3(0.0, 0.11, 0.0));
        Aabb b6 = Aabb.around(float3(0.088, 0.09, 0.0), float3(0.084, 0.05, 0.0), length(float2(0.004, 0.004)));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.042, 0.014, 0.042));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.03 + 0.01, 0.01, 0.03 + 0.01));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b11 = b10.moved(float3(-0.016, 0.0, 0.0));
        Aabb b12 = b8.join(b11);
        Aabb b13 = b12.moved(float3(0.075, 0.04, 0.0));
        Aabb b14 = b6.join(b13);
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = b2.join(b5);
        Aabb b17 = b16.join(b15);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.11, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), -90.0);
        R v2 = sdfCappedTorus<R>(f1.p, 0.085, 0.006, 95.0, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.11, 0.0);
        Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), -90.0);
        R v6 = sdfCappedTorus<R>(f5.p, 0.076, 0.006, 60.0, 2u);
        R v7 = f5.apply(v6);
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v9 = sdfBeam<R>(f8.p, float3(0.088, 0.09, 0.0), float3(0.084, 0.05, 0.0), float2(0.004, 0.004), 0.0, 1u);
        float3 p10 = f8.p - float3(0.075, 0.04, 0.0);
        Frame f11 = rotated(p10, float3(0.0, 0.0, 1.0), 90.0);
        R v12 = sdfCylinder<R>(f11.p, 0.042, 0.014, 0.01, 3u);
        R v13 = f11.apply(v12);
        float3 p14 = p10 - float3(-0.016, 0.0, 0.0);
        Frame f15 = rotated(p14, float3(0.0, 0.0, 1.0), 90.0);
        R v16 = sdfTorus<R>(f15.p, 0.03, 0.01, 2u);
        R v17 = f15.apply(v16);
        R v18 = R.opUnion(v13, v17);
        R v19 = R.opUnion(v9, v18);
        R v20 = f8.apply(v19);
        R v21 = R.opUnion(v3, v7);
        R v22 = R.opUnion(v21, v20);
        return v22;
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
