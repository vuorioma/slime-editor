// Generated from game_controller.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "pad" 3 "green" 4 "red" 5 "blue" 6 "yellow" (0 unused).
import sdf;

public struct SlimeGameController : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.055, 0.03), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.0125), float3(b0.hi.xy, 0.0125));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = Aabb.around(float3(0.04, 0.0, 0.0), float3(0.06, -0.005, 0.05), 0.022);
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b2.join(b4);
        Aabb b6 = b5.grown(float3(0.015 * 0.25));
        Aabb b7 = b6.moved(float3(0.0, 0.02, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(float2(0.014), 0.0));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.003), float3(b8.hi.xy, 0.003));
        Aabb b10 = b9.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b11 = b10.moved(float3(-0.045, 0.034, -0.005));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.009, 0.006, 0.009));
        Aabb b13 = b12.moved(float3(0.022, 0.034, 0.022));
        Aabb b14 = b13.mirrored(true, false, false);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.011, 0.002, 0.011));
        Aabb b16 = b15.moved(float3(0.022, 0.042, 0.022));
        Aabb b17 = b16.mirrored(true, false, false);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.015, 0.006, 0.006));
        Aabb b19 = b18.moved(float3(0.045, 0.024, -0.032));
        Aabb b20 = b19.mirrored(true, false, false);
        Aabb b21 = b11.join(b14);
        Aabb b22 = b21.join(b17);
        Aabb b23 = b22.join(b20);
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.005, 0.003, 0.005));
        Aabb b25 = b24.moved(float3(0.045, 0.034, 0.007));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.005, 0.003, 0.005));
        Aabb b27 = b26.moved(float3(0.057, 0.034, -0.005));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.005, 0.003, 0.005));
        Aabb b29 = b28.moved(float3(0.033, 0.034, -0.005));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.005, 0.003, 0.005));
        Aabb b31 = b30.moved(float3(0.045, 0.034, -0.017));
        Aabb b32 = b7.join(b23);
        Aabb b33 = b32.join(b25);
        Aabb b34 = b33.join(b27);
        Aabb b35 = b34.join(b29);
        Aabb b36 = b35.join(b31);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.0125);
        R v3 = sdfSquircle<R>(e2.p, float2(0.055, 0.03), 4.0, 1u);
        R v4 = e2.apply(v3);
        R v5 = f1.apply(v4);
        Frame f6 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        R v7 = sdfCapsule<R>(f6.p, float3(0.04, 0.0, 0.0), float3(0.06, -0.005, 0.05), 0.022, 1u);
        R v8 = f6.apply(v7);
        R v9 = R.opSmoothUnion(v5, v8, 0.015);
        float3 p10 = p - float3(-0.045, 0.034, -0.005);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e12 = extruded(f11.p, 0.003);
        R v13 = sdfCross<R>(e12.p, float2(0.014, 0.004), 2u);
        R v14 = e12.apply(v13);
        R v15 = f11.apply(v14);
        Frame f16 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p17 = f16.p - float3(0.022, 0.034, 0.022);
        R v18 = sdfCylinder<R>(p17, 0.009, 0.006, 0.0, 2u);
        R v19 = f16.apply(v18);
        Frame f20 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p21 = f20.p - float3(0.022, 0.042, 0.022);
        R v22 = sdfCylinder<R>(p21, 0.011, 0.002, 0.0015, 2u);
        R v23 = f20.apply(v22);
        Frame f24 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p25 = f24.p - float3(0.045, 0.024, -0.032);
        R v26 = sdfBox<R>(p25, float3(0.015, 0.006, 0.006), 0.004, 2u);
        R v27 = f24.apply(v26);
        R v28 = R.opUnion(v15, v19);
        R v29 = R.opUnion(v28, v23);
        R v30 = R.opUnion(v29, v27);
        float3 p31 = p - float3(0.045, 0.034, 0.007);
        R v32 = sdfCylinder<R>(p31, 0.005, 0.003, 0.0015, 3u);
        float3 p33 = p - float3(0.057, 0.034, -0.005);
        R v34 = sdfCylinder<R>(p33, 0.005, 0.003, 0.0015, 4u);
        float3 p35 = p - float3(0.033, 0.034, -0.005);
        R v36 = sdfCylinder<R>(p35, 0.005, 0.003, 0.0015, 5u);
        float3 p37 = p - float3(0.045, 0.034, -0.017);
        R v38 = sdfCylinder<R>(p37, 0.005, 0.003, 0.0015, 6u);
        R v39 = R.opUnion(v9, v30);
        R v40 = R.opUnion(v39, v32);
        R v41 = R.opUnion(v40, v34);
        R v42 = R.opUnion(v41, v36);
        R v43 = R.opUnion(v42, v38);
        return v43;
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
