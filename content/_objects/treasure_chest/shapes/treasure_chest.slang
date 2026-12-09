// Generated from treasure_chest.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "iron" 3 "dark" 4 "gold" (0 unused).
import sdf;

public struct SlimeTreasureChest : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.35, 0.17, 0.225));
        Aabb b1 = b0.moved(float3(0.0, 0.17, 0.0));
        Aabb b2 = Aabb.around(float3(-0.35, 0.0, 0.0), float3(0.35, 0.0, 0.0), 0.225);
        Aabb b3 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b4 = overlap(b2, b3);
        Aabb b5 = b4.moved(float3(0.0, 0.34, 0.0));
        Aabb b6 = b1.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.02, 0.1725, 0.23));
        Aabb b8 = b7.moved(float3(0.0, 0.17, 0.0));
        Aabb b9 = Aabb.around(float3(-0.02, 0.0, 0.0), float3(0.02, 0.0, 0.0), 0.23);
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b9, b10);
        Aabb b12 = b11.moved(float3(0.0, 0.34, 0.0));
        Aabb b13 = b8.join(b12);
        Aabb b14 = b13.grown(float3(0.5, 0.0, 0.0) * (float3(2.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.05, 0.06, 0.006));
        Aabb b16 = b15.moved(float3(0.0, 0.3, 0.228));
        Aabb b17 = b14.join(b16);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.006, 0.015, 0.002));
        Aabb b19 = b18.moved(float3(0.0, 0.29, 0.235));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.02, 0.002, 0.02));
        Aabb b21 = b20.turned(rotationAbout(float3(1.0, 0.0, 0.0), 30.0));
        Aabb b22 = b21.aroundY().grown(float3(0.004, 0.006, 0.004) + float3(0.05, 0.0, 0.05) * (float3(8.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b23 = b22.moved(float3(0.0, 0.36, 0.2));
        Aabb b24 = b6.join(b17);
        Aabb b25 = b24.join(b19);
        Aabb b26 = b25.join(b23);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.17, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.35, 0.17, 0.225), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.34, 0.0);
        R v3 = sdfCylinder<R>(p2, float3(-0.35, 0.0, 0.0), float3(0.35, 0.0, 0.0), 0.225, 0.01, 1u);
        R v4 = sdfPlane<R>(p2, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v5 = R.opIntersect(v3, v4);
        R v6 = R.opUnion(v1, v5);
        float3 p7 = repeatCentered(p, float3(0.5, 0.0, 0.0), float3(2.0, 1.0, 1.0));
        float3 p8 = p7 - float3(0.0, 0.17, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.02, 0.1725, 0.23), 0.005, 2u);
        float3 p10 = p7 - float3(0.0, 0.34, 0.0);
        R v11 = sdfCylinder<R>(p10, float3(-0.02, 0.0, 0.0), float3(0.02, 0.0, 0.0), 0.23, 0.0, 2u);
        R v12 = sdfPlane<R>(p10, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v13 = R.opIntersect(v11, v12);
        R v14 = R.opUnion(v9, v13);
        float3 p15 = p - float3(0.0, 0.3, 0.228);
        R v16 = sdfBox<R>(p15, float3(0.05, 0.06, 0.006), 0.006, 2u);
        R v17 = R.opUnion(v14, v16);
        float3 p18 = p - float3(0.0, 0.29, 0.235);
        R v19 = sdfBox<R>(p18, float3(0.006, 0.015, 0.002), 0.0, 3u);
        float3 p20 = p - float3(0.0, 0.36, 0.2);
        Frame f21 = scattered(p20, float3(0.05, 0.0, 0.05), float3(8.0, 1.0, 2.0), float3(0.004, 0.006, 0.004), 180.0, 0.0);
        Frame f22 = rotated(f21.p, float3(1.0, 0.0, 0.0), 30.0);
        R v23 = sdfCylinder<R>(f22.p, 0.02, 0.002, 0.0, 4u);
        R v24 = f22.apply(v23);
        R v25 = f21.apply(v24);
        R v26 = R.opUnion(v6, v17);
        R v27 = R.opUnion(v26, v19);
        R v28 = R.opUnion(v27, v25);
        return v28;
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
