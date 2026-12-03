// Generated from coat_hanger.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wire" (0 unused).
import sdf;

public struct SealCoatHanger : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.13, 0.0), float3(0.0, 0.16, 0.0), 0.0018);
        Aabb b1 = b0.join(Aabb.around(float3(0.0, 0.16, 0.0), float3(0.015, 0.175, 0.0), 0.0018));
        Aabb b2 = b1.join(Aabb.around(float3(0.015, 0.175, 0.0), float3(0.03, 0.16, 0.0), 0.0018));
        Aabb b3 = b2.join(Aabb.around(float3(0.03, 0.16, 0.0), float3(0.028, 0.14, 0.0), 0.0018));
        Aabb b4 = b3.join(Aabb.around(float3(0.028, 0.14, 0.0), float3(0.0, 0.12, 0.0), 0.0018));
        Aabb b5 = b4.join(Aabb.around(float3(0.0, 0.12, 0.0), float3(0.005, 0.105, 0.0), 0.0018));
        Aabb b6 = b5.join(Aabb.around(float3(0.005, 0.105, 0.0), float3(0.21, -0.02, 0.0), 0.0018));
        Aabb b7 = b6.join(Aabb.around(float3(0.21, -0.02, 0.0), float3(0.2, -0.04, 0.0), 0.0018));
        Aabb b8 = b7.join(Aabb.around(float3(0.2, -0.04, 0.0), float3(-0.2, -0.04, 0.0), 0.0018));
        Aabb b9 = b8.join(Aabb.around(float3(-0.2, -0.04, 0.0), float3(-0.21, -0.02, 0.0), 0.0018));
        Aabb b10 = b9.join(Aabb.around(float3(-0.21, -0.02, 0.0), float3(-0.005, 0.105, 0.0), 0.0018));
        Aabb b11 = b10.join(Aabb.around(float3(-0.005, 0.105, 0.0), float3(0.005, 0.1, 0.0), 0.0018));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b13 = b12.moved(float3(0.0, 0.0018, 0.0));
        return b13;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0018, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        R v2 = sdfCapsule<R>(f1.p, float3(0.0, 0.13, 0.0), float3(0.0, 0.16, 0.0), 0.0018, 1u);
        R v3 = sdfCapsule<R>(f1.p, float3(0.0, 0.16, 0.0), float3(0.015, 0.175, 0.0), 0.0018, 1u);
        R v4 = sdfCapsule<R>(f1.p, float3(0.015, 0.175, 0.0), float3(0.03, 0.16, 0.0), 0.0018, 1u);
        R v5 = sdfCapsule<R>(f1.p, float3(0.03, 0.16, 0.0), float3(0.028, 0.14, 0.0), 0.0018, 1u);
        R v6 = sdfCapsule<R>(f1.p, float3(0.028, 0.14, 0.0), float3(0.0, 0.12, 0.0), 0.0018, 1u);
        R v7 = sdfCapsule<R>(f1.p, float3(0.0, 0.12, 0.0), float3(0.005, 0.105, 0.0), 0.0018, 1u);
        R v8 = sdfCapsule<R>(f1.p, float3(0.005, 0.105, 0.0), float3(0.21, -0.02, 0.0), 0.0018, 1u);
        R v9 = sdfCapsule<R>(f1.p, float3(0.21, -0.02, 0.0), float3(0.2, -0.04, 0.0), 0.0018, 1u);
        R v10 = sdfCapsule<R>(f1.p, float3(0.2, -0.04, 0.0), float3(-0.2, -0.04, 0.0), 0.0018, 1u);
        R v11 = sdfCapsule<R>(f1.p, float3(-0.2, -0.04, 0.0), float3(-0.21, -0.02, 0.0), 0.0018, 1u);
        R v12 = sdfCapsule<R>(f1.p, float3(-0.21, -0.02, 0.0), float3(-0.005, 0.105, 0.0), 0.0018, 1u);
        R v13 = sdfCapsule<R>(f1.p, float3(-0.005, 0.105, 0.0), float3(0.005, 0.1, 0.0), 0.0018, 1u);
        R v14 = R.opUnion(v2, v3);
        R v15 = R.opUnion(v14, v4);
        R v16 = R.opUnion(v15, v5);
        R v17 = R.opUnion(v16, v6);
        R v18 = R.opUnion(v17, v7);
        R v19 = R.opUnion(v18, v8);
        R v20 = R.opUnion(v19, v9);
        R v21 = R.opUnion(v20, v10);
        R v22 = R.opUnion(v21, v11);
        R v23 = R.opUnion(v22, v12);
        R v24 = R.opUnion(v23, v13);
        R v25 = f1.apply(v24);
        return v25;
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
