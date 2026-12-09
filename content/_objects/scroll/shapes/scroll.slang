// Generated from scroll.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "parchment" 2 "ink" 3 "wood" 4 "wax" (0 unused).
import sdf;

public struct SlimeScroll : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(-0.15, 0.025, 0.0), float3(0.15, 0.025, 0.0), 0.025);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.14, 0.0015, 0.13));
        Aabb b2 = b1.moved(float3(0.0, 0.002, 0.14));
        Aabb b3 = Aabb.around(float3(-0.15, 0.012, 0.27), float3(0.15, 0.012, 0.27), 0.012);
        Aabb b4 = b0.join(b2);
        Aabb b5 = b4.join(b3);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.00025, 0.004));
        Aabb b7 = b6.grown(float3(0.0, 0.0, 0.025) * (float3(1.0, 1.0, 8.0) - 1.0) * 0.5);
        Aabb b8 = b7.moved(float3(-0.01, 0.0037, 0.13));
        Aabb b9 = Aabb.around(float3(0.15, 0.025, 0.0), float3(0.18, 0.025, 0.0), 0.008);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b11 = b10.moved(float3(0.185, 0.025, 0.0));
        Aabb b12 = Aabb.around(float3(0.15, 0.012, 0.27), float3(0.17, 0.012, 0.27), 0.006);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.009));
        Aabb b14 = b13.moved(float3(0.175, 0.012, 0.27));
        Aabb b15 = b9.join(b11);
        Aabb b16 = b15.join(b12);
        Aabb b17 = b16.join(b14);
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.014, 0.003, 0.014));
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), -40.0));
        Aabb b21 = b20.moved(float3(0.05, 0.04, 0.02));
        Aabb b22 = b5.join(b8);
        Aabb b23 = b22.join(b18);
        Aabb b24 = b23.join(b21);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(-0.15, 0.025, 0.0), float3(0.15, 0.025, 0.0), 0.025, 0.0, 1u);
        float3 p1 = p - float3(0.0, 0.002, 0.14);
        R v2 = sdfBox<R>(p1, float3(0.14, 0.0015, 0.13), 0.0, 1u);
        R v3 = sdfCylinder<R>(p, float3(-0.15, 0.012, 0.27), float3(0.15, 0.012, 0.27), 0.012, 0.0, 1u);
        R v4 = R.opUnion(v0, v2);
        R v5 = R.opUnion(v4, v3);
        float3 p6 = p - float3(-0.01, 0.0037, 0.13);
        float3 p7 = repeatCentered(p6, float3(0.0, 0.0, 0.025), float3(1.0, 1.0, 8.0));
        R v8 = sdfBox<R>(p7, float3(0.11, 0.00025, 0.004), 0.0, 2u);
        Frame f9 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v10 = sdfCylinder<R>(f9.p, float3(0.15, 0.025, 0.0), float3(0.18, 0.025, 0.0), 0.008, 0.0, 3u);
        float3 p11 = f9.p - float3(0.185, 0.025, 0.0);
        R v12 = sdfSphere<R>(p11, 0.012, 3u);
        R v13 = sdfCylinder<R>(f9.p, float3(0.15, 0.012, 0.27), float3(0.17, 0.012, 0.27), 0.006, 0.0, 3u);
        float3 p14 = f9.p - float3(0.175, 0.012, 0.27);
        R v15 = sdfSphere<R>(p14, 0.009, 3u);
        R v16 = R.opUnion(v10, v12);
        R v17 = R.opUnion(v16, v13);
        R v18 = R.opUnion(v17, v15);
        R v19 = f9.apply(v18);
        float3 p20 = p - float3(0.05, 0.04, 0.02);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), -40.0);
        R v22 = sdfCylinder<R>(f21.p, 0.014, 0.003, 0.003, 4u);
        R v23 = f21.apply(v22);
        R v24 = R.opUnion(v5, v8);
        R v25 = R.opUnion(v24, v19);
        R v26 = R.opUnion(v25, v23);
        return v26;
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
