// Generated from shopping_cart.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wire" 2 "steel" 3 "rubber" 4 "red" (0 unused).
import sdf;

public struct SlimeShoppingCart : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.45, 0.225, 0.275));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.003, 0.225, 0.003));
        Aabb b2 = b1.moved(float3(0.0, 0.0, 0.27));
        Aabb b3 = b2.mirrored(false, false, true);
        Aabb b4 = b3.grown(float3(0.06, 0.0, 0.0) * (float3(15.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.45, 0.003, 0.003));
        Aabb b6 = b5.moved(float3(0.0, 0.0, 0.27));
        Aabb b7 = b6.mirrored(false, false, true);
        Aabb b8 = b7.grown(float3(0.0, 0.075, 0.0) * (float3(1.0, 6.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.003, 0.003, 0.275));
        Aabb b10 = b9.grown(float3(0.06, 0.0, 0.0) * (float3(15.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b11 = b10.moved(float3(0.0, -0.22, 0.0));
        Aabb b12 = b0.join(b4);
        Aabb b13 = b12.join(b8);
        Aabb b14 = b13.join(b11);
        Aabb b15 = Aabb(float3(b14.lo.x * max(0.85, 1.0), b14.lo.y, b14.lo.z * max(0.85, 1.0)), float3(b14.hi.x * max(0.85, 1.0), b14.hi.y, b14.hi.z * max(0.85, 1.0)));
        Aabb b16 = b15.moved(float3(0.0, 0.75, 0.0));
        Aabb b17 = Aabb.around(float3(-0.42, 0.12, 0.2), float3(0.42, 0.12, 0.18), 0.014);
        Aabb b18 = Aabb.around(float3(-0.42, 0.12, 0.2), float3(-0.47, 0.95, 0.25), 0.014);
        Aabb b19 = Aabb.around(float3(0.4, 0.12, 0.18), float3(0.38, 0.52, 0.22), 0.014);
        Aabb b20 = b17.join(b18);
        Aabb b21 = b20.join(b19);
        Aabb b22 = b21.mirrored(false, false, true);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.05, 0.015, 0.05));
        Aabb b24 = b23.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b25 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.07, 0.0), length(float2(0.02, 0.02)));
        Aabb b26 = b24.join(b25);
        Aabb b27 = b26.moved(float3(0.4, 0.06, 0.19));
        Aabb b28 = b27.mirrored(true, false, false);
        Aabb b29 = b28.mirrored(false, false, true);
        Aabb b30 = Aabb.around(float3(-0.47, 0.97, -0.27), float3(-0.47, 0.97, 0.27), 0.022);
        Aabb b31 = b16.join(b22);
        Aabb b32 = b31.join(b29);
        Aabb b33 = b32.join(b30);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.75, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.45, 0.225, 0.275));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.003, 0.225, 0.003));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 0.27));
        Aabb b4 = b3.mirrored(false, false, true);
        Aabb b5 = b4.grown(float3(0.06, 0.0, 0.0) * (float3(15.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.45, 0.003, 0.003));
        Aabb b7 = b6.moved(float3(0.0, 0.0, 0.27));
        Aabb b8 = b7.mirrored(false, false, true);
        Aabb b9 = b8.grown(float3(0.0, 0.075, 0.0) * (float3(1.0, 6.0, 1.0) - 1.0) * 0.5);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.003, 0.003, 0.275));
        Aabb b11 = b10.grown(float3(0.06, 0.0, 0.0) * (float3(15.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.moved(float3(0.0, -0.22, 0.0));
        Aabb b13 = b1.join(b5);
        Aabb b14 = b13.join(b9);
        Aabb b15 = b14.join(b12);
        Frame f16 = tapered(p0, 0.85, 1.0, 0.225, no_diff(taperFactor(0.85, 1.0, 0.225, length(max(abs(b15.lo.xz), abs(b15.hi.xz))))));
        R v17 = sdfBoxFrame<R>(f16.p, float3(0.45, 0.225, 0.275), 0.006, 1u);
        float3 p18 = repeatCentered(f16.p, float3(0.06, 0.0, 0.0), float3(15.0, 1.0, 1.0));
        Frame f19 = mirrorAcross(p18, float3(0.0, 0.0, 1.0));
        float3 p20 = f19.p - float3(0.0, 0.0, 0.27);
        R v21 = sdfBox<R>(p20, float3(0.003, 0.225, 0.003), 0.0, 1u);
        R v22 = f19.apply(v21);
        float3 p23 = repeatCentered(f16.p, float3(0.0, 0.075, 0.0), float3(1.0, 6.0, 1.0));
        Frame f24 = mirrorAcross(p23, float3(0.0, 0.0, 1.0));
        float3 p25 = f24.p - float3(0.0, 0.0, 0.27);
        R v26 = sdfBox<R>(p25, float3(0.45, 0.003, 0.003), 0.0, 1u);
        R v27 = f24.apply(v26);
        float3 p28 = f16.p - float3(0.0, -0.22, 0.0);
        float3 p29 = repeatCentered(p28, float3(0.06, 0.0, 0.0), float3(15.0, 1.0, 1.0));
        R v30 = sdfBox<R>(p29, float3(0.003, 0.003, 0.275), 0.0, 1u);
        R v31 = R.opUnion(v17, v22);
        R v32 = R.opUnion(v31, v27);
        R v33 = R.opUnion(v32, v30);
        R v34 = f16.apply(v33);
        Frame f35 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v36 = sdfCylinder<R>(f35.p, float3(-0.42, 0.12, 0.2), float3(0.42, 0.12, 0.18), 0.014, 0.0, 2u);
        R v37 = sdfCylinder<R>(f35.p, float3(-0.42, 0.12, 0.2), float3(-0.47, 0.95, 0.25), 0.014, 0.0, 2u);
        R v38 = sdfCylinder<R>(f35.p, float3(0.4, 0.12, 0.18), float3(0.38, 0.52, 0.22), 0.014, 0.0, 2u);
        R v39 = R.opUnion(v36, v37);
        R v40 = R.opUnion(v39, v38);
        R v41 = f35.apply(v40);
        Frame f42 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f43 = mirrorAcross(f42.p, float3(0.0, 0.0, 1.0));
        float3 p44 = f43.p - float3(0.4, 0.06, 0.19);
        Frame f45 = rotated(p44, float3(1.0, 0.0, 0.0), 90.0);
        R v46 = sdfCylinder<R>(f45.p, 0.05, 0.015, 0.01, 3u);
        R v47 = f45.apply(v46);
        R v48 = sdfBeam<R>(p44, float3(0.0, 0.0, 0.0), float3(0.0, 0.07, 0.0), float2(0.02, 0.02), 0.0, 3u);
        R v49 = R.opUnion(v47, v48);
        R v50 = f43.apply(v49);
        R v51 = f42.apply(v50);
        R v52 = sdfCylinder<R>(p, float3(-0.47, 0.97, -0.27), float3(-0.47, 0.97, 0.27), 0.022, 0.01, 4u);
        R v53 = R.opUnion(v34, v41);
        R v54 = R.opUnion(v53, v51);
        R v55 = R.opUnion(v54, v52);
        return v55;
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
