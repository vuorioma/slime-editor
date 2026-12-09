// Generated from stacking_rings.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "red" 3 "orange" 4 "yellow" 5 "green" 6 "blue" 7 "violet" (0 unused).
import sdf;

public struct SlimeStackingRings : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.07));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.5, 1.0), b0.hi * float3(1.0, 0.5, 1.0)), max(b0.lo * float3(1.0, 0.5, 1.0), b0.hi * float3(1.0, 0.5, 1.0)));
        Aabb b2 = b1.moved(float3(0.0, 0.015, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(max(0.018, 0.012), 0.1, max(0.018, 0.012)));
        Aabb b4 = b3.moved(float3(0.0, 0.11, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b6 = b5.moved(float3(0.0, 0.23, 0.0));
        Aabb b7 = b2.join(b4);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.05 + 0.017, 0.017, 0.05 + 0.017));
        Aabb b10 = Aabb(min(b9.lo * float3(1.0, 0.8, 1.0), b9.hi * float3(1.0, 0.8, 1.0)), max(b9.lo * float3(1.0, 0.8, 1.0), b9.hi * float3(1.0, 0.8, 1.0)));
        Aabb b11 = b10.moved(float3(0.0, 0.04, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.045 + 0.016, 0.016, 0.045 + 0.016));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 0.8, 1.0), b12.hi * float3(1.0, 0.8, 1.0)), max(b12.lo * float3(1.0, 0.8, 1.0), b12.hi * float3(1.0, 0.8, 1.0)));
        Aabb b14 = b13.moved(float3(0.0, 0.068, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.04 + 0.015, 0.015, 0.04 + 0.015));
        Aabb b16 = Aabb(min(b15.lo * float3(1.0, 0.8, 1.0), b15.hi * float3(1.0, 0.8, 1.0)), max(b15.lo * float3(1.0, 0.8, 1.0), b15.hi * float3(1.0, 0.8, 1.0)));
        Aabb b17 = b16.moved(float3(0.0, 0.096, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.035 + 0.014, 0.014, 0.035 + 0.014));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 0.8, 1.0), b18.hi * float3(1.0, 0.8, 1.0)), max(b18.lo * float3(1.0, 0.8, 1.0), b18.hi * float3(1.0, 0.8, 1.0)));
        Aabb b20 = b19.moved(float3(0.0, 0.124, 0.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.03 + 0.013, 0.013, 0.03 + 0.013));
        Aabb b22 = Aabb(min(b21.lo * float3(1.0, 0.8, 1.0), b21.hi * float3(1.0, 0.8, 1.0)), max(b21.lo * float3(1.0, 0.8, 1.0), b21.hi * float3(1.0, 0.8, 1.0)));
        Aabb b23 = b22.moved(float3(0.0, 0.152, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.025 + 0.012, 0.012, 0.025 + 0.012));
        Aabb b25 = Aabb(min(b24.lo * float3(1.0, 0.8, 1.0), b24.hi * float3(1.0, 0.8, 1.0)), max(b24.lo * float3(1.0, 0.8, 1.0), b24.hi * float3(1.0, 0.8, 1.0)));
        Aabb b26 = b25.moved(float3(0.0, 0.18, 0.0));
        Aabb b27 = b8.join(b11);
        Aabb b28 = b27.join(b14);
        Aabb b29 = b28.join(b17);
        Aabb b30 = b29.join(b20);
        Aabb b31 = b30.join(b23);
        Aabb b32 = b31.join(b26);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.5, 1.0));
        R v2 = sdfSphere<R>(f1.p, 0.07, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.11, 0.0);
        R v5 = sdfCone<R>(p4, 0.1, 0.018, 0.012, 1u);
        float3 p6 = p - float3(0.0, 0.23, 0.0);
        R v7 = sdfSphere<R>(p6, 0.022, 1u);
        R v8 = R.opUnion(v3, v5);
        R v9 = R.opUnion(v8, v7);
        float3 p10 = p - float3(0.0, 0.04, 0.0);
        Frame f11 = scaledUneven(p10, float3(1.0, 0.8, 1.0));
        R v12 = sdfTorus<R>(f11.p, 0.05, 0.017, 2u);
        R v13 = f11.apply(v12);
        float3 p14 = p - float3(0.0, 0.068, 0.0);
        Frame f15 = scaledUneven(p14, float3(1.0, 0.8, 1.0));
        R v16 = sdfTorus<R>(f15.p, 0.045, 0.016, 3u);
        R v17 = f15.apply(v16);
        float3 p18 = p - float3(0.0, 0.096, 0.0);
        Frame f19 = scaledUneven(p18, float3(1.0, 0.8, 1.0));
        R v20 = sdfTorus<R>(f19.p, 0.04, 0.015, 4u);
        R v21 = f19.apply(v20);
        float3 p22 = p - float3(0.0, 0.124, 0.0);
        Frame f23 = scaledUneven(p22, float3(1.0, 0.8, 1.0));
        R v24 = sdfTorus<R>(f23.p, 0.035, 0.014, 5u);
        R v25 = f23.apply(v24);
        float3 p26 = p - float3(0.0, 0.152, 0.0);
        Frame f27 = scaledUneven(p26, float3(1.0, 0.8, 1.0));
        R v28 = sdfTorus<R>(f27.p, 0.03, 0.013, 6u);
        R v29 = f27.apply(v28);
        float3 p30 = p - float3(0.0, 0.18, 0.0);
        Frame f31 = scaledUneven(p30, float3(1.0, 0.8, 1.0));
        R v32 = sdfTorus<R>(f31.p, 0.025, 0.012, 7u);
        R v33 = f31.apply(v32);
        R v34 = R.opUnion(v9, v13);
        R v35 = R.opUnion(v34, v17);
        R v36 = R.opUnion(v35, v21);
        R v37 = R.opUnion(v36, v25);
        R v38 = R.opUnion(v37, v29);
        R v39 = R.opUnion(v38, v33);
        return v39;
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
