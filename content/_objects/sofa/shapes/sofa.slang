// Generated from sofa.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fabric" 2 "wood" (0 unused).
import sdf;

public struct SlimeSofa : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.95, 0.1, 0.425));
        Aabb b1 = b0.moved(float3(0.0, 0.24, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.95, 0.26, 0.08));
        Aabb b3 = b2.moved(float3(0.0, 0.6, -0.36));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.1, 0.24, 0.45));
        Aabb b5 = b4.moved(float3(1.0, 0.38, 0.0));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.3, 0.07, 0.36));
        Aabb b8 = b7.grown(float3(0.62, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 0.41, 0.05));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.3, 0.21, 0.08));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), -10.0));
        Aabb b12 = b11.grown(float3(0.62, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(0.0, 0.66, -0.22));
        Aabb b14 = b1.join(b3);
        Aabb b15 = b14.join(b6);
        Aabb b16 = b15.join(b9);
        Aabb b17 = b16.join(b13);
        Aabb b18 = Aabb.centered(float3(0.0), float3(max(0.025, 0.018), 0.035, max(0.025, 0.018)));
        Aabb b19 = b18.moved(float3(1.0, 0.035, 0.38));
        Aabb b20 = b19.mirrored(true, false, false);
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b17.join(b21);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.24, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.95, 0.1, 0.425), 0.03, 1u);
        float3 p2 = p - float3(0.0, 0.6, -0.36);
        R v3 = sdfBox<R>(p2, float3(0.95, 0.26, 0.08), 0.04, 1u);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(1.0, 0.38, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.1, 0.24, 0.45), 0.07, 1u);
        R v7 = f4.apply(v6);
        float3 p8 = p - float3(0.0, 0.41, 0.05);
        float3 p9 = repeatCentered(p8, float3(0.62, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v10 = sdfBox<R>(p9, float3(0.3, 0.07, 0.36), 0.05, 1u);
        float3 p11 = p - float3(0.0, 0.66, -0.22);
        float3 p12 = repeatCentered(p11, float3(0.62, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), -10.0);
        R v14 = sdfBox<R>(f13.p, float3(0.3, 0.21, 0.08), 0.07, 1u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v1, v3);
        R v17 = R.opUnion(v16, v7);
        R v18 = R.opUnion(v17, v10);
        R v19 = R.opUnion(v18, v15);
        Frame f20 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f21 = mirrorAcross(f20.p, float3(0.0, 0.0, 1.0));
        float3 p22 = f21.p - float3(1.0, 0.035, 0.38);
        R v23 = sdfCone<R>(p22, 0.035, 0.025, 0.018, 2u);
        R v24 = f21.apply(v23);
        R v25 = f20.apply(v24);
        R v26 = R.opUnion(v19, v25);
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
