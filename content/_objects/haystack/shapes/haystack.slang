// Generated from haystack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "straw" 2 "wood" 3 "steel" (0 unused).
import sdf;

public struct SlimeHaystack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.25, 0.5, 1.25));
        Aabb b1 = b0.moved(float3(0.0, 0.5, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1.15));
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 1.1, 1.0), b2.hi * float3(1.0, 1.1, 1.0)), max(b2.lo * float3(1.0, 1.1, 1.0), b2.hi * float3(1.0, 1.1, 1.0)));
        Aabb b4 = b3.moved(float3(0.0, 1.1, 0.0));
        Aabb b5 = b1.join(b4);
        Aabb b6 = b5.grown(float3(0.3 * 0.25));
        Aabb b7 = b6.grown(float3(abs(0.06)));
        Aabb b8 = Aabb.around(float3(0.6, 0.05, 1.4), float3(0.75, 1.55, 0.75), 0.018);
        Aabb b9 = Aabb.centered(float3(0.0), float3(max(0.007, 0.001), 0.15, max(0.007, 0.001)));
        Aabb b10 = b9.grown(float3(0.04, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), -25.0));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b13 = b12.moved(float3(0.77, 1.58, 0.74));
        Aabb b14 = b7.join(b8);
        Aabb b15 = b14.join(b13);
        return b15;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.5, 0.0);
        R v1 = sdfCylinder<R>(p0, 1.25, 0.5, 0.3, 1u);
        float3 p2 = p - float3(0.0, 1.1, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.0, 1.1, 1.0));
        R v4 = sdfSphere<R>(f3.p, 1.15, 1u);
        R v5 = f3.apply(v4);
        R v6 = R.opSmoothUnion(v1, v5, 0.3);
        R v7 = withNoise3(v6, p, 0.06, 6.0, 3, noise3Factor(0.06, 6.0, 3));
        R v8 = sdfCylinder<R>(p, float3(0.6, 0.05, 1.4), float3(0.75, 1.55, 0.75), 0.018, 0.0, 2u);
        float3 p9 = p - float3(0.77, 1.58, 0.74);
        Frame f10 = rotated(p9, float3(0.0, 1.0, 0.0), 30.0);
        Frame f11 = rotated(f10.p, float3(1.0, 0.0, 0.0), -25.0);
        float3 p12 = repeatCentered(f11.p, float3(0.04, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v13 = sdfCone<R>(p12, 0.15, 0.007, 0.001, 3u);
        R v14 = f11.apply(v13);
        R v15 = f10.apply(v14);
        R v16 = R.opUnion(v7, v8);
        R v17 = R.opUnion(v16, v15);
        return v17;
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
