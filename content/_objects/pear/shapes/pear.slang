// Generated from pear.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "pear" 2 "stem" 3 "leaf" (0 unused).
import sdf;

public struct SlimePear : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-0.04, -0.04, 0.0), float3(0.04, 1.7320508 * (0.04 - 0.02) + 0.02, 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.04, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b5 = b4.moved(float3(0.0, 0.09, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = b6.grown(float3(0.02 * 0.25));
        Aabb b8 = Aabb.around(float3(0.0, 0.105, 0.0), float3(0.006, 0.135, 0.0), 0.0025);
        Aabb b9 = Aabb.centered(float3(0.0), float3(float2(0.008, 0.02), 0.0));
        Aabb b10 = Aabb(float3(b9.lo.xy, -0.00075), float3(b9.hi.xy, 0.00075));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), -55.0));
        Aabb b12 = b11.moved(float3(0.018, 0.125, 0.0));
        Aabb b13 = b7.join(b8);
        Aabb b14 = b13.join(b12);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        Frame f1 = revolved(p0, 0.0);
        R v2 = sdfEgg<R>(f1.p, 0.04, 0.02, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.09, 0.0);
        R v5 = sdfSphere<R>(p4, 0.022, 1u);
        R v6 = R.opSmoothUnion(v3, v5, 0.02);
        R v7 = sdfCapsule<R>(p, float3(0.0, 0.105, 0.0), float3(0.006, 0.135, 0.0), 0.0025, 2u);
        float3 p8 = p - float3(0.018, 0.125, 0.0);
        Frame f9 = rotated(p8, float3(0.0, 0.0, 1.0), -55.0);
        Extrusion e10 = extruded(f9.p, 0.00075);
        R v11 = sdfLens<R>(e10.p, 0.008, 0.02, 3u);
        R v12 = e10.apply(v11);
        R v13 = f9.apply(v12);
        R v14 = R.opUnion(v6, v7);
        R v15 = R.opUnion(v14, v13);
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
