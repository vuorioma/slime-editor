// Generated from phone_booth.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "glass" 3 "sign" 4 "phone" (0 unused).
import sdf;

public struct SlimePhoneBooth : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.5, 0.05, 0.5));
        Aabb b1 = b0.moved(float3(0.0, 0.05, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.03, 1.1, 0.03));
        Aabb b3 = b2.moved(float3(0.47, 1.2, 0.47));
        Aabb b4 = b3.mirrored(false, false, true);
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.52, 0.06, 0.52));
        Aabb b7 = b6.moved(float3(0.0, 2.33, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.47, 1.1, 0.02));
        Aabb b9 = b8.moved(float3(0.0, 1.2, -0.48));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.015, 0.015, 0.47));
        Aabb b11 = b10.grown(float3(0.0, 0.5, 0.0) * (float3(1.0, 4.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.moved(float3(0.48, 1.2, 0.0));
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = b1.join(b5);
        Aabb b15 = b14.join(b7);
        Aabb b16 = b15.join(b9);
        Aabb b17 = b16.join(b13);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.005, 1.0, 0.45));
        Aabb b19 = b18.moved(float3(0.48, 1.2, 0.0));
        Aabb b20 = b19.mirrored(true, false, false);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.4, 0.07, 0.01));
        Aabb b22 = b21.moved(float3(0.0, 2.18, 0.47));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.11, 0.17, 0.04));
        Aabb b24 = b23.moved(float3(0.0, 1.4, -0.43));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.25, 0.015, 0.1));
        Aabb b26 = b25.moved(float3(0.0, 1.15, -0.38));
        Aabb b27 = Aabb.around(float3(0.0, -0.08, 0.0), float3(0.0, 0.08, 0.0), 0.016);
        Aabb b28 = b27.moved(float3(-0.08, 1.42, -0.38));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.008 + 0.0015, 0.01, 0.008 + 0.0015));
        Aabb b30 = b29.moved(float3(-0.08, 1.2, -0.4));
        Aabb b31 = b24.join(b26);
        Aabb b32 = b31.join(b28);
        Aabb b33 = b32.join(b30);
        Aabb b34 = b17.join(b20);
        Aabb b35 = b34.join(b22);
        Aabb b36 = b35.join(b33);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.5, 0.05, 0.5), 0.01, 1u);
        Frame f2 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f3 = mirrorAcross(f2.p, float3(0.0, 0.0, 1.0));
        float3 p4 = f3.p - float3(0.47, 1.2, 0.47);
        R v5 = sdfBox<R>(p4, float3(0.03, 1.1, 0.03), 0.0, 1u);
        R v6 = f3.apply(v5);
        R v7 = f2.apply(v6);
        float3 p8 = p - float3(0.0, 2.33, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.52, 0.06, 0.52), 0.02, 1u);
        float3 p10 = p - float3(0.0, 1.2, -0.48);
        R v11 = sdfBox<R>(p10, float3(0.47, 1.1, 0.02), 0.0, 1u);
        Frame f12 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p13 = f12.p - float3(0.48, 1.2, 0.0);
        float3 p14 = repeatCentered(p13, float3(0.0, 0.5, 0.0), float3(1.0, 4.0, 1.0));
        R v15 = sdfBox<R>(p14, float3(0.015, 0.015, 0.47), 0.0, 1u);
        R v16 = f12.apply(v15);
        R v17 = R.opUnion(v1, v7);
        R v18 = R.opUnion(v17, v9);
        R v19 = R.opUnion(v18, v11);
        R v20 = R.opUnion(v19, v16);
        Frame f21 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p22 = f21.p - float3(0.48, 1.2, 0.0);
        R v23 = sdfBox<R>(p22, float3(0.005, 1.0, 0.45), 0.0, 2u);
        R v24 = f21.apply(v23);
        float3 p25 = p - float3(0.0, 2.18, 0.47);
        R v26 = sdfBox<R>(p25, float3(0.4, 0.07, 0.01), 0.0, 3u);
        float3 p27 = p - float3(0.0, 1.4, -0.43);
        R v28 = sdfBox<R>(p27, float3(0.11, 0.17, 0.04), 0.02, 4u);
        float3 p29 = p - float3(0.0, 1.15, -0.38);
        R v30 = sdfBox<R>(p29, float3(0.25, 0.015, 0.1), 0.006, 4u);
        float3 p31 = p - float3(-0.08, 1.42, -0.38);
        R v32 = sdfCapsule<R>(p31, float3(0.0, -0.08, 0.0), float3(0.0, 0.08, 0.0), 0.016, 4u);
        float3 p33 = p - float3(-0.08, 1.2, -0.4);
        R v34 = sdfHelix<R>(p33, 0.008, 0.25, 0.01, 0.0015, 4u);
        R v35 = R.opUnion(v28, v30);
        R v36 = R.opUnion(v35, v32);
        R v37 = R.opUnion(v36, v34);
        R v38 = R.opUnion(v20, v24);
        R v39 = R.opUnion(v38, v26);
        R v40 = R.opUnion(v39, v37);
        return v40;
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
