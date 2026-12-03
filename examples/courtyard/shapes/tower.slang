// Generated from tower.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "roof" (0 unused).
import sdf;

public struct SealTower : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(5.0, 10.0, 5.0));
        Aabb b1 = b0.moved(float3(0.0, 10.0, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(5.6, 0.6, 5.6));
        Aabb b3 = b2.moved(float3(0.0, 20.6, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.45, 0.6, 0.55));
        Aabb b5 = b4.moved(float3(5.15, 21.8, 0.0));
        Aabb b6 = b5.aroundY();
        Aabb b7 = b1.join(b3);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb.centered(float3(0.0), float3(max(4.8, 0.0), 5.0, max(4.8, 0.0)));
        Aabb b10 = b9.moved(float3(0.0, 26.2, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.06, 2.0, 0.06));
        Aabb b12 = b11.moved(float3(0.0, 32.7, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.12));
        Aabb b14 = b13.moved(float3(0.0, 34.75, 0.0));
        Aabb b15 = b12.join(b14);
        Aabb b16 = b8.join(b10);
        Aabb b17 = b16.join(b15);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 10.0, 0.0);
        R v1 = sdfCylinder<R>(p0, 5.0, 10.0, 0.0, 1u);
        Frame f2 = repeatedPolar(p, 6);
        float3 p3 = f2.p - float3(5.0, 11.0, 0.0);
        float3 p4 = repeatCentered(p3, float3(0.0, 6.0, 0.0), float3(1.0, 2.0, 1.0));
        R v5 = sdfBox<R>(p4, float3(0.6, 0.8, 0.15), 0.0, 1u);
        R v6 = f2.apply(v5);
        R v7 = R.opSubtract(v1, v6);
        float3 p8 = p - float3(0.0, 20.6, 0.0);
        R v9 = sdfCylinder<R>(p8, 5.6, 0.6, 0.0, 1u);
        Frame f10 = repeatedPolar(p, 16);
        float3 p11 = f10.p - float3(5.15, 21.8, 0.0);
        R v12 = sdfBox<R>(p11, float3(0.45, 0.6, 0.55), 0.0, 1u);
        R v13 = f10.apply(v12);
        R v14 = R.opUnion(v7, v9);
        R v15 = R.opUnion(v14, v13);
        float3 p16 = p - float3(0.0, 26.2, 0.0);
        R v17 = sdfCone<R>(p16, 5.0, 4.8, 0.0, 2u);
        float3 p18 = p - float3(0.0, 32.7, 0.0);
        R v19 = sdfCylinder<R>(p18, 0.06, 2.0, 0.0, 1u);
        float3 p20 = p - float3(0.0, 34.75, 0.0);
        R v21 = sdfSphere<R>(p20, 0.12, 1u);
        R v22 = R.opUnion(v19, v21);
        R v23 = R.opUnion(v15, v17);
        R v24 = R.opUnion(v23, v22);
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
