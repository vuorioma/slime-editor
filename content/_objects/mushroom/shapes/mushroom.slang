// Generated from mushroom.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "cap" (0 unused).
import sdf;

public struct SlimeMushroom : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(max(0.017, 0.012), 0.035, max(0.017, 0.012)));
        Aabb b1 = b0.moved(float3(0.0, 0.035, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(max(0.013, 0.02), 0.004, max(0.013, 0.02)));
        Aabb b3 = b2.moved(float3(0.0, 0.06, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.044, 0.002, 0.044));
        Aabb b5 = b4.moved(float3(0.0, 0.072, 0.0));
        Aabb b6 = b1.join(b3);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.05, 0.036, 0.05));
        Aabb b9 = b8.moved(float3(0.0, 0.074, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b9, b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.0045));
        Aabb b13 = b12.moved(float3(0.0, 0.11, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.0035));
        Aabb b15 = b14.moved(float3(0.026, 0.1, 0.0));
        Aabb b16 = b15.aroundY();
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.003));
        Aabb b18 = b17.moved(float3(0.043, 0.085, 0.0));
        Aabb b19 = b18.aroundY();
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b21 = b11.join(b13);
        Aabb b22 = b21.join(b16);
        Aabb b23 = b22.join(b20);
        Aabb b24 = b7.join(b23);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        R v1 = sdfCone<R>(p0, 0.035, 0.017, 0.012, 1u);
        float3 p2 = p - float3(0.0, 0.06, 0.0);
        R v3 = sdfCone<R>(p2, 0.004, 0.013, 0.02, 1u);
        float3 p4 = p - float3(0.0, 0.072, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.044, 0.002, 0.002, 1u);
        R v6 = R.opUnion(v1, v3);
        R v7 = R.opUnion(v6, v5);
        float3 p8 = p - float3(0.0, 0.074, 0.0);
        R v9 = sdfEllipsoid<R>(p8, float3(0.05, 0.036, 0.05), 2u);
        R v10 = sdfPlane<R>(p, float3(0.0, -1.0, 0.0), -0.074, 2u);
        R v11 = R.opIntersect(v9, v10);
        float3 p12 = p - float3(0.0, 0.11, 0.0);
        R v13 = sdfSphere<R>(p12, 0.0045, 2u);
        Frame f14 = repeatedPolar(p, 6);
        float3 p15 = f14.p - float3(0.026, 0.1, 0.0);
        R v16 = sdfSphere<R>(p15, 0.0035, 2u);
        R v17 = f14.apply(v16);
        Frame f18 = rotated(p, float3(0.0, 1.0, 0.0), 30.0);
        Frame f19 = repeatedPolar(f18.p, 6);
        float3 p20 = f19.p - float3(0.043, 0.085, 0.0);
        R v21 = sdfSphere<R>(p20, 0.003, 2u);
        R v22 = f19.apply(v21);
        R v23 = f18.apply(v22);
        R v24 = R.opUnion(v11, v13);
        R v25 = R.opUnion(v24, v17);
        R v26 = R.opUnion(v25, v23);
        float3 p27 = p - float3(0.0, 0.11, 0.0);
        float v28 = sdfSphere<float>(p27, 0.009, 0u);
        Frame f29 = repeatedPolar(p, 6);
        float3 p30 = f29.p - float3(0.026, 0.1, 0.0);
        float v31 = sdfSphere<float>(p30, 0.007, 0u);
        float v32 = f29.apply(v31);
        Frame f33 = rotated(p, float3(0.0, 1.0, 0.0), 30.0);
        Frame f34 = repeatedPolar(f33.p, 6);
        float3 p35 = f34.p - float3(0.043, 0.085, 0.0);
        float v36 = sdfSphere<float>(p35, 0.006, 0u);
        float v37 = f34.apply(v36);
        float v38 = f33.apply(v37);
        float v39 = float.opUnion(v28, v32);
        float v40 = float.opUnion(v39, v38);
        R v41 = v40 < 0.0 ? v26.withSlot(1u) : v26;
        R v42 = R.opUnion(v7, v41);
        return v42;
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
