// Generated from boxing_glove.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "leather" 2 "cuff" 3 "panel" 4 "lace" (0 unused).
import sdf;

public struct SlimeBoxingGlove : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b1 = Aabb(min(b0.lo * float3(1.2, 0.9, 0.85), b0.hi * float3(1.2, 0.9, 0.85)), max(b0.lo * float3(1.2, 0.9, 0.85), b0.hi * float3(1.2, 0.9, 0.85)));
        Aabb b2 = b1.moved(float3(0.06, 0.07, 0.0));
        Aabb b3 = Aabb.around(float3(-0.04, 0.06, 0.0), float3(0.02, 0.065, 0.0), 0.06);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.025, max(0.03, 0.025), 0.025));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), -30.0));
        Aabb b6 = b5.moved(float3(0.03, 0.1, 0.05));
        Aabb b7 = b2.join(b3);
        Aabb b8 = b7.join(b6);
        Aabb b9 = b8.grown(float3(0.03 * 0.25));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.06, 0.04, 0.06));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b12 = b11.moved(float3(-0.1, 0.06, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.087));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.035, 0.15, 0.035));
        Aabb b15 = overlap(b13, b14);
        Aabb b16 = Aabb(min(b15.lo * float3(1.0, 1.0, 1.0), b15.hi * float3(1.0, 1.0, 1.0)), max(b15.lo * float3(1.0, 1.0, 1.0), b15.hi * float3(1.0, 1.0, 1.0)));
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b18 = b17.moved(float3(0.07, 0.075, -0.003));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.061 + 0.004, 0.004, 0.061 + 0.004));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b21 = b20.moved(float3(-0.1, 0.06, 0.0));
        Aabb b22 = b9.join(b12);
        Aabb b23 = b22.join(b18);
        Aabb b24 = b23.join(b21);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.06, 0.07, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.2, 0.9, 0.85));
        R v2 = sdfSphere<R>(f1.p, 0.08, 1u);
        R v3 = f1.apply(v2);
        R v4 = sdfCapsule<R>(p, float3(-0.04, 0.06, 0.0), float3(0.02, 0.065, 0.0), 0.06, 1u);
        float3 p5 = p - float3(0.03, 0.1, 0.05);
        Frame f6 = rotated(p5, float3(1.0, 0.0, 0.0), -30.0);
        R v7 = sdfCapsule<R>(f6.p, 0.025, max(0.03 - 0.025, 0.0), 1u);
        R v8 = f6.apply(v7);
        R v9 = R.opSmoothUnion(v3, v4, 0.03);
        R v10 = R.opSmoothUnion(v9, v8, 0.03);
        float3 p11 = p - float3(-0.1, 0.06, 0.0);
        Frame f12 = rotated(p11, float3(0.0, 0.0, 1.0), 90.0);
        R v13 = sdfCylinder<R>(f12.p, 0.06, 0.04, 0.012, 2u);
        R v14 = f12.apply(v13);
        float3 p15 = p - float3(0.07, 0.075, -0.003);
        Frame f16 = rotated(p15, float3(0.0, 0.0, 1.0), 90.0);
        Frame f17 = scaledUneven(f16.p, float3(1.0, 1.0, 1.0));
        R v18 = sdfSphere<R>(f17.p, 0.087, 3u);
        R v19 = sdfCylinder<R>(f17.p, 0.035, 0.15, 0.0, 3u);
        R v20 = R.opIntersect(v18, v19);
        R v21 = f17.apply(v20);
        R v22 = f16.apply(v21);
        float3 p23 = p - float3(-0.1, 0.06, 0.0);
        Frame f24 = rotated(p23, float3(0.0, 0.0, 1.0), 90.0);
        R v25 = sdfTorus<R>(f24.p, 0.061, 0.004, 4u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v10, v14);
        R v28 = R.opUnion(v27, v22);
        R v29 = R.opUnion(v28, v26);
        return v29;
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
