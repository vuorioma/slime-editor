// Generated from teapot.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glaze" 2 "porcelain" (0 unused).
import sdf;

public struct SealTeapot : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.095, 0.075, 0.095));
        Aabb b1 = b0.moved(float3(0.0, 0.07, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.06, 0.006, 0.06));
        Aabb b5 = b4.moved(float3(0.0, 0.006, 0.0));
        Aabb b6 = Aabb(min(min(float3(0.07, 0.05, 0.0), float3(0.14, 0.07, 0.0)), float3(0.16, 0.13, 0.0)), max(max(float3(0.07, 0.05, 0.0), float3(0.14, 0.07, 0.0)), float3(0.16, 0.13, 0.0))).grown(float3(max(0.025, 0.01)));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.045 + 0.007, 0.007, 0.045 + 0.007));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b10 = b9.moved(float3(-0.1, 0.08, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b12 = Aabb(min(b11.lo * float3(1.0, 0.4, 1.0), b11.hi * float3(1.0, 0.4, 1.0)), max(b11.lo * float3(1.0, 0.4, 1.0), b11.hi * float3(1.0, 0.4, 1.0)));
        Aabb b13 = b12.moved(float3(0.0, 0.14, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b15 = b14.moved(float3(0.0, 0.165, 0.0));
        Aabb b16 = b3.join(b5);
        Aabb b17 = b16.join(b6);
        Aabb b18 = b17.join(b10);
        Aabb b19 = b18.join(b13);
        Aabb b20 = b19.join(b15);
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.07, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.095, 0.075, 0.095), 2u);
        R v2 = sdfPlane<R>(p, float3(0.0, -1.0, 0.0), -0.004, 2u);
        R v3 = R.opIntersect(v1, v2);
        float3 p4 = p - float3(0.0, 0.006, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.06, 0.006, 0.003, 2u);
        R v6 = sdfCurve<R>(p, float3(0.07, 0.05, 0.0), float3(0.14, 0.07, 0.0), float3(0.16, 0.13, 0.0), 0.025, 0.01, 2u);
        float3 p7 = p - float3(-0.1, 0.08, 0.0);
        Frame f8 = rotated(p7, float3(0.0, 0.0, 1.0), -90.0);
        Frame f9 = rotated(f8.p, float3(1.0, 0.0, 0.0), 90.0);
        R v10 = sdfCappedTorus<R>(f9.p, 0.045, 0.007, 115.0, 2u);
        R v11 = f9.apply(v10);
        R v12 = f8.apply(v11);
        float3 p13 = p - float3(0.0, 0.14, 0.0);
        Frame f14 = scaledUneven(p13, float3(1.0, 0.4, 1.0));
        R v15 = sdfSphere<R>(f14.p, 0.055, 2u);
        R v16 = f14.apply(v15);
        float3 p17 = p - float3(0.0, 0.165, 0.0);
        R v18 = sdfSphere<R>(p17, 0.012, 2u);
        R v19 = R.opUnion(v3, v5);
        R v20 = R.opUnion(v19, v6);
        R v21 = R.opUnion(v20, v12);
        R v22 = R.opUnion(v21, v16);
        R v23 = R.opUnion(v22, v18);
        float3 p24 = p - float3(0.0, 0.07, 0.0);
        float v25 = sdfCylinder<float>(p24, 0.1, 0.01, 0.0, 0u);
        R v26 = v25 < 0.0 ? v23.withSlot(1u) : v23;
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
