// Generated from skateboard.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "grip" 2 "deck" 3 "metal" 4 "wheel" (0 unused).
import sdf;

public struct SlimeSkateboard : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.1, 0.006, 0.1));
        Aabb b1 = b0.grown(float3(0.15, 0.0, 0.0));
        Aabb b2 = b1.anyRotation();
        Aabb b3 = b2.moved(float3(0.0, 0.098, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.025, 0.015, 0.03));
        Aabb b5 = b4.moved(float3(0.0, 0.09, 0.0));
        Aabb b6 = Aabb.around(float3(0.0, 0.03, -0.1), float3(0.0, 0.03, 0.1), 0.006);
        Aabb b7 = Aabb.around(float3(0.0, 0.055, -0.05), float3(0.0, 0.055, 0.05), length(float2(0.015, 0.02)));
        Aabb b8 = b5.join(b6);
        Aabb b9 = b8.join(b7);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.027, 0.015, 0.027));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b12 = b11.moved(float3(0.0, 0.027, 0.085));
        Aabb b13 = b12.mirrored(false, false, true);
        Aabb b14 = b9.join(b13);
        Aabb b15 = b14.moved(float3(0.25, 0.0, 0.0));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = b3.join(b16);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.098, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.1, 0.006, 0.1));
        Aabb b2 = b1.grown(float3(0.15, 0.0, 0.0));
        Frame f3 = bent(p0, 35.0, no_diff(bendFactor(35.0, length(max(abs(b2.lo), abs(b2.hi))))));
        float3 p4 = elongated(f3.p, float3(0.15, 0.0, 0.0));
        R v5 = sdfCylinder<R>(p4, 0.1, 0.006, 0.004, 2u);
        float3 p6 = f3.p - float3(0.0, 0.01, 0.0);
        float v7 = sdfBox<float>(p6, float3(0.45, 0.006, 0.15), 0.0, 0u);
        R v8 = v7 < 0.0 ? v5.withSlot(1u) : v5;
        R v9 = f3.apply(v8);
        Frame f10 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p11 = f10.p - float3(0.25, 0.0, 0.0);
        float3 p12 = p11 - float3(0.0, 0.09, 0.0);
        R v13 = sdfBox<R>(p12, float3(0.025, 0.015, 0.03), 0.006, 3u);
        R v14 = sdfCylinder<R>(p11, float3(0.0, 0.03, -0.1), float3(0.0, 0.03, 0.1), 0.006, 0.0, 3u);
        R v15 = sdfBeam<R>(p11, float3(0.0, 0.055, -0.05), float3(0.0, 0.055, 0.05), float2(0.015, 0.02), 0.006, 3u);
        R v16 = R.opUnion(v13, v14);
        R v17 = R.opUnion(v16, v15);
        Frame f18 = mirrorAcross(p11, float3(0.0, 0.0, 1.0));
        float3 p19 = f18.p - float3(0.0, 0.027, 0.085);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 90.0);
        R v21 = sdfCylinder<R>(f20.p, 0.027, 0.015, 0.008, 4u);
        R v22 = f20.apply(v21);
        R v23 = f18.apply(v22);
        R v24 = R.opUnion(v17, v23);
        R v25 = f10.apply(v24);
        R v26 = R.opUnion(v9, v25);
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
