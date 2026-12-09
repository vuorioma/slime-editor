// Generated from street_bin.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "iron" 2 "band" (0 unused).
import sdf;

public struct SlimeStreetBin : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.2, 0.0), 0.0)), float3(float2(0.2, 0.03), 0.0)), float3(float2(0.17, 0.06), 0.0)), float3(float2(0.2, 0.12), 0.0)), float3(float2(0.22, 0.62), 0.0)), float3(float2(0.0, 0.62), 0.0)), max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.2, 0.0), 0.0)), float3(float2(0.2, 0.03), 0.0)), float3(float2(0.17, 0.06), 0.0)), float3(float2(0.2, 0.12), 0.0)), float3(float2(0.22, 0.62), 0.0)), float3(float2(0.0, 0.62), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.22 + 0.01, 0.01, 0.22 + 0.01));
        Aabb b4 = b3.moved(float3(0.0, 0.64, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.24));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 0.5, 1.0), b5.hi * float3(1.0, 0.5, 1.0)), max(b5.lo * float3(1.0, 0.5, 1.0), b5.hi * float3(1.0, 0.5, 1.0)));
        Aabb b7 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b8 = overlap(b6, b7);
        Aabb b9 = b8.moved(float3(0.0, 0.8, 0.0));
        Aabb b10 = Aabb.around(float3(0.21, 0.64, 0.0), float3(0.21, 0.8, 0.0), 0.012);
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = b11.mirrored(false, false, true);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b14 = b13.moved(float3(0.0, 0.93, 0.0));
        Aabb b15 = b2.join(b4);
        Aabb b16 = b15.join(b9);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.join(b14);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.224, 0.03, 0.224));
        Aabb b20 = b19.moved(float3(0.0, 0.45, 0.0));
        Aabb b21 = b18.join(b20);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[7] = { float2(0.0, 0.0), float2(0.2, 0.0), float2(0.2, 0.03), float2(0.17, 0.06), float2(0.2, 0.12), float2(0.22, 0.62), float2(0.0, 0.62) };
        R v2 = sdfPolygon<R, 7>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.35, 0.0);
        Frame f5 = repeatedPolar(p4, 24);
        float3 p6 = f5.p - float3(0.222, 0.0, 0.0);
        R v7 = sdfBox<R>(p6, float3(0.006, 0.22, 0.006), 0.004, 1u);
        R v8 = f5.apply(v7);
        R v9 = R.opSmoothSubtract(v3, v8, 0.003);
        float3 p10 = p - float3(0.0, 0.64, 0.0);
        R v11 = sdfTorus<R>(p10, 0.22, 0.01, 1u);
        float3 p12 = p - float3(0.0, 0.8, 0.0);
        Frame f13 = scaledUneven(p12, float3(1.0, 0.5, 1.0));
        R v14 = sdfSphere<R>(f13.p, 0.24, 1u);
        R v15 = f13.apply(v14);
        R v16 = sdfPlane<R>(p12, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v17 = R.opIntersect(v15, v16);
        Frame f18 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f19 = mirrorAcross(f18.p, float3(0.0, 0.0, 1.0));
        R v20 = sdfCylinder<R>(f19.p, float3(0.21, 0.64, 0.0), float3(0.21, 0.8, 0.0), 0.012, 0.0, 1u);
        R v21 = f19.apply(v20);
        R v22 = f18.apply(v21);
        float3 p23 = p - float3(0.0, 0.93, 0.0);
        R v24 = sdfSphere<R>(p23, 0.025, 1u);
        R v25 = R.opUnion(v9, v11);
        R v26 = R.opUnion(v25, v17);
        R v27 = R.opUnion(v26, v22);
        R v28 = R.opUnion(v27, v24);
        float3 p29 = p - float3(0.0, 0.45, 0.0);
        R v30 = sdfCylinder<R>(p29, 0.224, 0.03, 0.0, 2u);
        R v31 = R.opUnion(v28, v30);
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
