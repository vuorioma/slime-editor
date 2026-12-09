// Generated from bike_rack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" (0 unused).
import sdf;

public struct SlimeBikeRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.3 + 0.012, 0.012, 0.3 + 0.012));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        Aabb b4 = b3.moved(float3(0.0, 0.55, 0.0));
        Aabb b5 = Aabb.around(float3(0.0, 0.0, 0.3), float3(0.0, 0.55, 0.3), 0.024);
        Aabb b6 = b5.mirrored(false, false, true);
        Aabb b7 = b4.join(b6);
        Aabb b8 = b7.grown(float3(0.8, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.012, 0.85, 0.012));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b11 = b10.moved(float3(0.0, 0.012, 0.0));
        Aabb b12 = b8.join(b11);
        return b12;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = repeatCentered(p, float3(0.8, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        float3 p1 = p0 - float3(0.0, 0.55, 0.0);
        Frame f2 = rotated(p1, float3(0.0, 0.0, 1.0), 90.0);
        R v3 = sdfTorus<R>(f2.p, 0.3, 0.012, 1u);
        R v4 = f2.apply(v3);
        R v5 = sdfPlane<R>(p1, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v6 = R.opIntersect(v4, v5);
        Frame f7 = mirrorAcross(p0, float3(0.0, 0.0, 1.0));
        R v8 = sdfCylinder<R>(f7.p, float3(0.0, 0.0, 0.3), float3(0.0, 0.55, 0.3), 0.024, 0.0, 1u);
        R v9 = f7.apply(v8);
        R v10 = R.opUnion(v6, v9);
        float3 p11 = p - float3(0.0, 0.012, 0.0);
        Frame f12 = rotated(p11, float3(0.0, 0.0, 1.0), 90.0);
        R v13 = sdfCylinder<R>(f12.p, 0.012, 0.85, 0.0, 1u);
        R v14 = f12.apply(v13);
        R v15 = R.opUnion(v10, v14);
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
