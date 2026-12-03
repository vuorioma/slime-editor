// Generated from fountain.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "marble" (0 unused).
import sdf;

public struct SealFountain : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(3.6, 0.075, 3.6));
        Aabb b1 = b0.moved(float3(0.0, 0.075, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(3.2, 0.35, 3.2));
        Aabb b3 = b2.moved(float3(0.0, 0.35, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(3.05 + 0.18, 0.18, 3.05 + 0.18));
        Aabb b5 = b4.moved(float3(0.0, 0.7, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.35, 0.93, 0.35));
        Aabb b7 = b6.moved(float3(0.0, 1.05, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.455, 0.06, 0.455));
        Aabb b9 = b8.moved(float3(0.0, 0.99, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.357 + 0.035, 0.035, 0.357 + 0.035));
        Aabb b11 = b10.moved(float3(0.0, 0.9, 0.0));
        Aabb b12 = b9.join(b11);
        Aabb b13 = b12.mirrored(false, true, false);
        Aabb b14 = b13.moved(float3(0.0, 1.05, 0.0));
        Aabb b15 = b7.join(b14);
        Aabb b16 = Aabb.centered(float3(0.0), float3(max(0.35, 1.3), 0.25, max(0.35, 1.3)));
        Aabb b17 = b16.moved(float3(0.0, 2.3, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(1.22 + 0.08, 0.08, 1.22 + 0.08));
        Aabb b19 = b18.moved(float3(0.0, 2.55, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.45, 0.425, 0.45));
        Aabb b21 = b20.moved(float3(0.0, 2.525, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.85, 0.1, 0.85));
        Aabb b23 = b22.moved(float3(0.0, 2.85, 0.0));
        Aabb b24 = b1.join(b3);
        Aabb b25 = b24.join(b5);
        Aabb b26 = b25.join(b15);
        Aabb b27 = b26.join(b17);
        Aabb b28 = b27.join(b19);
        Aabb b29 = b28.join(b21);
        Aabb b30 = b29.join(b23);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.075, 0.0);
        R v1 = sdfCylinder<R>(p0, 3.6, 0.075, 0.04, 1u);
        float3 p2 = p - float3(0.0, 0.35, 0.0);
        R v3 = sdfCylinder<R>(p2, 3.2, 0.35, 0.0, 1u);
        float3 p4 = p - float3(0.0, 0.85, 0.0);
        R v5 = sdfCylinder<R>(p4, 2.9, 0.5, 0.0, 1u);
        R v6 = R.opSubtract(v3, v5);
        float3 p7 = p - float3(0.0, 0.7, 0.0);
        R v8 = sdfTorus<R>(p7, 3.05, 0.18, 1u);
        float3 p9 = p - float3(0.0, 1.05, 0.0);
        R v10 = sdfCylinder<R>(p9, 0.35, 0.93, 0.0, 1u);
        Frame f11 = repeatedPolar(p9, 12);
        float3 p12 = f11.p - float3(0.427, 0.0, 0.0);
        R v13 = sdfCylinder<R>(p12, 0.042, 0.88, 0.0, 1u);
        R v14 = f11.apply(v13);
        R v15 = R.opSmoothSubtract(v10, v14, 0.01);
        float3 p16 = p - float3(0.0, 1.05, 0.0);
        Frame f17 = mirrorAcross(p16, float3(0.0, 1.0, 0.0));
        float3 p18 = f17.p - float3(0.0, 0.99, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.455, 0.06, 0.455), 0.015, 1u);
        float3 p20 = f17.p - float3(0.0, 0.9, 0.0);
        R v21 = sdfTorus<R>(p20, 0.357, 0.035, 1u);
        R v22 = R.opUnion(v19, v21);
        R v23 = f17.apply(v22);
        R v24 = R.opUnion(v15, v23);
        float3 p25 = p - float3(0.0, 2.3, 0.0);
        R v26 = sdfCone<R>(p25, 0.25, 0.35, 1.3, 1u);
        float3 p27 = p - float3(0.0, 2.6, 0.0);
        R v28 = sdfCylinder<R>(p27, 1.15, 0.25, 0.0, 1u);
        R v29 = R.opSubtract(v26, v28);
        float3 p30 = p - float3(0.0, 2.55, 0.0);
        R v31 = sdfTorus<R>(p30, 1.22, 0.08, 1u);
        float3 p32 = p - float3(0.0, 2.525, 0.0);
        R v33 = sdfCylinder<R>(p32, 0.45, 0.425, 0.0, 1u);
        float3 p34 = p - float3(0.0, 2.85, 0.0);
        R v35 = sdfCylinder<R>(p34, 0.85, 0.1, 0.04, 1u);
        R v36 = R.opUnion(v1, v6);
        R v37 = R.opUnion(v36, v8);
        R v38 = R.opUnion(v37, v24);
        R v39 = R.opUnion(v38, v29);
        R v40 = R.opUnion(v39, v31);
        R v41 = R.opUnion(v40, v33);
        R v42 = R.opUnion(v41, v35);
        return v42;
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
