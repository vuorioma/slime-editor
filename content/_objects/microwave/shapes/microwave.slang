// Generated from microwave.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "glass" 3 "dark" 4 "display" (0 unused).
import sdf;

public struct SlimeMicrowave : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25, 0.14, 0.19));
        Aabb b1 = b0.moved(float3(0.0, 0.15, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.015, 0.005, 0.015));
        Aabb b3 = b2.moved(float3(0.2, 0.005, 0.15));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = b1.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.17, 0.11, 0.003));
        Aabb b8 = b7.moved(float3(-0.06, 0.15, 0.19));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.05, 0.12, 0.002));
        Aabb b10 = b9.moved(float3(0.18, 0.15, 0.19));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.022, 0.007, 0.022));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b13 = b12.moved(float3(0.18, 0.1, 0.195));
        Aabb b14 = b10.join(b13);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.035, 0.0125, 0.001));
        Aabb b16 = b15.moved(float3(0.18, 0.22, 0.193));
        Aabb b17 = b6.join(b8);
        Aabb b18 = b17.join(b14);
        Aabb b19 = b18.join(b16);
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.15, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.25, 0.14, 0.19), 0.012, 1u);
        Frame f2 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f3 = mirrorAcross(f2.p, float3(0.0, 0.0, 1.0));
        float3 p4 = f3.p - float3(0.2, 0.005, 0.15);
        R v5 = sdfCylinder<R>(p4, 0.015, 0.005, 0.0, 1u);
        R v6 = f3.apply(v5);
        R v7 = f2.apply(v6);
        R v8 = R.opUnion(v1, v7);
        float3 p9 = p - float3(-0.06, 0.15, 0.19);
        R v10 = sdfBox<R>(p9, float3(0.17, 0.11, 0.003), 0.003, 2u);
        float3 p11 = p - float3(0.18, 0.15, 0.19);
        R v12 = sdfBox<R>(p11, float3(0.05, 0.12, 0.002), 0.002, 3u);
        float3 p13 = p - float3(0.18, 0.1, 0.195);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), 90.0);
        R v15 = sdfCylinder<R>(f14.p, 0.022, 0.007, 0.004, 3u);
        R v16 = f14.apply(v15);
        R v17 = R.opUnion(v12, v16);
        float3 p18 = p - float3(0.18, 0.22, 0.193);
        R v19 = sdfBox<R>(p18, float3(0.035, 0.0125, 0.001), 0.0, 4u);
        R v20 = R.opUnion(v8, v10);
        R v21 = R.opUnion(v20, v17);
        R v22 = R.opUnion(v21, v19);
        return v22;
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
