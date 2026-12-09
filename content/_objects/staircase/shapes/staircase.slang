// Generated from staircase.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "rail" (0 unused).
import sdf;

public struct SlimeStaircase : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(0.0), float3(float2(0.25, 0.2) * 12.0, 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.5), float3(b0.hi.xy, 0.5));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 1.5));
        Aabb b4 = Aabb.around(float3(0.52, 0.05, 1.5), float3(0.52, 2.45, -1.5), length(float2(0.02, 0.11)));
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.05, 0.55, 0.05));
        Aabb b8 = b7.moved(float3(0.5, 0.55, 1.45));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b10 = b9.moved(float3(0.5, 1.12, 1.45));
        Aabb b11 = Aabb.around(float3(0.5, 1.05, 1.4), float3(0.5, 3.45, -1.6), length(float2(0.03, 0.025)));
        Aabb b12 = Aabb.around(float3(0.5, 0.2, 1.375), float3(0.5, 1.05, 1.375), 0.018);
        Aabb b13 = Aabb.around(float3(0.5, 0.4, 1.125), float3(0.5, 1.25, 1.125), 0.018);
        Aabb b14 = Aabb.around(float3(0.5, 0.6, 0.875), float3(0.5, 1.45, 0.875), 0.018);
        Aabb b15 = Aabb.around(float3(0.5, 0.8, 0.625), float3(0.5, 1.65, 0.625), 0.018);
        Aabb b16 = Aabb.around(float3(0.5, 1.0, 0.375), float3(0.5, 1.85, 0.375), 0.018);
        Aabb b17 = Aabb.around(float3(0.5, 1.2, 0.125), float3(0.5, 2.05, 0.125), 0.018);
        Aabb b18 = Aabb.around(float3(0.5, 1.4, -0.125), float3(0.5, 2.25, -0.125), 0.018);
        Aabb b19 = Aabb.around(float3(0.5, 1.6, -0.375), float3(0.5, 2.45, -0.375), 0.018);
        Aabb b20 = Aabb.around(float3(0.5, 1.8, -0.625), float3(0.5, 2.65, -0.625), 0.018);
        Aabb b21 = Aabb.around(float3(0.5, 2.0, -0.875), float3(0.5, 2.85, -0.875), 0.018);
        Aabb b22 = Aabb.around(float3(0.5, 2.2, -1.125), float3(0.5, 3.05, -1.125), 0.018);
        Aabb b23 = Aabb.around(float3(0.5, 2.4, -1.375), float3(0.5, 3.25, -1.375), 0.018);
        Aabb b24 = b8.join(b10);
        Aabb b25 = b24.join(b11);
        Aabb b26 = b25.join(b12);
        Aabb b27 = b26.join(b13);
        Aabb b28 = b27.join(b14);
        Aabb b29 = b28.join(b15);
        Aabb b30 = b29.join(b16);
        Aabb b31 = b30.join(b17);
        Aabb b32 = b31.join(b18);
        Aabb b33 = b32.join(b19);
        Aabb b34 = b33.join(b20);
        Aabb b35 = b34.join(b21);
        Aabb b36 = b35.join(b22);
        Aabb b37 = b36.join(b23);
        Aabb b38 = b6.join(b37);
        return b38;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0, 1.5);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.5);
        R v3 = sdfStairs<R>(e2.p, float2(0.25, 0.2), 12.0, 1u);
        R v4 = e2.apply(v3);
        R v5 = f1.apply(v4);
        Frame f6 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v7 = sdfBeam<R>(f6.p, float3(0.52, 0.05, 1.5), float3(0.52, 2.45, -1.5), float2(0.02, 0.11), 0.01, 1u);
        R v8 = f6.apply(v7);
        R v9 = R.opUnion(v5, v8);
        float3 p10 = p - float3(0.5, 0.55, 1.45);
        R v11 = sdfBox<R>(p10, float3(0.05, 0.55, 0.05), 0.01, 2u);
        float3 p12 = p - float3(0.5, 1.12, 1.45);
        R v13 = sdfSphere<R>(p12, 0.06, 2u);
        R v14 = sdfBeam<R>(p, float3(0.5, 1.05, 1.4), float3(0.5, 3.45, -1.6), float2(0.03, 0.025), 0.02, 2u);
        R v15 = sdfCylinder<R>(p, float3(0.5, 0.2, 1.375), float3(0.5, 1.05, 1.375), 0.018, 0.0, 2u);
        R v16 = sdfCylinder<R>(p, float3(0.5, 0.4, 1.125), float3(0.5, 1.25, 1.125), 0.018, 0.0, 2u);
        R v17 = sdfCylinder<R>(p, float3(0.5, 0.6, 0.875), float3(0.5, 1.45, 0.875), 0.018, 0.0, 2u);
        R v18 = sdfCylinder<R>(p, float3(0.5, 0.8, 0.625), float3(0.5, 1.65, 0.625), 0.018, 0.0, 2u);
        R v19 = sdfCylinder<R>(p, float3(0.5, 1.0, 0.375), float3(0.5, 1.85, 0.375), 0.018, 0.0, 2u);
        R v20 = sdfCylinder<R>(p, float3(0.5, 1.2, 0.125), float3(0.5, 2.05, 0.125), 0.018, 0.0, 2u);
        R v21 = sdfCylinder<R>(p, float3(0.5, 1.4, -0.125), float3(0.5, 2.25, -0.125), 0.018, 0.0, 2u);
        R v22 = sdfCylinder<R>(p, float3(0.5, 1.6, -0.375), float3(0.5, 2.45, -0.375), 0.018, 0.0, 2u);
        R v23 = sdfCylinder<R>(p, float3(0.5, 1.8, -0.625), float3(0.5, 2.65, -0.625), 0.018, 0.0, 2u);
        R v24 = sdfCylinder<R>(p, float3(0.5, 2.0, -0.875), float3(0.5, 2.85, -0.875), 0.018, 0.0, 2u);
        R v25 = sdfCylinder<R>(p, float3(0.5, 2.2, -1.125), float3(0.5, 3.05, -1.125), 0.018, 0.0, 2u);
        R v26 = sdfCylinder<R>(p, float3(0.5, 2.4, -1.375), float3(0.5, 3.25, -1.375), 0.018, 0.0, 2u);
        R v27 = R.opUnion(v11, v13);
        R v28 = R.opUnion(v27, v14);
        R v29 = R.opUnion(v28, v15);
        R v30 = R.opUnion(v29, v16);
        R v31 = R.opUnion(v30, v17);
        R v32 = R.opUnion(v31, v18);
        R v33 = R.opUnion(v32, v19);
        R v34 = R.opUnion(v33, v20);
        R v35 = R.opUnion(v34, v21);
        R v36 = R.opUnion(v35, v22);
        R v37 = R.opUnion(v36, v23);
        R v38 = R.opUnion(v37, v24);
        R v39 = R.opUnion(v38, v25);
        R v40 = R.opUnion(v39, v26);
        R v41 = R.opUnion(v9, v40);
        return v41;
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
