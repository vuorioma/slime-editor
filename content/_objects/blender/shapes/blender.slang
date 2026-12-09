// Generated from blender.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "dark" 3 "glass" 4 "smoothie" 5 "steel" (0 unused).
import sdf;

public struct SlimeBlender : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.1, 0.06, 0.1));
        Aabb b1 = Aabb(float3(b0.lo.x * max(1.0, 0.85), b0.lo.y, b0.lo.z * max(1.0, 0.85)), float3(b0.hi.x * max(1.0, 0.85), b0.hi.y, b0.hi.z * max(1.0, 0.85)));
        Aabb b2 = b1.moved(float3(0.0, 0.06, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.07, 0.01, 0.07));
        Aabb b4 = b3.moved(float3(0.0, 0.13, 0.0));
        Aabb b5 = b2.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.01, 0.006, 0.01));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.grown(float3(0.04, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 0.06, 0.088));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.078, 0.015, 0.078));
        Aabb b11 = b10.moved(float3(0.0, 0.395, 0.0));
        Aabb b12 = b9.join(b11);
        Aabb b13 = Aabb.centered(float3(0.0), float3(max(0.06, 0.08), 0.125, max(0.06, 0.08)));
        Aabb b14 = b13.moved(float3(0.0, 0.26, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.05 + 0.008, 0.008, 0.05 + 0.008));
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.1, 0.27, 0.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(max(0.055, 0.066), 0.06, max(0.055, 0.066)));
        Aabb b20 = b19.moved(float3(0.0, 0.21, 0.0));
        Aabb b21 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.04, 0.01, 0.0), length(float2(0.006, 0.0015)));
        Aabb b22 = b21.aroundY();
        Aabb b23 = b22.moved(float3(0.0, 0.16, 0.0));
        Aabb b24 = b5.join(b12);
        Aabb b25 = b24.join(b14);
        Aabb b26 = b25.join(b18);
        Aabb b27 = b26.join(b20);
        Aabb b28 = b27.join(b23);
        return b28;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.06, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.1, 0.06, 0.1));
        Frame f2 = tapered(p0, 1.0, 0.85, 0.06, no_diff(taperFactor(1.0, 0.85, 0.06, length(max(abs(b1.lo.xz), abs(b1.hi.xz))))));
        R v3 = sdfBox<R>(f2.p, float3(0.1, 0.06, 0.1), 0.025, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p - float3(0.0, 0.13, 0.0);
        R v6 = sdfCylinder<R>(p5, 0.07, 0.01, 0.006, 1u);
        R v7 = R.opUnion(v4, v6);
        float3 p8 = p - float3(0.0, 0.06, 0.088);
        float3 p9 = repeatCentered(p8, float3(0.04, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v11 = sdfCylinder<R>(f10.p, 0.01, 0.006, 0.003, 2u);
        R v12 = f10.apply(v11);
        float3 p13 = p - float3(0.0, 0.395, 0.0);
        R v14 = sdfCylinder<R>(p13, 0.078, 0.015, 0.008, 2u);
        R v15 = R.opUnion(v12, v14);
        float3 p16 = p - float3(0.0, 0.26, 0.0);
        R v17 = sdfCone<R>(p16, 0.125, 0.06, 0.08, 3u);
        float3 p18 = p - float3(0.0, 0.27, 0.0);
        R v19 = sdfCone<R>(p18, 0.125, 0.055, 0.075, 3u);
        R v20 = R.opSubtract(v17, v19);
        float3 p21 = p - float3(0.1, 0.27, 0.0);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 90.0);
        Frame f23 = rotated(f22.p, float3(0.0, 1.0, 0.0), 90.0);
        R v24 = sdfCappedTorus<R>(f23.p, 0.05, 0.008, 90.0, 3u);
        R v25 = f23.apply(v24);
        R v26 = f22.apply(v25);
        float3 p27 = p - float3(0.0, 0.21, 0.0);
        R v28 = sdfCone<R>(p27, 0.06, 0.055, 0.066, 4u);
        float3 p29 = p - float3(0.0, 0.16, 0.0);
        Frame f30 = repeatedPolar(p29, 4);
        R v31 = sdfBeam<R>(f30.p, float3(0.0, 0.0, 0.0), float3(0.04, 0.01, 0.0), float2(0.006, 0.0015), 0.0, 5u);
        R v32 = f30.apply(v31);
        R v33 = R.opUnion(v7, v15);
        R v34 = R.opUnion(v33, v20);
        R v35 = R.opUnion(v34, v26);
        R v36 = R.opUnion(v35, v28);
        R v37 = R.opUnion(v36, v32);
        return v37;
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
