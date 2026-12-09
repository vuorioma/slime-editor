// Generated from sand_pail.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "pail" 2 "sand" 3 "spade" (0 unused).
import sdf;

public struct SlimeSandPail : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09, 0.08, 0.09));
        Aabb b1 = Aabb(float3(b0.lo.x * max(0.78, 1.0), b0.lo.y, b0.lo.z * max(0.78, 1.0)), float3(b0.hi.x * max(0.78, 1.0), b0.hi.y, b0.hi.z * max(0.78, 1.0)));
        Aabb b2 = b1.moved(float3(0.0, 0.08, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.09 + 0.004, 0.004, 0.09 + 0.004));
        Aabb b4 = b3.moved(float3(0.0, 0.16, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.092 + 0.0025, 0.0025, 0.092 + 0.0025));
        Aabb b6 = b5.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b7 = b6.moved(float3(0.0, 0.15, 0.0));
        Aabb b8 = b2.join(b4);
        Aabb b9 = b8.join(b7);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b11 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b12 = overlap(b10, b11);
        Aabb b13 = b12.grown(float3(abs(0.004)));
        Aabb b14 = b13.moved(float3(0.0, 0.1, 0.0));
        Aabb b15 = Aabb.around(float3(0.0, 0.08, 0.0), float3(0.0, 0.28, 0.0), 0.007);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.015 + 0.004, 0.004, 0.015 + 0.004));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.0, 0.29, 0.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.035, 0.04, 0.05));
        Aabb b21 = overlap(b19, b20);
        Aabb b22 = Aabb(min(b21.lo * float3(1.0, 1.0, 0.25), b21.hi * float3(1.0, 1.0, 0.25)), max(b21.lo * float3(1.0, 1.0, 0.25), b21.hi * float3(1.0, 1.0, 0.25)));
        Aabb b23 = b22.moved(float3(0.0, 0.06, 0.0));
        Aabb b24 = b15.join(b18);
        Aabb b25 = b24.join(b23);
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 0.0, 1.0), -18.0));
        Aabb b27 = b9.join(b14);
        Aabb b28 = b27.join(b26);
        return b28;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.08, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.09, 0.08, 0.09));
        Frame f2 = tapered(p0, 0.78, 1.0, 0.08, no_diff(taperFactor(0.78, 1.0, 0.08, length(max(abs(b1.lo.xz), abs(b1.hi.xz))))));
        R v3 = sdfCylinder<R>(f2.p, 0.09, 0.08, 0.006, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p - float3(0.0, 0.09, 0.0);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.084, 0.08, 0.084));
        Frame f7 = tapered(p5, 0.78, 1.0, 0.08, no_diff(taperFactor(0.78, 1.0, 0.08, length(max(abs(b6.lo.xz), abs(b6.hi.xz))))));
        R v8 = sdfCylinder<R>(f7.p, 0.084, 0.08, 0.0, 1u);
        R v9 = f7.apply(v8);
        R v10 = R.opSubtract(v4, v9);
        float3 p11 = p - float3(0.0, 0.16, 0.0);
        R v12 = sdfTorus<R>(p11, 0.09, 0.004, 1u);
        float3 p13 = p - float3(0.0, 0.15, 0.0);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), -90.0);
        R v15 = sdfCappedTorus<R>(f14.p, 0.092, 0.0025, 90.0, 1u);
        R v16 = f14.apply(v15);
        R v17 = R.opUnion(v10, v12);
        R v18 = R.opUnion(v17, v16);
        float3 p19 = p - float3(0.0, 0.1, 0.0);
        R v20 = sdfSphere<R>(p19, 0.08, 2u);
        R v21 = sdfPlane<R>(p19, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v22 = R.opIntersect(v20, v21);
        R v23 = withNoise3(v22, p19, 0.004, 20.0, 1, noise3Factor(0.004, 20.0, 1));
        Frame f24 = rotated(p, float3(0.0, 0.0, 1.0), -18.0);
        R v25 = sdfCylinder<R>(f24.p, float3(0.0, 0.08, 0.0), float3(0.0, 0.28, 0.0), 0.007, 0.003, 3u);
        float3 p26 = f24.p - float3(0.0, 0.29, 0.0);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfTorus<R>(f27.p, 0.015, 0.004, 3u);
        R v29 = f27.apply(v28);
        float3 p30 = f24.p - float3(0.0, 0.06, 0.0);
        Frame f31 = scaledUneven(p30, float3(1.0, 1.0, 0.25));
        R v32 = sdfSphere<R>(f31.p, 0.04, 3u);
        R v33 = sdfBox<R>(f31.p, float3(0.035, 0.04, 0.05), 0.0, 3u);
        R v34 = R.opIntersect(v32, v33);
        R v35 = f31.apply(v34);
        R v36 = R.opUnion(v25, v29);
        R v37 = R.opUnion(v36, v35);
        R v38 = f24.apply(v37);
        R v39 = R.opUnion(v18, v23);
        R v40 = R.opUnion(v39, v38);
        return v40;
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
