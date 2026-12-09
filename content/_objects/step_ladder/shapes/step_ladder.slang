// Generated from step_ladder.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "aluminium" 2 "rubber" (0 unused).
import sdf;

public struct SlimeStepLadder : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.23, 0.0, 0.3), float3(0.21, 1.18, 0.02), 0.02);
        Aabb b1 = Aabb.around(float3(0.23, 0.0, -0.32), float3(0.21, 1.15, -0.02), 0.016);
        Aabb b2 = Aabb.around(float3(0.22, 0.5, 0.18), float3(0.22, 0.5, -0.18), 0.006);
        Aabb b3 = b0.join(b1);
        Aabb b4 = b3.join(b2);
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.21, 0.0125, 0.05));
        Aabb b7 = b6.moved(float3(0.0, 0.24, 0.24312));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.21, 0.0125, 0.05));
        Aabb b9 = b8.moved(float3(0.0, 0.48, 0.18624));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.21, 0.0125, 0.05));
        Aabb b11 = b10.moved(float3(0.0, 0.72, 0.12936));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.21, 0.0125, 0.05));
        Aabb b13 = b12.moved(float3(0.0, 0.96, 0.07248));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.24, 0.015, 0.1));
        Aabb b15 = b14.moved(float3(0.0, 1.2, 0.0));
        Aabb b16 = b5.join(b7);
        Aabb b17 = b16.join(b9);
        Aabb b18 = b17.join(b11);
        Aabb b19 = b18.join(b13);
        Aabb b20 = b19.join(b15);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.025, 0.02, 0.03));
        Aabb b22 = b21.moved(float3(0.23, 0.02, 0.3));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.025, 0.02, 0.03));
        Aabb b24 = b23.moved(float3(0.23, 0.02, -0.32));
        Aabb b25 = b22.join(b24);
        Aabb b26 = b25.mirrored(true, false, false);
        Aabb b27 = b20.join(b26);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfCylinder<R>(f0.p, float3(0.23, 0.0, 0.3), float3(0.21, 1.18, 0.02), 0.02, 0.0, 1u);
        R v2 = sdfCylinder<R>(f0.p, float3(0.23, 0.0, -0.32), float3(0.21, 1.15, -0.02), 0.016, 0.0, 1u);
        R v3 = sdfCylinder<R>(f0.p, float3(0.22, 0.5, 0.18), float3(0.22, 0.5, -0.18), 0.006, 0.0, 1u);
        R v4 = R.opUnion(v1, v2);
        R v5 = R.opUnion(v4, v3);
        R v6 = f0.apply(v5);
        float3 p7 = p - float3(0.0, 0.24, 0.24312);
        R v8 = sdfBox<R>(p7, float3(0.21, 0.0125, 0.05), 0.004, 1u);
        float3 p9 = p - float3(0.0, 0.48, 0.18624);
        R v10 = sdfBox<R>(p9, float3(0.21, 0.0125, 0.05), 0.004, 1u);
        float3 p11 = p - float3(0.0, 0.72, 0.12936);
        R v12 = sdfBox<R>(p11, float3(0.21, 0.0125, 0.05), 0.004, 1u);
        float3 p13 = p - float3(0.0, 0.96, 0.07248);
        R v14 = sdfBox<R>(p13, float3(0.21, 0.0125, 0.05), 0.004, 1u);
        float3 p15 = p - float3(0.0, 1.2, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.24, 0.015, 0.1), 0.008, 1u);
        R v17 = R.opUnion(v6, v8);
        R v18 = R.opUnion(v17, v10);
        R v19 = R.opUnion(v18, v12);
        R v20 = R.opUnion(v19, v14);
        R v21 = R.opUnion(v20, v16);
        Frame f22 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p23 = f22.p - float3(0.23, 0.02, 0.3);
        R v24 = sdfBox<R>(p23, float3(0.025, 0.02, 0.03), 0.008, 2u);
        float3 p25 = f22.p - float3(0.23, 0.02, -0.32);
        R v26 = sdfBox<R>(p25, float3(0.025, 0.02, 0.03), 0.008, 2u);
        R v27 = R.opUnion(v24, v26);
        R v28 = f22.apply(v27);
        R v29 = R.opUnion(v21, v28);
        return v29;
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
