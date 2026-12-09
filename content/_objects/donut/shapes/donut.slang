// Generated from donut.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "dough" 2 "icing" 3 "red" 4 "blue" (0 unused).
import sdf;

public struct SlimeDonut : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.032 + 0.017, 0.017, 0.032 + 0.017));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.032 + 0.0185, 0.0185, 0.032 + 0.0185));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b4 = b3.grown(float3(abs(0.002)));
        Aabb b5 = overlap(b1, b2);
        Aabb b6 = overlap(b5, b4);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.0012, max(0.003, 0.0012), 0.0012));
        Aabb b8 = b7.aroundY().grown(float3(0.003, 0.0, 0.003) + float3(0.014, 0.0, 0.014) * (float3(7.0, 1.0, 7.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 0.017, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.0012, max(0.003, 0.0012), 0.0012));
        Aabb b11 = b10.aroundY().grown(float3(0.003, 0.0, 0.003) + float3(0.014, 0.0, 0.014) * (float3(7.0, 1.0, 7.0) - 1.0) * 0.5);
        Aabb b12 = b11.moved(float3(0.007, 0.017, 0.007));
        Aabb b13 = b9.join(b12);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.032 + 0.019, 0.019, 0.032 + 0.019));
        Aabb b15 = b14.grown(float3(0.002));
        Aabb b16 = overlap(b13, b15);
        Aabb b17 = b0.join(b6);
        Aabb b18 = b17.join(b16);
        Aabb b19 = b18.moved(float3(0.0, 0.017, 0.0));
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.017, 0.0);
        R v1 = sdfTorus<R>(p0, 0.032, 0.017, 1u);
        R v2 = sdfTorus<R>(p0, 0.032, 0.0185, 2u);
        R v3 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v4 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.004, 2u);
        R v5 = displaced(v4, p0, 0.002, 90.0);
        R v6 = R.opIntersect(v2, v3);
        R v7 = R.opIntersect(v6, v5);
        float3 p8 = p0 - float3(0.0, 0.017, 0.0);
        Frame f9 = scattered(p8, float3(0.014, 0.0, 0.014), float3(7.0, 1.0, 7.0), float3(0.003, 0.0, 0.003), 90.0, 0.0);
        R v10 = sdfCapsule<R>(f9.p, 0.0012, max(0.003 - 0.0012, 0.0), 3u);
        R v11 = f9.apply(v10);
        float3 p12 = p0 - float3(0.007, 0.017, 0.007);
        Frame f13 = scattered(p12, float3(0.014, 0.0, 0.014), float3(7.0, 1.0, 7.0), float3(0.003, 0.0, 0.003), 90.0, 5.0);
        R v14 = sdfCapsule<R>(f13.p, 0.0012, max(0.003 - 0.0012, 0.0), 4u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v11, v15);
        R v17 = sdfTorus<R>(p0, 0.032, 0.019, 2u);
        R v18 = onion(v17, 0.002);
        R v19 = R.opIntersect(v16, v18);
        R v20 = R.opUnion(v1, v7);
        R v21 = R.opUnion(v20, v19);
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
