// Generated from toilet.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "porcelain" 2 "seat" 3 "chrome" (0 unused).
import sdf;

public struct SlimeToilet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.13, 0.2, 0.13));
        Aabb b1 = b0.grown(float3(0.0, 0.0, 0.03));
        Aabb b2 = Aabb(float3(b1.lo.x * max(0.75, 1.0), b1.lo.y, b1.lo.z * max(0.75, 1.0)), float3(b1.hi.x * max(0.75, 1.0), b1.hi.y, b1.hi.z * max(0.75, 1.0)));
        Aabb b3 = b2.moved(float3(0.0, 0.2, 0.05));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.18, 0.07, 0.18));
        Aabb b5 = b4.grown(float3(0.0, 0.0, 0.04));
        Aabb b6 = b5.moved(float3(0.0, 0.33, 0.1));
        Aabb b7 = b3.join(b6);
        Aabb b8 = b7.grown(float3(0.05 * 0.25));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.2, 0.18, 0.08));
        Aabb b10 = b9.moved(float3(0.0, 0.6, -0.2));
        Aabb b11 = b8.join(b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.14 + 0.02, 0.02, 0.14 + 0.02));
        Aabb b13 = b12.grown(float3(0.0, 0.0, 0.04));
        Aabb b14 = b13.moved(float3(0.0, 0.415, 0.1));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.18, 0.01, 0.18));
        Aabb b16 = b15.grown(float3(0.0, 0.0, 0.04));
        Aabb b17 = b16.moved(float3(0.0, 0.0, 0.14));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), -80.0));
        Aabb b19 = b18.moved(float3(0.0, 0.62, -0.11));
        Aabb b20 = b14.join(b19);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.025, 0.005, 0.025));
        Aabb b22 = b21.moved(float3(0.0, 0.785, -0.2));
        Aabb b23 = b11.join(b20);
        Aabb b24 = b23.join(b22);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.2, 0.05);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.13, 0.2, 0.13));
        Aabb b2 = b1.grown(float3(0.0, 0.0, 0.03));
        Frame f3 = tapered(p0, 0.75, 1.0, 0.2, no_diff(taperFactor(0.75, 1.0, 0.2, length(max(abs(b2.lo.xz), abs(b2.hi.xz))))));
        float3 p4 = elongated(f3.p, float3(0.0, 0.0, 0.03));
        R v5 = sdfCylinder<R>(p4, 0.13, 0.2, 0.03, 1u);
        R v6 = f3.apply(v5);
        float3 p7 = p - float3(0.0, 0.33, 0.1);
        float3 p8 = elongated(p7, float3(0.0, 0.0, 0.04));
        R v9 = sdfCylinder<R>(p8, 0.18, 0.07, 0.04, 1u);
        float3 p10 = p - float3(0.0, 0.42, 0.1);
        Frame f11 = scaledUneven(p10, float3(1.0, 0.8, 1.2));
        R v12 = sdfSphere<R>(f11.p, 0.14, 1u);
        R v13 = f11.apply(v12);
        R v14 = R.opSubtract(v9, v13);
        R v15 = R.opSmoothUnion(v6, v14, 0.05);
        float3 p16 = p - float3(0.0, 0.6, -0.2);
        R v17 = sdfBox<R>(p16, float3(0.2, 0.18, 0.08), 0.03, 1u);
        R v18 = R.opUnion(v15, v17);
        float3 p19 = p - float3(0.0, 0.415, 0.1);
        float3 p20 = elongated(p19, float3(0.0, 0.0, 0.04));
        R v21 = sdfTorus<R>(p20, 0.14, 0.02, 2u);
        float3 p22 = p - float3(0.0, 0.62, -0.11);
        Frame f23 = rotated(p22, float3(1.0, 0.0, 0.0), -80.0);
        float3 p24 = f23.p - float3(0.0, 0.0, 0.14);
        float3 p25 = elongated(p24, float3(0.0, 0.0, 0.04));
        R v26 = sdfCylinder<R>(p25, 0.18, 0.01, 0.008, 2u);
        R v27 = f23.apply(v26);
        R v28 = R.opUnion(v21, v27);
        float3 p29 = p - float3(0.0, 0.785, -0.2);
        R v30 = sdfCylinder<R>(p29, 0.025, 0.005, 0.003, 3u);
        R v31 = R.opUnion(v18, v28);
        R v32 = R.opUnion(v31, v30);
        return v32;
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
