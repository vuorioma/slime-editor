// Generated from watering_can.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "brass" (0 unused).
import sdf;

public struct SlimeWateringCan : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09, 0.1, 0.09));
        Aabb b1 = b0.moved(float3(0.0, 0.1, 0.0));
        Aabb b2 = Aabb.around(float3(0.06, 0.05, 0.0), float3(0.26, 0.22, 0.0), max(0.025, 0.011));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.07 + 0.007, 0.007, 0.07 + 0.007));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b5 = b4.moved(float3(-0.01, 0.2, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.05 + 0.007, 0.007, 0.05 + 0.007));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b9 = b8.moved(float3(-0.09, 0.12, 0.0));
        Aabb b10 = b1.join(b2);
        Aabb b11 = b10.join(b5);
        Aabb b12 = b11.join(b9);
        Aabb b13 = Aabb.around(float3(0.255, 0.215, 0.0), float3(0.275, 0.232, 0.0), 0.026);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.03 + 0.003, 0.003, 0.03 + 0.003));
        Aabb b15 = b14.moved(float3(-0.04, 0.2, 0.0));
        Aabb b16 = b13.join(b15);
        Aabb b17 = b12.join(b16);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.09, 0.1, 0.02, 1u);
        float3 p2 = p - float3(-0.04, 0.2, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.03, 0.02, 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        R v5 = sdfCone<R>(p, float3(0.06, 0.05, 0.0), float3(0.26, 0.22, 0.0), 0.025, 0.011, 1u);
        float3 p6 = p - float3(-0.01, 0.2, 0.0);
        Frame f7 = rotated(p6, float3(1.0, 0.0, 0.0), -90.0);
        R v8 = sdfCappedTorus<R>(f7.p, 0.07, 0.007, 75.0, 1u);
        R v9 = f7.apply(v8);
        float3 p10 = p - float3(-0.09, 0.12, 0.0);
        Frame f11 = rotated(p10, float3(0.0, 0.0, 1.0), 90.0);
        Frame f12 = rotated(f11.p, float3(1.0, 0.0, 0.0), 90.0);
        R v13 = sdfCappedTorus<R>(f12.p, 0.05, 0.007, 80.0, 1u);
        R v14 = f12.apply(v13);
        R v15 = f11.apply(v14);
        R v16 = R.opUnion(v4, v5);
        R v17 = R.opUnion(v16, v9);
        R v18 = R.opUnion(v17, v15);
        R v19 = sdfCylinder<R>(p, float3(0.255, 0.215, 0.0), float3(0.275, 0.232, 0.0), 0.026, 0.004, 2u);
        float3 p20 = p - float3(-0.04, 0.2, 0.0);
        R v21 = sdfTorus<R>(p20, 0.03, 0.003, 2u);
        R v22 = R.opUnion(v19, v21);
        R v23 = R.opUnion(v18, v22);
        return v23;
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
