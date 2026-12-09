// Generated from television.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "trim" 3 "black" 4 "screen" 5 "led" (0 unused).
import sdf;

public struct SlimeTelevision : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.8, 0.2, 0.225));
        Aabb b1 = b0.moved(float3(0.0, 0.25, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.02, 0.025, 0.02));
        Aabb b3 = b2.moved(float3(0.53, 0.025, 0.15));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.02, 0.025, 0.02));
        Aabb b6 = b5.moved(float3(0.53, 0.025, -0.15));
        Aabb b7 = b6.mirrored(true, false, false);
        Aabb b8 = b1.join(b4);
        Aabb b9 = b8.join(b7);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.26, 0.18, 0.005));
        Aabb b11 = b10.moved(float3(0.53, 0.0, 0.0));
        Aabb b12 = b11.mirrored(true, false, false);
        Aabb b13 = b12.moved(float3(0.0, 0.25, 0.226));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.004, 0.05, 0.005));
        Aabb b15 = b14.moved(float3(0.3, 0.25, 0.23));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = b13.join(b16);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.15, 0.025, 0.125));
        Aabb b19 = b18.moved(float3(0.0, 0.16, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.15, 0.01, 0.1));
        Aabb b21 = b20.moved(float3(0.0, 0.46, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.025, 0.07, 0.015));
        Aabb b23 = b22.moved(float3(0.0, 0.53, -0.02));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.625, 0.36, 0.015));
        Aabb b25 = b24.moved(float3(0.0, 0.95, 0.0));
        Aabb b26 = b19.join(b21);
        Aabb b27 = b26.join(b23);
        Aabb b28 = b27.join(b25);
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.6, 0.335, 0.001));
        Aabb b30 = b29.moved(float3(0.0, 0.955, 0.016));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b32 = b31.moved(float3(0.12, 0.16, 0.126));
        Aabb b33 = b9.join(b17);
        Aabb b34 = b33.join(b28);
        Aabb b35 = b34.join(b30);
        Aabb b36 = b35.join(b32);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.25, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.8, 0.2, 0.225), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.25, 0.05);
        R v3 = sdfBox<R>(p2, float3(0.25, 0.15, 0.2), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        Frame f5 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p6 = f5.p - float3(0.53, 0.025, 0.15);
        R v7 = sdfCylinder<R>(p6, 0.02, 0.025, 0.0, 1u);
        R v8 = f5.apply(v7);
        Frame f9 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p10 = f9.p - float3(0.53, 0.025, -0.15);
        R v11 = sdfCylinder<R>(p10, 0.02, 0.025, 0.0, 1u);
        R v12 = f9.apply(v11);
        R v13 = R.opUnion(v4, v8);
        R v14 = R.opUnion(v13, v12);
        float3 p15 = p - float3(0.0, 0.25, 0.226);
        Frame f16 = mirrorAcross(p15, float3(1.0, 0.0, 0.0));
        float3 p17 = f16.p - float3(0.53, 0.0, 0.0);
        R v18 = sdfBoxFrame<R>(p17, float3(0.26, 0.18, 0.005), 0.002, 2u);
        R v19 = f16.apply(v18);
        Frame f20 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p21 = f20.p - float3(0.3, 0.25, 0.23);
        R v22 = sdfBox<R>(p21, float3(0.004, 0.05, 0.005), 0.003, 2u);
        R v23 = f20.apply(v22);
        R v24 = R.opUnion(v19, v23);
        float3 p25 = p - float3(0.0, 0.16, 0.0);
        R v26 = sdfBox<R>(p25, float3(0.15, 0.025, 0.125), 0.006, 3u);
        float3 p27 = p - float3(0.0, 0.46, 0.0);
        R v28 = sdfBox<R>(p27, float3(0.15, 0.01, 0.1), 0.005, 3u);
        float3 p29 = p - float3(0.0, 0.53, -0.02);
        R v30 = sdfBox<R>(p29, float3(0.025, 0.07, 0.015), 0.0, 3u);
        float3 p31 = p - float3(0.0, 0.95, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.625, 0.36, 0.015), 0.006, 3u);
        R v33 = R.opUnion(v26, v28);
        R v34 = R.opUnion(v33, v30);
        R v35 = R.opUnion(v34, v32);
        float3 p36 = p - float3(0.0, 0.955, 0.016);
        R v37 = sdfBox<R>(p36, float3(0.6, 0.335, 0.001), 0.0, 4u);
        float3 p38 = p - float3(0.12, 0.16, 0.126);
        R v39 = sdfSphere<R>(p38, 0.004, 5u);
        R v40 = R.opUnion(v14, v24);
        R v41 = R.opUnion(v40, v35);
        R v42 = R.opUnion(v41, v37);
        R v43 = R.opUnion(v42, v39);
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
