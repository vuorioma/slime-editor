// Generated from campfire.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "wood" 3 "ember" 4 "flame" (0 unused).
import sdf;

public struct SlimeCampfire : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09, 0.07, 0.1));
        Aabb b1 = b0.grown(float3(abs(0.02)));
        Aabb b2 = b1.moved(float3(0.45, 0.05, 0.0));
        Aabb b3 = b2.aroundY();
        Aabb b4 = Aabb.around(float3(0.26, 0.03, 0.0), float3(0.02, 0.42, 0.0), 0.035);
        Aabb b5 = b4.aroundY();
        Aabb b6 = Aabb.around(float3(-0.3, 0.04, -0.08), float3(0.3, 0.04, 0.1), 0.04);
        Aabb b7 = b5.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.25, 0.04, 0.25));
        Aabb b9 = b8.grown(float3(abs(0.015)));
        Aabb b10 = b9.moved(float3(0.0, 0.02, 0.0));
        Aabb b11 = Aabb(float3(-0.09, -0.09, 0.0), float3(0.09, 1.7320508 * (0.09 - 0.02) + 0.02, 0.0));
        float r12 = max(abs(b11.lo.x + 0.0), abs(b11.hi.x + 0.0));
        Aabb b13 = Aabb(float3(-r12, b11.lo.y, -r12), float3(r12, b11.hi.y, r12));
        Aabb b14 = Aabb(min(b13.lo * float3(1.0, 2.2, 1.0), b13.hi * float3(1.0, 2.2, 1.0)), max(b13.lo * float3(1.0, 2.2, 1.0), b13.hi * float3(1.0, 2.2, 1.0)));
        Aabb b15 = b14.moved(float3(0.0, 0.15, 0.0));
        Aabb b16 = Aabb(float3(-0.06, -0.06, 0.0), float3(0.06, 1.7320508 * (0.06 - 0.015) + 0.015, 0.0));
        float r17 = max(abs(b16.lo.x + 0.0), abs(b16.hi.x + 0.0));
        Aabb b18 = Aabb(float3(-r17, b16.lo.y, -r17), float3(r17, b16.hi.y, r17));
        Aabb b19 = Aabb(min(b18.lo * float3(1.0, 2.0, 1.0), b18.hi * float3(1.0, 2.0, 1.0)), max(b18.lo * float3(1.0, 2.0, 1.0), b18.hi * float3(1.0, 2.0, 1.0)));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), -12.0));
        Aabb b21 = b20.moved(float3(0.08, 0.1, 0.04));
        Aabb b22 = Aabb(float3(-0.055, -0.055, 0.0), float3(0.055, 1.7320508 * (0.055 - 0.012) + 0.012, 0.0));
        float r23 = max(abs(b22.lo.x + 0.0), abs(b22.hi.x + 0.0));
        Aabb b24 = Aabb(float3(-r23, b22.lo.y, -r23), float3(r23, b22.hi.y, r23));
        Aabb b25 = Aabb(min(b24.lo * float3(1.0, 1.8, 1.0), b24.hi * float3(1.0, 1.8, 1.0)), max(b24.lo * float3(1.0, 1.8, 1.0), b24.hi * float3(1.0, 1.8, 1.0)));
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), 10.0));
        Aabb b27 = b26.moved(float3(-0.07, 0.1, -0.05));
        Aabb b28 = b15.join(b21);
        Aabb b29 = b28.join(b27);
        Aabb b30 = b3.join(b7);
        Aabb b31 = b30.join(b10);
        Aabb b32 = b31.join(b29);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = repeatedPolar(p, 12);
        float3 p1 = f0.p - float3(0.45, 0.05, 0.0);
        R v2 = sdfEllipsoid<R>(p1, float3(0.09, 0.07, 0.1), 1u);
        R v3 = withNoise3(v2, p1, 0.02, 12.0, 2, noise3Factor(0.02, 12.0, 2));
        R v4 = f0.apply(v3);
        Frame f5 = repeatedPolar(p, 6);
        R v6 = sdfCylinder<R>(f5.p, float3(0.26, 0.03, 0.0), float3(0.02, 0.42, 0.0), 0.035, 0.01, 2u);
        R v7 = f5.apply(v6);
        R v8 = sdfCylinder<R>(p, float3(-0.3, 0.04, -0.08), float3(0.3, 0.04, 0.1), 0.04, 0.01, 2u);
        R v9 = R.opUnion(v7, v8);
        float3 p10 = p - float3(0.0, 0.02, 0.0);
        R v11 = sdfEllipsoid<R>(p10, float3(0.25, 0.04, 0.25), 3u);
        R v12 = withNoise3(v11, p10, 0.015, 15.0, 2, noise3Factor(0.015, 15.0, 2));
        float3 p13 = p - float3(0.0, 0.15, 0.0);
        Frame f14 = scaledUneven(p13, float3(1.0, 2.2, 1.0));
        Frame f15 = revolved(f14.p, 0.0);
        R v16 = sdfEgg<R>(f15.p, 0.09, 0.02, 4u);
        R v17 = f15.apply(v16);
        R v18 = f14.apply(v17);
        float3 p19 = p - float3(0.08, 0.1, 0.04);
        Frame f20 = rotated(p19, float3(0.0, 0.0, 1.0), -12.0);
        Frame f21 = scaledUneven(f20.p, float3(1.0, 2.0, 1.0));
        Frame f22 = revolved(f21.p, 0.0);
        R v23 = sdfEgg<R>(f22.p, 0.06, 0.015, 4u);
        R v24 = f22.apply(v23);
        R v25 = f21.apply(v24);
        R v26 = f20.apply(v25);
        float3 p27 = p - float3(-0.07, 0.1, -0.05);
        Frame f28 = rotated(p27, float3(1.0, 0.0, 0.0), 10.0);
        Frame f29 = scaledUneven(f28.p, float3(1.0, 1.8, 1.0));
        Frame f30 = revolved(f29.p, 0.0);
        R v31 = sdfEgg<R>(f30.p, 0.055, 0.012, 4u);
        R v32 = f30.apply(v31);
        R v33 = f29.apply(v32);
        R v34 = f28.apply(v33);
        R v35 = R.opUnion(v18, v26);
        R v36 = R.opUnion(v35, v34);
        R v37 = R.opUnion(v4, v9);
        R v38 = R.opUnion(v37, v12);
        R v39 = R.opUnion(v38, v36);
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
