// Generated from lifebuoy.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "red" 3 "rope" (0 unused).
import sdf;

public struct SlimeLifebuoy : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.28 + 0.09, 0.09, 0.28 + 0.09));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.38 + 0.008, 0.008, 0.38 + 0.008));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.09 + 0.006, 0.006, 0.09 + 0.006));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = b4.moved(float3(0.28, 0.0, 0.0));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), 45.0));
        Aabb b7 = b6.aroundY();
        Aabb b8 = b1.join(b7);
        Aabb b9 = b0.join(b8);
        Aabb b10 = b9.moved(float3(0.0, 0.09, 0.0));
        return b10;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.09, 0.0);
        R v1 = sdfTorus<R>(p0, 0.28, 0.09, 2u);
        Frame f2 = repeatedPolar(p0, 4);
        Frame f3 = rotated(f2.p, float3(0.0, 1.0, 0.0), 45.0);
        float3 p4 = f3.p - float3(0.3, 0.0, 0.0);
        float v5 = sdfBox<float>(p4, float3(0.2, 0.15, 0.06), 0.0, 0u);
        float v6 = f3.apply(v5);
        float v7 = f2.apply(v6);
        R v8 = v7 < 0.0 ? v1.withSlot(1u) : v1;
        R v9 = sdfTorus<R>(p0, 0.38, 0.008, 3u);
        Frame f10 = repeatedPolar(p0, 4);
        Frame f11 = rotated(f10.p, float3(0.0, 1.0, 0.0), 45.0);
        float3 p12 = f11.p - float3(0.28, 0.0, 0.0);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), 90.0);
        Frame f14 = rotated(f13.p, float3(0.0, 1.0, 0.0), 90.0);
        R v15 = sdfTorus<R>(f14.p, 0.09, 0.006, 3u);
        R v16 = f14.apply(v15);
        R v17 = f13.apply(v16);
        R v18 = f11.apply(v17);
        R v19 = f10.apply(v18);
        R v20 = R.opUnion(v9, v19);
        R v21 = R.opUnion(v8, v20);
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
