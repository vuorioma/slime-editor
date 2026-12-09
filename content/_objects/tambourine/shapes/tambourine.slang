// Generated from tambourine.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "skin" 3 "brass" (0 unused).
import sdf;

public struct SlimeTambourine : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.12 + 0.006, 0.025, 0.12 + 0.006));
        Aabb b1 = b0.moved(float3(0.0, 0.025, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.126, 0.001, 0.126));
        Aabb b3 = b2.moved(float3(0.0, 0.0505, 0.0));
        Aabb b4 = Aabb.around(float3(0.0, -0.012, 0.0), float3(0.0, 0.012, 0.0), 0.002);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.018, 0.001, 0.018));
        Aabb b6 = b5.moved(float3(0.0, 0.005, 0.0));
        Aabb b7 = b6.mirrored(false, true, false);
        Aabb b8 = b4.join(b7);
        Aabb b9 = b8.moved(float3(0.12, 0.025, 0.0));
        Aabb b10 = b9.aroundY();
        Aabb b11 = b1.join(b3);
        Aabb b12 = b11.join(b10);
        return b12;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.0);
        R v1 = sdfTube<R>(p0, 0.12, 0.006, 0.025, 1u);
        Frame f2 = repeatedPolar(p, 5);
        float3 p3 = f2.p - float3(0.12, 0.025, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.02, 0.011, 0.025), 0.0, 1u);
        R v5 = f2.apply(v4);
        R v6 = R.opSubtract(v1, v5);
        float3 p7 = p - float3(0.0, 0.0505, 0.0);
        R v8 = sdfCylinder<R>(p7, 0.126, 0.001, 0.0, 2u);
        Frame f9 = repeatedPolar(p, 5);
        float3 p10 = f9.p - float3(0.12, 0.025, 0.0);
        R v11 = sdfCylinder<R>(p10, float3(0.0, -0.012, 0.0), float3(0.0, 0.012, 0.0), 0.002, 0.0, 3u);
        Frame f12 = mirrorAcross(p10, float3(0.0, 1.0, 0.0));
        float3 p13 = f12.p - float3(0.0, 0.005, 0.0);
        R v14 = sdfCylinder<R>(p13, 0.018, 0.001, 8e-04, 3u);
        R v15 = f12.apply(v14);
        R v16 = R.opUnion(v11, v15);
        R v17 = f9.apply(v16);
        R v18 = R.opUnion(v6, v8);
        R v19 = R.opUnion(v18, v17);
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
