// Generated from yoga_mat.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "mat" 2 "strap" (0 unused).
import sdf;

public struct SlimeYogaMat : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.6, 0.002, 0.3));
        Aabb b1 = b0.moved(float3(-0.3, 0.002, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.06), 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(float2(0.045), 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(float2(0.03), 0.0));
        Aabb b5 = b2.join(b3);
        Aabb b6 = b5.join(b4);
        Aabb b7 = b6.grown(float3(0.001));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.3), float3(b7.hi.xy, 0.3));
        Aabb b9 = b8.moved(float3(0.36, 0.065, 0.0));
        Aabb b10 = b1.join(b9);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.064 + 0.002, 0.002, 0.064 + 0.002));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b13 = b12.moved(float3(0.36, 0.065, 0.18));
        Aabb b14 = b10.join(b13);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.3, 0.002, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.6, 0.002, 0.3), 0.0015, 1u);
        float3 p2 = p - float3(0.36, 0.065, 0.0);
        Extrusion e3 = extruded(p2, 0.3);
        R v4 = sdfCircle<R>(e3.p, 0.06, 1u);
        R v5 = sdfCircle<R>(e3.p, 0.045, 1u);
        R v6 = sdfCircle<R>(e3.p, 0.03, 1u);
        R v7 = R.opUnion(v4, v5);
        R v8 = R.opUnion(v7, v6);
        R v9 = onion(v8, 0.001);
        R v10 = e3.apply(v9);
        R v11 = R.opUnion(v1, v10);
        float3 p12 = p - float3(0.36, 0.065, 0.18);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), 90.0);
        R v14 = sdfTorus<R>(f13.p, 0.064, 0.002, 2u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v11, v15);
        return v16;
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
