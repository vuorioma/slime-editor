// Generated from cucumber.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "skin" 2 "flesh" 3 "seed" (0 unused).
import sdf;

public struct SlimeCucumber : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.022, max(0.12, 0.022), 0.022));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b2 = b1.grown(float3(abs(8e-04)));
        Aabb b3 = b2.anyRotation();
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = b4.moved(float3(0.0, 0.022, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.021, 0.004, 0.021));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.003));
        Aabb b8 = Aabb(min(b7.lo * float3(1.0, 0.2, 0.5), b7.hi * float3(1.0, 0.2, 0.5)), max(b7.lo * float3(1.0, 0.2, 0.5), b7.hi * float3(1.0, 0.2, 0.5)));
        Aabb b9 = b8.moved(float3(0.007, 0.0, 0.0));
        Aabb b10 = b9.aroundY();
        Aabb b11 = b10.moved(float3(0.0, 0.0082, 0.0));
        Aabb b12 = b6.join(b11);
        Aabb b13 = b12.moved(float3(0.05, 0.004, 0.07));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.021, 0.004, 0.021));
        Aabb b15 = b14.moved(float3(0.1, 0.004, 0.06));
        Aabb b16 = b5.join(b13);
        Aabb b17 = b16.join(b15);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.022, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.022, max(0.12, 0.022), 0.022));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b4 = b3.grown(float3(abs(8e-04)));
        Frame f5 = bent(f1.p, 60.0, no_diff(bendFactor(60.0, length(max(abs(b4.lo), abs(b4.hi))))));
        Frame f6 = rotated(f5.p, float3(0.0, 0.0, 1.0), 90.0);
        R v7 = sdfCapsule<R>(f6.p, 0.022, max(0.12 - 0.022, 0.0), 1u);
        R v8 = f6.apply(v7);
        R v9 = withNoise3(v8, f5.p, 8e-04, 70.0, 1, noise3Factor(8e-04, 70.0, 1));
        R v10 = f5.apply(v9);
        R v11 = f1.apply(v10);
        float3 p12 = p - float3(0.05, 0.004, 0.07);
        R v13 = sdfCylinder<R>(p12, 0.021, 0.004, 0.001, 1u);
        float3 p14 = p12 - float3(0.0, 0.004, 0.0);
        float v15 = sdfCylinder<float>(p14, 0.019, 0.002, 0.0, 0u);
        R v16 = v15 < 0.0 ? v13.withSlot(2u) : v13;
        float3 p17 = p12 - float3(0.0, 0.0082, 0.0);
        Frame f18 = repeatedPolar(p17, 6);
        float3 p19 = f18.p - float3(0.007, 0.0, 0.0);
        Frame f20 = scaledUneven(p19, float3(1.0, 0.2, 0.5));
        R v21 = sdfSphere<R>(f20.p, 0.003, 3u);
        R v22 = f20.apply(v21);
        R v23 = f18.apply(v22);
        R v24 = R.opUnion(v16, v23);
        float3 p25 = p - float3(0.1, 0.004, 0.06);
        R v26 = sdfCylinder<R>(p25, 0.021, 0.004, 0.001, 1u);
        float3 p27 = p25 - float3(0.0, 0.004, 0.0);
        float v28 = sdfCylinder<float>(p27, 0.019, 0.002, 0.0, 0u);
        R v29 = v28 < 0.0 ? v26.withSlot(2u) : v26;
        R v30 = R.opUnion(v11, v24);
        R v31 = R.opUnion(v30, v29);
        return v31;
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
