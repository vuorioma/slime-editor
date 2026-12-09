// Generated from bread_loaf.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "flour" 3 "crust" (0 unused).
import sdf;

public struct SlimeBreadLoaf : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.18, 0.01, 0.1));
        Aabb b1 = b0.moved(float3(0.0, 0.01, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.075));
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.85, 1.0), b2.hi * float3(1.0, 0.85, 1.0)), max(b2.lo * float3(1.0, 0.85, 1.0), b2.hi * float3(1.0, 0.85, 1.0)));
        Aabb b4 = b3.grown(float3(0.035, 0.0, 0.0));
        Aabb b5 = b4.grown(float3(abs(0.003)));
        Aabb b6 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b7 = overlap(b5, b6);
        Aabb b8 = b7.moved(float3(0.0, 0.02, 0.0));
        Aabb b9 = b1.join(b8);
        return b9;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.01, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.18, 0.01, 0.1), 0.006, 1u);
        float3 p2 = p - float3(0.0, 0.02, 0.0);
        float3 p3 = elongated(p2, float3(0.035, 0.0, 0.0));
        Frame f4 = scaledUneven(p3, float3(1.0, 0.85, 1.0));
        R v5 = sdfSphere<R>(f4.p, 0.075, 3u);
        R v6 = f4.apply(v5);
        R v7 = withNoise3(v6, p2, 0.003, 30.0, 2, noise3Factor(0.003, 30.0, 2));
        R v8 = sdfPlane<R>(p2, float3(0.0, -1.0, 0.0), 0.0, 3u);
        R v9 = R.opIntersect(v7, v8);
        float3 p10 = p - float3(0.0, 0.09, 0.0);
        float3 p11 = repeatCentered(p10, float3(0.055, 0.0, 0.0), float3(4.0, 1.0, 1.0));
        Frame f12 = rotated(p11, float3(0.0, 1.0, 0.0), 35.0);
        R v13 = sdfBox<R>(f12.p, float3(0.006, 0.015, 0.065), 0.004, 3u);
        R v14 = f12.apply(v13);
        R v15 = R.opSubtract(v9, v14);
        float3 p16 = p - float3(0.0, 0.14, 0.0);
        Frame f17 = scaledUneven(p16, float3(1.0, 0.5, 1.0));
        float v18 = sdfSphere<float>(f17.p, 0.1, 0u);
        float v19 = f17.apply(v18);
        R v20 = v19 < 0.0 ? v15.withSlot(2u) : v15;
        R v21 = R.opUnion(v1, v20);
        return v21;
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
