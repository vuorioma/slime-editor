// Generated from strawberry.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "seed" 2 "berry" 3 "leaf" (0 unused).
import sdf;

public struct SlimeStrawberry : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-0.018, -0.018, 0.0), float3(0.018, 1.7320508 * (0.018 - 0.006) + 0.006, 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b4 = b3.moved(float3(0.0, 0.012, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.016), 0.0));
        Aabb b6 = b5.grown(float3(0.0015));
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.001), float3(b6.hi.xy, 0.001));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(0.0, 0.03, 0.0));
        Aabb b10 = Aabb.around(float3(0.0, 0.03, 0.0), float3(0.0, 0.042, 0.0), 0.0015);
        Aabb b11 = b9.join(b10);
        Aabb b12 = b4.join(b11);
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b14 = b13.moved(float3(0.0, 0.017, 0.0));
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.017, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        float3 p2 = f1.p - float3(0.0, 0.012, 0.0);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 180.0);
        Frame f4 = revolved(f3.p, 0.0);
        R v5 = sdfEgg<R>(f4.p, 0.018, 0.006, 2u);
        R v6 = f4.apply(v5);
        R v7 = f3.apply(v6);
        float3 p8 = repeatCentered(f1.p, float3(0.0, 0.008, 0.0), float3(1.0, 4.0, 1.0));
        Frame f9 = repeatedPolar(p8, 9);
        float3 p10 = f9.p - float3(0.016, 0.0, 0.0);
        float v11 = sdfSphere<float>(p10, 0.0018, 0u);
        float v12 = f9.apply(v11);
        R v13 = v12 < 0.0 ? v7.withSlot(1u) : v7;
        float3 p14 = f1.p - float3(0.0, 0.03, 0.0);
        Frame f15 = rotated(p14, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e16 = extruded(f15.p, 0.001);
        R v17 = sdfStar<R>(e16.p, 0.016, 0.005, uint(6), 3u);
        R v18 = rounded(v17, 0.0015);
        R v19 = e16.apply(v18);
        R v20 = f15.apply(v19);
        R v21 = sdfCylinder<R>(f1.p, float3(0.0, 0.03, 0.0), float3(0.0, 0.042, 0.0), 0.0015, 0.0, 3u);
        R v22 = R.opUnion(v20, v21);
        R v23 = R.opUnion(v13, v22);
        R v24 = f1.apply(v23);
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
