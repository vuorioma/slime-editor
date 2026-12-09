// Generated from starfish.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "bump" (0 unused).
import sdf;

public struct SlimeStarfish : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.1), 0.0));
        Aabb b1 = b0.grown(float3(0.01));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.009), float3(b1.hi.xy, 0.009));
        Aabb b3 = b2.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 0.4, 1.0), b4.hi * float3(1.0, 0.4, 1.0)), max(b4.lo * float3(1.0, 0.4, 1.0), b4.hi * float3(1.0, 0.4, 1.0)));
        Aabb b6 = b3.join(b5);
        Aabb b7 = b6.grown(float3(0.02 * 0.25));
        Aabb b8 = b7.grown(float3(abs(0.0015)));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.005));
        Aabb b10 = b9.moved(float3(0.0, 0.012, 0.0));
        Aabb b11 = b10.grown(float3(0.022, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b13 = b12.aroundY();
        Aabb b14 = b8.join(b13);
        Aabb b15 = b14.moved(float3(0.0, 0.012, 0.0));
        return b15;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.009);
        R v3 = sdfStar<R>(e2.p, 0.1, 0.035, uint(5), 1u);
        R v4 = rounded(v3, 0.01);
        R v5 = e2.apply(v4);
        R v6 = f1.apply(v5);
        Frame f7 = scaledUneven(p0, float3(1.0, 0.4, 1.0));
        R v8 = sdfSphere<R>(f7.p, 0.04, 1u);
        R v9 = f7.apply(v8);
        R v10 = R.opSmoothUnion(v6, v9, 0.02);
        R v11 = withNoise3(v10, p0, 0.0015, 70.0, 1, noise3Factor(0.0015, 70.0, 1));
        Frame f12 = repeatedPolar(p0, 5);
        Frame f13 = rotated(f12.p, float3(0.0, 1.0, 0.0), 90.0);
        float3 p14 = repeatCentered(f13.p, float3(0.022, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        float3 p15 = p14 - float3(0.0, 0.012, 0.0);
        R v16 = sdfSphere<R>(p15, 0.005, 2u);
        R v17 = f13.apply(v16);
        R v18 = f12.apply(v17);
        R v19 = R.opUnion(v11, v18);
        return v19;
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
