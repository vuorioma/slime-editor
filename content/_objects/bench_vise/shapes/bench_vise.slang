// Generated from bench_vise.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "steel" (0 unused).
import sdf;

public struct SlimeBenchVise : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.07, 0.015, 0.07));
        Aabb b1 = b0.moved(float3(0.0, 0.015, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.06, 0.06, 0.055));
        Aabb b3 = b2.moved(float3(0.02, 0.09, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.04, 0.01, 0.04));
        Aabb b5 = b4.moved(float3(-0.04, 0.15, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.025, 0.05, 0.055));
        Aabb b7 = b6.moved(float3(0.16, 0.11, 0.0));
        Aabb b8 = Aabb.around(float3(0.08, 0.075, 0.0), float3(0.16, 0.075, 0.0), length(float2(0.025, 0.02)));
        Aabb b9 = b1.join(b3);
        Aabb b10 = b9.join(b5);
        Aabb b11 = b10.join(b7);
        Aabb b12 = b11.join(b8);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.004, 0.02, 0.055));
        Aabb b14 = b13.moved(float3(0.086, 0.14, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.004, 0.02, 0.055));
        Aabb b16 = b15.moved(float3(0.132, 0.14, 0.0));
        Aabb b17 = Aabb.around(float3(0.12, 0.09, 0.0), float3(0.24, 0.09, 0.0), 0.008);
        Aabb b18 = Aabb.around(float3(0.24, 0.09, -0.09), float3(0.24, 0.09, 0.09), 0.006);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.01));
        Aabb b20 = b19.moved(float3(0.24, 0.09, 0.09));
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b14.join(b16);
        Aabb b23 = b22.join(b17);
        Aabb b24 = b23.join(b18);
        Aabb b25 = b24.join(b21);
        Aabb b26 = b12.join(b25);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.07, 0.015, 0.006, 1u);
        float3 p2 = p - float3(0.02, 0.09, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.06, 0.06, 0.055), 0.012, 1u);
        float3 p4 = p - float3(-0.04, 0.15, 0.0);
        R v5 = sdfBox<R>(p4, float3(0.04, 0.01, 0.04), 0.004, 1u);
        float3 p6 = p - float3(0.16, 0.11, 0.0);
        R v7 = sdfBox<R>(p6, float3(0.025, 0.05, 0.055), 0.01, 1u);
        R v8 = sdfBeam<R>(p, float3(0.08, 0.075, 0.0), float3(0.16, 0.075, 0.0), float2(0.025, 0.02), 0.006, 1u);
        R v9 = R.opUnion(v1, v3);
        R v10 = R.opUnion(v9, v5);
        R v11 = R.opUnion(v10, v7);
        R v12 = R.opUnion(v11, v8);
        float3 p13 = p - float3(0.086, 0.14, 0.0);
        R v14 = sdfBox<R>(p13, float3(0.004, 0.02, 0.055), 0.0, 2u);
        float3 p15 = p - float3(0.132, 0.14, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.004, 0.02, 0.055), 0.0, 2u);
        R v17 = sdfCylinder<R>(p, float3(0.12, 0.09, 0.0), float3(0.24, 0.09, 0.0), 0.008, 0.0, 2u);
        R v18 = sdfCylinder<R>(p, float3(0.24, 0.09, -0.09), float3(0.24, 0.09, 0.09), 0.006, 0.003, 2u);
        Frame f19 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p20 = f19.p - float3(0.24, 0.09, 0.09);
        R v21 = sdfSphere<R>(p20, 0.01, 2u);
        R v22 = f19.apply(v21);
        R v23 = R.opUnion(v14, v16);
        R v24 = R.opUnion(v23, v17);
        R v25 = R.opUnion(v24, v18);
        R v26 = R.opUnion(v25, v22);
        R v27 = R.opUnion(v12, v26);
        return v27;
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
