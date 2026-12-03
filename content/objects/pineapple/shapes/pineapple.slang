// Generated from pineapple.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "skin" 2 "leaf" (0 unused).
import sdf;

public struct SealPineapple : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.065, 0.09, 0.065));
        Aabb b1 = b0.grown(float3(abs(0.003)));
        Aabb b2 = b1.moved(float3(0.0, 0.09, 0.0));
        Aabb b3 = Aabb(min(min(float3(0.0, 0.0, 0.0), float3(0.03, 0.05, 0.0)), float3(0.07, 0.09, 0.0)), max(max(float3(0.0, 0.0, 0.0), float3(0.03, 0.05, 0.0)), float3(0.07, 0.09, 0.0))).grown(float3(max(0.008, 0.0)));
        Aabb b4 = b3.aroundY();
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b6 = Aabb(min(min(float3(0.0, 0.0, 0.0), float3(0.03, 0.07, 0.0)), float3(0.05, 0.125, 0.0)), max(max(float3(0.0, 0.0, 0.0), float3(0.03, 0.07, 0.0)), float3(0.05, 0.125, 0.0))).grown(float3(max(0.008, 0.0)));
        Aabb b7 = b6.aroundY();
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b9 = Aabb(min(min(float3(0.0, 0.0, 0.0), float3(0.03, 0.09, 0.0)), float3(0.03, 0.16, 0.0)), max(max(float3(0.0, 0.0, 0.0), float3(0.03, 0.09, 0.0)), float3(0.03, 0.16, 0.0))).grown(float3(max(0.008, 0.0)));
        Aabb b10 = b9.aroundY();
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 40.0));
        Aabb b12 = b5.join(b8);
        Aabb b13 = b12.join(b11);
        Aabb b14 = b13.moved(float3(0.0, 0.17, 0.0));
        Aabb b15 = b2.join(b14);
        return b15;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.09, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.065, 0.09, 0.065), 1u);
        R v2 = displaced(v1, p0, 0.003, 70.0);
        float3 p3 = p - float3(0.0, 0.17, 0.0);
        Frame f4 = rotated(p3, float3(0.0, 1.0, 0.0), 0.0);
        Frame f5 = repeatedPolar(f4.p, 6);
        R v6 = sdfCurve<R>(f5.p, float3(0.0, 0.0, 0.0), float3(0.03, 0.05, 0.0), float3(0.07, 0.09, 0.0), 0.008, 0.0, 2u);
        R v7 = f5.apply(v6);
        R v8 = f4.apply(v7);
        Frame f9 = rotated(p3, float3(0.0, 1.0, 0.0), 20.0);
        Frame f10 = repeatedPolar(f9.p, 6);
        R v11 = sdfCurve<R>(f10.p, float3(0.0, 0.0, 0.0), float3(0.03, 0.07, 0.0), float3(0.05, 0.125, 0.0), 0.008, 0.0, 2u);
        R v12 = f10.apply(v11);
        R v13 = f9.apply(v12);
        Frame f14 = rotated(p3, float3(0.0, 1.0, 0.0), 40.0);
        Frame f15 = repeatedPolar(f14.p, 6);
        R v16 = sdfCurve<R>(f15.p, float3(0.0, 0.0, 0.0), float3(0.03, 0.09, 0.0), float3(0.03, 0.16, 0.0), 0.008, 0.0, 2u);
        R v17 = f15.apply(v16);
        R v18 = f14.apply(v17);
        R v19 = R.opUnion(v8, v13);
        R v20 = R.opUnion(v19, v18);
        R v21 = R.opUnion(v2, v20);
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
