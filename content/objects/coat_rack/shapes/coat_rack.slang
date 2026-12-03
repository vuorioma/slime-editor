// Generated from coat_rack.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "felt" 3 "scarf" (0 unused).
import sdf;

public struct SealCoatRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 1.78, 0.0), 0.022);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b2 = b1.moved(float3(0.0, 1.8, 0.0));
        Aabb b3 = Aabb(min(min(float3(0.0, 0.22, 0.0), float3(0.18, 0.15, 0.0)), float3(0.3, 0.02, 0.0)), max(max(float3(0.0, 0.22, 0.0), float3(0.18, 0.15, 0.0)), float3(0.3, 0.02, 0.0))).grown(float3(max(0.016, 0.014)));
        Aabb b4 = b3.aroundY();
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.16 + 0.008, 0.008, 0.16 + 0.008));
        Aabb b6 = b5.moved(float3(0.0, 0.6, 0.0));
        Aabb b7 = Aabb.around(float3(0.02, 0.6, 0.0), float3(0.16, 0.6, 0.0), 0.008);
        Aabb b8 = b7.aroundY();
        Aabb b9 = Aabb.around(float3(0.0, 1.6, 0.0), float3(0.14, 1.68, 0.0), 0.008);
        Aabb b10 = b9.join(Aabb.around(float3(0.14, 1.68, 0.0), float3(0.18, 1.62, 0.0), 0.008));
        Aabb b11 = b10.join(Aabb.around(float3(0.18, 1.62, 0.0), float3(0.15, 1.56, 0.0), 0.008));
        Aabb b12 = b11.aroundY();
        Aabb b13 = Aabb.around(float3(0.0, 1.45, 0.0), float3(0.1, 1.5, 0.0), 0.007);
        Aabb b14 = b13.join(Aabb.around(float3(0.1, 1.5, 0.0), float3(0.13, 1.46, 0.0), 0.007));
        Aabb b15 = b14.aroundY();
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), 22.5));
        Aabb b17 = b0.join(b2);
        Aabb b18 = b17.join(b4);
        Aabb b19 = b18.join(b6);
        Aabb b20 = b19.join(b8);
        Aabb b21 = b20.join(b12);
        Aabb b22 = b21.join(b16);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.12, 0.006, 0.12));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.075, 0.055, 0.075));
        Aabb b25 = b24.moved(float3(0.0, 0.06, 0.0));
        Aabb b26 = b23.join(b25);
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), -20.0));
        Aabb b28 = b27.moved(float3(0.17, 1.64, 0.0));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.025, 0.015, 0.1));
        Aabb b30 = b29.grown(float3(abs(0.004)));
        Aabb b31 = b30.moved(float3(0.16, 1.6, 0.0));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.01, 0.3, 0.035));
        Aabb b33 = b32.grown(float3(abs(0.004)));
        Aabb b34 = b33.moved(float3(0.17, 1.3, 0.05));
        Aabb b35 = b34.mirrored(false, false, true);
        Aabb b36 = b31.join(b35);
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        Aabb b38 = b22.join(b28);
        Aabb b39 = b38.join(b37);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(0.0, 0.1, 0.0), float3(0.0, 1.78, 0.0), 0.022, 0.01, 1u);
        float3 p1 = p - float3(0.0, 1.8, 0.0);
        R v2 = sdfSphere<R>(p1, 0.035, 1u);
        Frame f3 = repeatedPolar(p, 4);
        R v4 = sdfCurve<R>(f3.p, float3(0.0, 0.22, 0.0), float3(0.18, 0.15, 0.0), float3(0.3, 0.02, 0.0), 0.016, 0.014, 1u);
        R v5 = f3.apply(v4);
        float3 p6 = p - float3(0.0, 0.6, 0.0);
        R v7 = sdfTorus<R>(p6, 0.16, 0.008, 1u);
        Frame f8 = repeatedPolar(p, 4);
        R v9 = sdfCylinder<R>(f8.p, float3(0.02, 0.6, 0.0), float3(0.16, 0.6, 0.0), 0.008, 0.0, 1u);
        R v10 = f8.apply(v9);
        Frame f11 = repeatedPolar(p, 8);
        R v12 = sdfCapsule<R>(f11.p, float3(0.0, 1.6, 0.0), float3(0.14, 1.68, 0.0), 0.008, 1u);
        R v13 = sdfCapsule<R>(f11.p, float3(0.14, 1.68, 0.0), float3(0.18, 1.62, 0.0), 0.008, 1u);
        R v14 = sdfCapsule<R>(f11.p, float3(0.18, 1.62, 0.0), float3(0.15, 1.56, 0.0), 0.008, 1u);
        R v15 = R.opUnion(v12, v13);
        R v16 = R.opUnion(v15, v14);
        R v17 = f11.apply(v16);
        Frame f18 = rotated(p, float3(0.0, 1.0, 0.0), 22.5);
        Frame f19 = repeatedPolar(f18.p, 4);
        R v20 = sdfCapsule<R>(f19.p, float3(0.0, 1.45, 0.0), float3(0.1, 1.5, 0.0), 0.007, 1u);
        R v21 = sdfCapsule<R>(f19.p, float3(0.1, 1.5, 0.0), float3(0.13, 1.46, 0.0), 0.007, 1u);
        R v22 = R.opUnion(v20, v21);
        R v23 = f19.apply(v22);
        R v24 = f18.apply(v23);
        R v25 = R.opUnion(v0, v2);
        R v26 = R.opUnion(v25, v5);
        R v27 = R.opUnion(v26, v7);
        R v28 = R.opUnion(v27, v10);
        R v29 = R.opUnion(v28, v17);
        R v30 = R.opUnion(v29, v24);
        float3 p31 = p - float3(0.17, 1.64, 0.0);
        Frame f32 = rotated(p31, float3(0.0, 0.0, 1.0), -20.0);
        R v33 = sdfCylinder<R>(f32.p, 0.12, 0.006, 0.004, 2u);
        float3 p34 = f32.p - float3(0.0, 0.06, 0.0);
        R v35 = sdfCylinder<R>(p34, 0.075, 0.055, 0.02, 2u);
        R v36 = R.opUnion(v33, v35);
        R v37 = f32.apply(v36);
        Frame f38 = rotated(p, float3(0.0, 1.0, 0.0), -90.0);
        float3 p39 = f38.p - float3(0.16, 1.6, 0.0);
        R v40 = sdfBox<R>(p39, float3(0.025, 0.015, 0.1), 0.012, 3u);
        R v41 = withNoise3(v40, p39, 0.004, 25.0, 1, noise3Factor(0.004, 25.0, 1));
        Frame f42 = mirrorAcross(f38.p, float3(0.0, 0.0, 1.0));
        float3 p43 = f42.p - float3(0.17, 1.3, 0.05);
        R v44 = sdfBox<R>(p43, float3(0.01, 0.3, 0.035), 0.008, 3u);
        R v45 = withNoise3(v44, p43, 0.004, 25.0, 1, noise3Factor(0.004, 25.0, 1));
        R v46 = f42.apply(v45);
        R v47 = R.opUnion(v41, v46);
        R v48 = f38.apply(v47);
        R v49 = R.opUnion(v30, v37);
        R v50 = R.opUnion(v49, v48);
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
