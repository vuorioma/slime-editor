// Generated from office_chair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "plastic" 2 "chrome" 3 "fabric" (0 unused).
import sdf;

public struct SlimeOfficeChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.02, 0.09, 0.0), float3(0.3, 0.07, 0.0), length(float2(0.02, 0.015)));
        Aabb b1 = b0.aroundY();
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.05, 0.02, 0.05));
        Aabb b3 = b2.moved(float3(0.0, 0.09, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.028, 0.0125, 0.028));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.008, 0.015, 0.008));
        Aabb b7 = b6.moved(float3(0.0, 0.04, 0.0));
        Aabb b8 = b5.join(b7);
        Aabb b9 = b8.moved(float3(0.3, 0.03, 0.0));
        Aabb b10 = b9.aroundY();
        Aabb b11 = b1.join(b3);
        Aabb b12 = b11.join(b10);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.022, 0.18, 0.022));
        Aabb b14 = b13.moved(float3(0.0, 0.27, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.24, 0.04, 0.23));
        Aabb b16 = b15.moved(float3(0.0, 0.47, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.22, 0.21, 0.03));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), -8.0));
        Aabb b19 = b18.moved(float3(0.0, 0.82, -0.27));
        Aabb b20 = b16.join(b19);
        Aabb b21 = Aabb.around(float3(0.0, 0.45, -0.2), float3(0.0, 0.68, -0.28), length(float2(0.03, 0.01)));
        Aabb b22 = Aabb.around(float3(0.25, 0.45, -0.05), float3(0.25, 0.62, -0.03), length(float2(0.0125, 0.025)));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.025, 0.0125, 0.12));
        Aabb b24 = b23.moved(float3(0.25, 0.635, 0.0));
        Aabb b25 = b22.join(b24);
        Aabb b26 = b25.mirrored(true, false, false);
        Aabb b27 = b21.join(b26);
        Aabb b28 = b12.join(b14);
        Aabb b29 = b28.join(b20);
        Aabb b30 = b29.join(b27);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = repeatedPolar(p, 5);
        R v1 = sdfBeam<R>(f0.p, float3(0.02, 0.09, 0.0), float3(0.3, 0.07, 0.0), float2(0.02, 0.015), 0.008, 1u);
        R v2 = f0.apply(v1);
        float3 p3 = p - float3(0.0, 0.09, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.05, 0.02, 0.01, 1u);
        Frame f5 = repeatedPolar(p, 5);
        float3 p6 = f5.p - float3(0.3, 0.03, 0.0);
        Frame f7 = rotated(p6, float3(1.0, 0.0, 0.0), 90.0);
        R v8 = sdfCylinder<R>(f7.p, 0.028, 0.0125, 0.006, 1u);
        R v9 = f7.apply(v8);
        float3 p10 = p6 - float3(0.0, 0.04, 0.0);
        R v11 = sdfCylinder<R>(p10, 0.008, 0.015, 0.0, 1u);
        R v12 = R.opUnion(v9, v11);
        R v13 = f5.apply(v12);
        R v14 = R.opUnion(v2, v4);
        R v15 = R.opUnion(v14, v13);
        float3 p16 = p - float3(0.0, 0.27, 0.0);
        R v17 = sdfCylinder<R>(p16, 0.022, 0.18, 0.0, 2u);
        float3 p18 = p - float3(0.0, 0.47, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.24, 0.04, 0.23), 0.035, 3u);
        float3 p20 = p - float3(0.0, 0.82, -0.27);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), -8.0);
        R v22 = sdfBox<R>(f21.p, float3(0.22, 0.21, 0.03), 0.028, 3u);
        R v23 = f21.apply(v22);
        R v24 = R.opUnion(v19, v23);
        R v25 = sdfBeam<R>(p, float3(0.0, 0.45, -0.2), float3(0.0, 0.68, -0.28), float2(0.03, 0.01), 0.006, 1u);
        Frame f26 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v27 = sdfBeam<R>(f26.p, float3(0.25, 0.45, -0.05), float3(0.25, 0.62, -0.03), float2(0.0125, 0.025), 0.008, 1u);
        float3 p28 = f26.p - float3(0.25, 0.635, 0.0);
        R v29 = sdfBox<R>(p28, float3(0.025, 0.0125, 0.12), 0.01, 1u);
        R v30 = R.opUnion(v27, v29);
        R v31 = f26.apply(v30);
        R v32 = R.opUnion(v25, v31);
        R v33 = R.opUnion(v15, v17);
        R v34 = R.opUnion(v33, v24);
        R v35 = R.opUnion(v34, v32);
        return v35;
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
