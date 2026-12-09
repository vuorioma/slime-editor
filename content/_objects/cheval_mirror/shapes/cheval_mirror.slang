// Generated from cheval_mirror.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "brass" 3 "mirror" (0 unused).
import sdf;

public struct SlimeChevalMirror : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.3, 0.0, 0.0), float3(0.3, 1.2, 0.0), length(float2(0.02, 0.02)));
        Aabb b1 = Aabb.around(float3(0.3, 0.02, -0.2), float3(0.3, 0.02, 0.2), length(float2(0.025, 0.02)));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.24 + 0.02, 0.02, 0.24 + 0.02));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 1.0, 1.6), b4.hi * float3(1.0, 1.0, 1.6)), max(b4.lo * float3(1.0, 1.0, 1.6), b4.hi * float3(1.0, 1.0, 1.6)));
        Aabb b6 = b5.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), -6.0));
        Aabb b8 = b7.moved(float3(0.0, 1.0, 0.0));
        Aabb b9 = b3.join(b8);
        Aabb b10 = Aabb.around(float3(0.24, 1.0, 0.0), float3(0.32, 1.0, 0.0), 0.015);
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.24, 0.005, 0.24));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 1.0, 1.6), b12.hi * float3(1.0, 1.0, 1.6)), max(b12.lo * float3(1.0, 1.0, 1.6), b12.hi * float3(1.0, 1.0, 1.6)));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), -6.0));
        Aabb b16 = b15.moved(float3(0.0, 1.0, 0.0));
        Aabb b17 = b9.join(b11);
        Aabb b18 = b17.join(b16);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfBeam<R>(f0.p, float3(0.3, 0.0, 0.0), float3(0.3, 1.2, 0.0), float2(0.02, 0.02), 0.006, 1u);
        R v2 = sdfBeam<R>(f0.p, float3(0.3, 0.02, -0.2), float3(0.3, 0.02, 0.2), float2(0.025, 0.02), 0.008, 1u);
        R v3 = R.opUnion(v1, v2);
        R v4 = f0.apply(v3);
        float3 p5 = p - float3(0.0, 1.0, 0.0);
        Frame f6 = rotated(p5, float3(1.0, 0.0, 0.0), -6.0);
        Frame f7 = rotated(f6.p, float3(1.0, 0.0, 0.0), 90.0);
        Frame f8 = scaledUneven(f7.p, float3(1.0, 1.0, 1.6));
        R v9 = sdfTorus<R>(f8.p, 0.24, 0.02, 1u);
        R v10 = f8.apply(v9);
        R v11 = f7.apply(v10);
        R v12 = f6.apply(v11);
        R v13 = R.opUnion(v4, v12);
        Frame f14 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v15 = sdfCylinder<R>(f14.p, float3(0.24, 1.0, 0.0), float3(0.32, 1.0, 0.0), 0.015, 0.0, 2u);
        R v16 = f14.apply(v15);
        float3 p17 = p - float3(0.0, 1.0, 0.0);
        Frame f18 = rotated(p17, float3(1.0, 0.0, 0.0), -6.0);
        Frame f19 = rotated(f18.p, float3(1.0, 0.0, 0.0), 90.0);
        Frame f20 = scaledUneven(f19.p, float3(1.0, 1.0, 1.6));
        R v21 = sdfCylinder<R>(f20.p, 0.24, 0.005, 0.0, 3u);
        R v22 = f20.apply(v21);
        R v23 = f19.apply(v22);
        R v24 = f18.apply(v23);
        R v25 = R.opUnion(v13, v16);
        R v26 = R.opUnion(v25, v24);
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
