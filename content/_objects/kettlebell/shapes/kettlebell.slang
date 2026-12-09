// Generated from kettlebell.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "band" 2 "iron" (0 unused).
import sdf;

public struct SlimeKettlebell : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11));
        Aabb b1 = b0.moved(float3(0.0, 0.1, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.07 + 0.0085, 0.0085, 0.07 + 0.0085));
        Aabb b5 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b6 = b5.moved(float3(0.0, 0.0, -0.01));
        Aabb b7 = overlap(b4, b6);
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(0.0, 0.2, 0.0));
        Aabb b10 = Aabb.around(float3(0.07, 0.19, 0.0), float3(0.06, 0.15, 0.0), 0.017);
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = b3.join(b9);
        Aabb b13 = b12.join(b11);
        return b13;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        R v1 = sdfSphere<R>(p0, 0.11, 2u);
        R v2 = sdfPlane<R>(p, float3(0.0, -1.0, 0.0), -0.008, 2u);
        R v3 = R.opIntersect(v1, v2);
        float3 p4 = p - float3(0.0, 0.2, 0.0);
        Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), 90.0);
        R v6 = sdfTorus<R>(f5.p, 0.07, 0.0085, 2u);
        float3 p7 = f5.p - float3(0.0, 0.0, -0.01);
        R v8 = sdfPlane<R>(p7, float3(0.0, 0.0, 1.0), 0.0, 2u);
        R v9 = R.opIntersect(v6, v8);
        R v10 = f5.apply(v9);
        Frame f11 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v12 = sdfCylinder<R>(f11.p, float3(0.07, 0.19, 0.0), float3(0.06, 0.15, 0.0), 0.017, 0.0, 2u);
        R v13 = f11.apply(v12);
        R v14 = R.opUnion(v3, v10);
        R v15 = R.opUnion(v14, v13);
        float3 p16 = p - float3(0.0, 0.11, 0.0);
        float v17 = sdfBox<float>(p16, float3(0.15, 0.015, 0.15), 0.0, 0u);
        R v18 = v17 < 0.0 ? v15.withSlot(1u) : v15;
        return v18;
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
