// Generated from crib.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "mattress" 3 "blanket" (0 unused).
import sdf;

public struct SlimeCrib : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.025, 0.5, 0.025));
        Aabb b1 = b0.moved(float3(0.63, 0.5, 0.33));
        Aabb b2 = b1.mirrored(true, false, false);
        Aabb b3 = b2.mirrored(false, false, true);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b5 = b4.moved(float3(0.63, 1.02, 0.33));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = b6.mirrored(false, false, true);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.61, 0.02, 0.02));
        Aabb b9 = b8.moved(float3(0.0, 0.92, 0.33));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.61, 0.02, 0.02));
        Aabb b11 = b10.moved(float3(0.0, 0.28, 0.33));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.012, 0.31, 0.012));
        Aabb b13 = b12.grown(float3(0.08, 0.0, 0.0) * (float3(15.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b14 = b13.moved(float3(0.0, 0.6, 0.33));
        Aabb b15 = b9.join(b11);
        Aabb b16 = b15.join(b14);
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.31));
        Aabb b19 = b18.moved(float3(0.63, 0.92, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.31));
        Aabb b21 = b20.moved(float3(0.63, 0.28, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.012, 0.31, 0.012));
        Aabb b23 = b22.grown(float3(0.0, 0.0, 0.08) * (float3(1.0, 1.0, 7.0) - 1.0) * 0.5);
        Aabb b24 = b23.moved(float3(0.63, 0.6, 0.0));
        Aabb b25 = b19.join(b21);
        Aabb b26 = b25.join(b24);
        Aabb b27 = b26.mirrored(true, false, false);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.61, 0.015, 0.31));
        Aabb b29 = b28.moved(float3(0.0, 0.3, 0.0));
        Aabb b30 = b3.join(b7);
        Aabb b31 = b30.join(b17);
        Aabb b32 = b31.join(b27);
        Aabb b33 = b32.join(b29);
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.6, 0.06, 0.3));
        Aabb b35 = b34.moved(float3(0.0, 0.37, 0.0));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.175, 0.025, 0.275));
        Aabb b37 = b36.moved(float3(-0.35, 0.45, 0.0));
        Aabb b38 = b33.join(b35);
        Aabb b39 = b38.join(b37);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f1 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p2 = f1.p - float3(0.63, 0.5, 0.33);
        R v3 = sdfBox<R>(p2, float3(0.025, 0.5, 0.025), 0.008, 1u);
        R v4 = f1.apply(v3);
        R v5 = f0.apply(v4);
        Frame f6 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f7 = mirrorAcross(f6.p, float3(0.0, 0.0, 1.0));
        float3 p8 = f7.p - float3(0.63, 1.02, 0.33);
        R v9 = sdfSphere<R>(p8, 0.035, 1u);
        R v10 = f7.apply(v9);
        R v11 = f6.apply(v10);
        Frame f12 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p13 = f12.p - float3(0.0, 0.92, 0.33);
        R v14 = sdfBox<R>(p13, float3(0.61, 0.02, 0.02), 0.006, 1u);
        float3 p15 = f12.p - float3(0.0, 0.28, 0.33);
        R v16 = sdfBox<R>(p15, float3(0.61, 0.02, 0.02), 0.006, 1u);
        float3 p17 = f12.p - float3(0.0, 0.6, 0.33);
        float3 p18 = repeatCentered(p17, float3(0.08, 0.0, 0.0), float3(15.0, 1.0, 1.0));
        R v19 = sdfCylinder<R>(p18, 0.012, 0.31, 0.0, 1u);
        R v20 = R.opUnion(v14, v16);
        R v21 = R.opUnion(v20, v19);
        R v22 = f12.apply(v21);
        Frame f23 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p24 = f23.p - float3(0.63, 0.92, 0.0);
        R v25 = sdfBox<R>(p24, float3(0.02, 0.02, 0.31), 0.006, 1u);
        float3 p26 = f23.p - float3(0.63, 0.28, 0.0);
        R v27 = sdfBox<R>(p26, float3(0.02, 0.02, 0.31), 0.006, 1u);
        float3 p28 = f23.p - float3(0.63, 0.6, 0.0);
        float3 p29 = repeatCentered(p28, float3(0.0, 0.0, 0.08), float3(1.0, 1.0, 7.0));
        R v30 = sdfCylinder<R>(p29, 0.012, 0.31, 0.0, 1u);
        R v31 = R.opUnion(v25, v27);
        R v32 = R.opUnion(v31, v30);
        R v33 = f23.apply(v32);
        float3 p34 = p - float3(0.0, 0.3, 0.0);
        R v35 = sdfBox<R>(p34, float3(0.61, 0.015, 0.31), 0.0, 1u);
        R v36 = R.opUnion(v5, v11);
        R v37 = R.opUnion(v36, v22);
        R v38 = R.opUnion(v37, v33);
        R v39 = R.opUnion(v38, v35);
        float3 p40 = p - float3(0.0, 0.37, 0.0);
        R v41 = sdfBox<R>(p40, float3(0.6, 0.06, 0.3), 0.03, 2u);
        float3 p42 = p - float3(-0.35, 0.45, 0.0);
        R v43 = sdfBox<R>(p42, float3(0.175, 0.025, 0.275), 0.02, 3u);
        R v44 = R.opUnion(v39, v41);
        R v45 = R.opUnion(v44, v43);
        return v45;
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
