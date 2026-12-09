// Generated from guitar.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "dark" 3 "ivory" 4 "metal" (0 unused).
import sdf;

public struct SlimeGuitar : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.19), 0.0));
        Aabb b1 = b0.moved(float3(float2(0.0, -0.12), 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.145), 0.0));
        Aabb b3 = b2.moved(float3(float2(0.0, 0.13), 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.grown(float3(0.06 * 0.25));
        Aabb b6 = Aabb(float3(b5.lo.xy, -0.05), float3(b5.hi.xy, 0.05));
        Aabb b7 = Aabb.around(float3(0.0, 0.0, -0.002), float3(0.0, 0.0, -0.01), 0.043);
        Aabb b8 = b7.moved(float3(0.0, 0.06, 0.05));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.07, 0.01, 0.004));
        Aabb b10 = b9.moved(float3(0.0, -0.17, 0.052));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.025, 0.21, 0.015));
        Aabb b12 = b11.moved(float3(0.0, 0.45, 0.035));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.0375, 0.085, 0.009));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b15 = b14.moved(float3(0.0, 0.69, 0.035));
        Aabb b16 = b8.join(b10);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.join(b15);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.052 + 0.004, 0.004, 0.052 + 0.004));
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.06, 0.0505));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.027, 0.002, 0.004));
        Aabb b23 = b22.moved(float3(0.0, 0.24, 0.05));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.025, 0.001, 0.0015));
        Aabb b25 = b24.grown(float3(0.0, 0.035, 0.0) * (float3(1.0, 10.0, 1.0) - 1.0) * 0.5);
        Aabb b26 = b25.moved(float3(0.0, 0.45, 0.051));
        Aabb b27 = b21.join(b23);
        Aabb b28 = b27.join(b26);
        Aabb b29 = Aabb.centered(float3(0.0), float3(4e-04, 0.4, 4e-04));
        Aabb b30 = b29.grown(float3(0.009, 0.0, 0.0) * (float3(6.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b31 = b30.moved(float3(0.0, 0.22, 0.057));
        Aabb b32 = Aabb.around(float3(0.035, 0.0, 0.0), float3(0.055, 0.0, 0.0), 0.006);
        Aabb b33 = b32.grown(float3(0.0, 0.045, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b34 = b33.mirrored(true, false, false);
        Aabb b35 = b34.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b36 = b35.moved(float3(0.0, 0.69, 0.035));
        Aabb b37 = b31.join(b36);
        Aabb b38 = b6.join(b18);
        Aabb b39 = b38.join(b28);
        Aabb b40 = b39.join(b37);
        Aabb b41 = b40.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b42 = b41.moved(float3(0.0, 0.05, 0.2));
        return b42;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.2);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e2 = extruded(f1.p, 0.05);
        float3 p3 = e2.p - float3(float2(0.0, -0.12), 0.0);
        R v4 = sdfCircle<R>(p3, 0.19, 1u);
        float3 p5 = e2.p - float3(float2(0.0, 0.13), 0.0);
        R v6 = sdfCircle<R>(p5, 0.145, 1u);
        R v7 = R.opSmoothUnion(v4, v6, 0.06);
        R v8 = e2.apply(v7);
        float3 p9 = f1.p - float3(0.0, 0.06, 0.05);
        R v10 = sdfCylinder<R>(p9, float3(0.0, 0.0, -0.02), float3(0.0, 0.0, 0.02), 0.043, 0.0, 1u);
        R v11 = R.opSubtract(v8, v10);
        float3 p12 = f1.p - float3(0.0, 0.06, 0.05);
        R v13 = sdfCylinder<R>(p12, float3(0.0, 0.0, -0.002), float3(0.0, 0.0, -0.01), 0.043, 0.0, 2u);
        float3 p14 = f1.p - float3(0.0, -0.17, 0.052);
        R v15 = sdfBox<R>(p14, float3(0.07, 0.01, 0.004), 0.003, 2u);
        float3 p16 = f1.p - float3(0.0, 0.45, 0.035);
        R v17 = sdfBox<R>(p16, float3(0.025, 0.21, 0.015), 0.008, 2u);
        float3 p18 = f1.p - float3(0.0, 0.69, 0.035);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), -12.0);
        R v20 = sdfBox<R>(f19.p, float3(0.0375, 0.085, 0.009), 0.008, 2u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v13, v15);
        R v23 = R.opUnion(v22, v17);
        R v24 = R.opUnion(v23, v21);
        float3 p25 = f1.p - float3(0.0, 0.06, 0.0505);
        Frame f26 = rotated(p25, float3(1.0, 0.0, 0.0), 90.0);
        R v27 = sdfTorus<R>(f26.p, 0.052, 0.004, 3u);
        R v28 = f26.apply(v27);
        float3 p29 = f1.p - float3(0.0, 0.24, 0.05);
        R v30 = sdfBox<R>(p29, float3(0.027, 0.002, 0.004), 0.0, 3u);
        float3 p31 = f1.p - float3(0.0, 0.45, 0.051);
        float3 p32 = repeatCentered(p31, float3(0.0, 0.035, 0.0), float3(1.0, 10.0, 1.0));
        R v33 = sdfBox<R>(p32, float3(0.025, 0.001, 0.0015), 0.0, 3u);
        R v34 = R.opUnion(v28, v30);
        R v35 = R.opUnion(v34, v33);
        float3 p36 = f1.p - float3(0.0, 0.22, 0.057);
        float3 p37 = repeatCentered(p36, float3(0.009, 0.0, 0.0), float3(6.0, 1.0, 1.0));
        R v38 = sdfBox<R>(p37, float3(4e-04, 0.4, 4e-04), 0.0, 4u);
        float3 p39 = f1.p - float3(0.0, 0.69, 0.035);
        Frame f40 = rotated(p39, float3(1.0, 0.0, 0.0), -12.0);
        Frame f41 = mirrorAcross(f40.p, float3(1.0, 0.0, 0.0));
        float3 p42 = repeatCentered(f41.p, float3(0.0, 0.045, 0.0), float3(1.0, 3.0, 1.0));
        R v43 = sdfCylinder<R>(p42, float3(0.035, 0.0, 0.0), float3(0.055, 0.0, 0.0), 0.006, 0.0, 4u);
        R v44 = f41.apply(v43);
        R v45 = f40.apply(v44);
        R v46 = R.opUnion(v38, v45);
        R v47 = R.opUnion(v11, v24);
        R v48 = R.opUnion(v47, v35);
        R v49 = R.opUnion(v48, v46);
        R v50 = f1.apply(v49);
        return v50;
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
