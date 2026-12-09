// Generated from tomato.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "tomato" 2 "leaf" (0 unused).
import sdf;

public struct SlimeTomato : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.045, 0.037, 0.045));
        Aabb b1 = b0.moved(float3(0.0, 0.037, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.024), 0.0));
        Aabb b3 = b2.grown(float3(0.002));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.0015), float3(b3.hi.xy, 0.0015));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = b5.moved(float3(0.0, 0.0725, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.0035, 0.006, 0.0035));
        Aabb b8 = b7.moved(float3(0.0, 0.078, 0.0));
        Aabb b9 = b6.join(b8);
        Aabb b10 = b1.join(b9);
        return b10;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.037, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.045, 0.037, 0.045), 1u);
        float3 p2 = p - float3(0.0, 0.0725, 0.0);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e4 = extruded(f3.p, 0.0015);
        R v5 = sdfStar<R>(e4.p, 0.024, 0.007, uint(5), 2u);
        R v6 = rounded(v5, 0.002);
        R v7 = e4.apply(v6);
        R v8 = f3.apply(v7);
        float3 p9 = p - float3(0.0, 0.078, 0.0);
        R v10 = sdfCylinder<R>(p9, 0.0035, 0.006, 0.001, 2u);
        R v11 = R.opUnion(v8, v10);
        R v12 = R.opUnion(v1, v11);
        return v12;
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
