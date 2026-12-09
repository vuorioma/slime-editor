// Generated from wheelbarrow.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "steel" 3 "rubber" 4 "grip" (0 unused).
import sdf;

public struct SlimeWheelbarrow : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25, 0.15, 0.25));
        Aabb b1 = b0.grown(float3(0.06, 0.0, 0.0));
        Aabb b2 = Aabb(float3(b1.lo.x * max(0.55, 1.0), b1.lo.y, b1.lo.z * max(0.55, 1.0)), float3(b1.hi.x * max(0.55, 1.0), b1.hi.y, b1.hi.z * max(0.55, 1.0)));
        Aabb b3 = b2.moved(float3(0.05, 0.45, 0.0));
        Aabb b4 = Aabb.around(float3(0.55, 0.2, 0.04), float3(-0.75, 0.48, 0.22), length(float2(0.015, 0.0175)));
        Aabb b5 = Aabb.around(float3(-0.25, 0.0, 0.2), float3(-0.25, 0.37, 0.2), length(float2(0.0125, 0.0125)));
        Aabb b6 = Aabb.around(float3(0.55, 0.2, 0.04), float3(0.6, 0.2, 0.04), length(float2(0.01, 0.01)));
        Aabb b7 = b4.join(b5);
        Aabb b8 = b7.join(b6);
        Aabb b9 = b8.mirrored(false, false, true);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.17 + 0.035, 0.035, 0.17 + 0.035));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b12 = b11.moved(float3(0.6, 0.2, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.15, 0.025, 0.15));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.moved(float3(0.6, 0.2, 0.0));
        Aabb b16 = Aabb.around(float3(-0.68, 0.47, 0.21), float3(-0.8, 0.49, 0.225), 0.022);
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = b3.join(b9);
        Aabb b19 = b18.join(b12);
        Aabb b20 = b19.join(b15);
        Aabb b21 = b20.join(b17);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.05, 0.45, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.25, 0.15, 0.25));
        Aabb b2 = b1.grown(float3(0.06, 0.0, 0.0));
        Frame f3 = tapered(p0, 0.55, 1.0, 0.15, no_diff(taperFactor(0.55, 1.0, 0.15, length(max(abs(b2.lo.xz), abs(b2.hi.xz))))));
        float3 p4 = elongated(f3.p, float3(0.06, 0.0, 0.0));
        R v5 = sdfCylinder<R>(p4, 0.25, 0.15, 0.04, 1u);
        R v6 = f3.apply(v5);
        float3 p7 = p0 - float3(0.0, 0.03, 0.0);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.25, 0.15, 0.25));
        Aabb b9 = b8.grown(float3(0.06, 0.0, 0.0));
        Frame f10 = tapered(p7, 0.52, 0.97, 0.15, no_diff(taperFactor(0.52, 0.97, 0.15, length(max(abs(b9.lo.xz), abs(b9.hi.xz))))));
        float3 p11 = elongated(f10.p, float3(0.06, 0.0, 0.0));
        R v12 = sdfCylinder<R>(p11, 0.25, 0.15, 0.04, 1u);
        R v13 = f10.apply(v12);
        R v14 = R.opSubtract(v6, v13);
        Frame f15 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v16 = sdfBeam<R>(f15.p, float3(0.55, 0.2, 0.04), float3(-0.75, 0.48, 0.22), float2(0.015, 0.0175), 0.006, 2u);
        R v17 = sdfBeam<R>(f15.p, float3(-0.25, 0.0, 0.2), float3(-0.25, 0.37, 0.2), float2(0.0125, 0.0125), 0.004, 2u);
        R v18 = sdfBeam<R>(f15.p, float3(0.55, 0.2, 0.04), float3(0.6, 0.2, 0.04), float2(0.01, 0.01), 0.0, 2u);
        R v19 = R.opUnion(v16, v17);
        R v20 = R.opUnion(v19, v18);
        R v21 = f15.apply(v20);
        float3 p22 = p - float3(0.6, 0.2, 0.0);
        Frame f23 = rotated(p22, float3(1.0, 0.0, 0.0), 90.0);
        R v24 = sdfTorus<R>(f23.p, 0.17, 0.035, 3u);
        R v25 = f23.apply(v24);
        float3 p26 = p - float3(0.6, 0.2, 0.0);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfCylinder<R>(f27.p, 0.15, 0.025, 0.0, 2u);
        R v29 = f27.apply(v28);
        Frame f30 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v31 = sdfCylinder<R>(f30.p, float3(-0.68, 0.47, 0.21), float3(-0.8, 0.49, 0.225), 0.022, 0.008, 4u);
        R v32 = f30.apply(v31);
        R v33 = R.opUnion(v14, v21);
        R v34 = R.opUnion(v33, v25);
        R v35 = R.opUnion(v34, v29);
        R v36 = R.opUnion(v35, v32);
        return v36;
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
