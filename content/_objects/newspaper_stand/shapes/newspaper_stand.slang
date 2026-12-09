// Generated from newspaper_stand.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "steel" 3 "window" 4 "paper" (0 unused).
import sdf;

public struct SlimeNewspaperStand : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15, 0.15, 0.15));
        Aabb b1 = b0.moved(float3(0.0, 0.15, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.25, 0.35, 0.225));
        Aabb b3 = b2.moved(float3(0.0, 0.65, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.26, 0.03, 0.25));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b6 = b5.moved(float3(0.0, 1.03, -0.02));
        Aabb b7 = b1.join(b3);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.225, 0.03, 0.2));
        Aabb b10 = b9.moved(float3(0.0, 0.33, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.012, 0.1, 0.012));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b13 = b12.moved(float3(0.0, 0.6, 0.228));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.04, 0.06, 0.01));
        Aabb b15 = b14.moved(float3(0.17, 0.9, 0.23));
        Aabb b16 = b10.join(b13);
        Aabb b17 = b16.join(b15);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.2, 0.11, 0.002));
        Aabb b19 = b18.moved(float3(0.0, 0.75, 0.226));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.15, 0.09, 0.001));
        Aabb b21 = b20.moved(float3(0.0, 0.75, 0.229));
        Aabb b22 = b8.join(b17);
        Aabb b23 = b22.join(b19);
        Aabb b24 = b23.join(b21);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.15, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.15, 0.15, 0.15), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.65, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.25, 0.35, 0.225), 0.015, 1u);
        float3 p4 = p - float3(0.0, 1.03, -0.02);
        Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), -12.0);
        R v6 = sdfBox<R>(f5.p, float3(0.26, 0.03, 0.25), 0.015, 1u);
        R v7 = f5.apply(v6);
        R v8 = R.opUnion(v1, v3);
        R v9 = R.opUnion(v8, v7);
        float3 p10 = p - float3(0.0, 0.33, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.225, 0.03, 0.2), 0.01, 2u);
        float3 p12 = p - float3(0.0, 0.6, 0.228);
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), 90.0);
        R v14 = sdfCylinder<R>(f13.p, 0.012, 0.1, 0.004, 2u);
        R v15 = f13.apply(v14);
        float3 p16 = p - float3(0.17, 0.9, 0.23);
        R v17 = sdfBox<R>(p16, float3(0.04, 0.06, 0.01), 0.006, 2u);
        R v18 = R.opUnion(v11, v15);
        R v19 = R.opUnion(v18, v17);
        float3 p20 = p - float3(0.0, 0.75, 0.226);
        R v21 = sdfBox<R>(p20, float3(0.2, 0.11, 0.002), 0.0, 3u);
        float3 p22 = p - float3(0.0, 0.75, 0.229);
        R v23 = sdfBox<R>(p22, float3(0.15, 0.09, 0.001), 0.0, 4u);
        R v24 = R.opUnion(v9, v19);
        R v25 = R.opUnion(v24, v21);
        R v26 = R.opUnion(v25, v23);
        return v26;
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
