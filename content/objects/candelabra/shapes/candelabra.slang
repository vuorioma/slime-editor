// Generated from candelabra.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "wax" 3 "flame" (0 unused).
import sdf;

public struct SealCandelabra : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.03, 0.05), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.012, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.03, 0.05), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.012, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 0.0));
        Aabb b4 = Aabb(min(min(float3(0.0, 0.22, 0.0), float3(0.2, 0.18, 0.0)), float3(0.2, 0.3, 0.0)), max(max(float3(0.0, 0.22, 0.0), float3(0.2, 0.18, 0.0)), float3(0.2, 0.3, 0.0))).grown(float3(max(0.008, 0.008)));
        Aabb b5 = Aabb(min(min(float3(0.0, 0.24, 0.0), float3(0.11, 0.22, 0.0)), float3(0.11, 0.32, 0.0)), max(max(float3(0.0, 0.24, 0.0), float3(0.11, 0.22, 0.0)), float3(0.11, 0.32, 0.0))).grown(float3(max(0.007, 0.007)));
        Aabb b6 = b4.join(b5);
        Aabb b7 = b6.mirrored(true, false, false);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.025, 0.005, 0.025));
        Aabb b9 = b8.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b10 = b9.moved(float3(0.0, 0.3, 0.0));
        Aabb b11 = Aabb.around(float3(0.0, 0.25, 0.0), float3(0.0, 0.3, 0.0), 0.012);
        Aabb b12 = b3.join(b7);
        Aabb b13 = b12.join(b10);
        Aabb b14 = b13.join(b11);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.011, 0.07, 0.011));
        Aabb b16 = b15.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b17 = b16.moved(float3(0.0, 0.375, 0.0));
        Aabb b18 = Aabb(float3(-0.006, -0.006, 0.0), float3(0.006, 1.7320508 * (0.006 - 0.0012) + 0.0012, 0.0));
        float r19 = max(abs(b18.lo.x + 0.0), abs(b18.hi.x + 0.0));
        Aabb b20 = Aabb(float3(-r19, b18.lo.y, -r19), float3(r19, b18.hi.y, r19));
        Aabb b21 = b20.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b22 = b21.moved(float3(0.0, 0.452, 0.0));
        Aabb b23 = b14.join(b17);
        Aabb b24 = b23.join(b22);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0, 0.0);
        Frame f1 = revolved(p0, 0.0);
        float2 corners2[8] = { float2(0.0, 0.0), float2(0.09, 0.0), float2(0.08, 0.02), float2(0.03, 0.05), float2(0.015, 0.1), float2(0.02, 0.2), float2(0.012, 0.25), float2(0.0, 0.25) };
        R v3 = sdfPolygon<R, 8>(f1.p, corners2, 1u);
        R v4 = f1.apply(v3);
        Frame f5 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v6 = sdfCurve<R>(f5.p, float3(0.0, 0.22, 0.0), float3(0.2, 0.18, 0.0), float3(0.2, 0.3, 0.0), 0.008, 0.008, 1u);
        R v7 = sdfCurve<R>(f5.p, float3(0.0, 0.24, 0.0), float3(0.11, 0.22, 0.0), float3(0.11, 0.32, 0.0), 0.007, 0.007, 1u);
        R v8 = R.opUnion(v6, v7);
        R v9 = f5.apply(v8);
        float3 p10 = p - float3(0.0, 0.3, 0.0);
        float3 p11 = repeatCentered(p10, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        R v12 = sdfCylinder<R>(p11, 0.025, 0.005, 0.004, 1u);
        R v13 = sdfCylinder<R>(p, float3(0.0, 0.25, 0.0), float3(0.0, 0.3, 0.0), 0.012, 0.0, 1u);
        R v14 = R.opUnion(v4, v9);
        R v15 = R.opUnion(v14, v12);
        R v16 = R.opUnion(v15, v13);
        float3 p17 = p - float3(0.0, 0.375, 0.0);
        float3 p18 = repeatCentered(p17, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        R v19 = sdfCylinder<R>(p18, 0.011, 0.07, 0.002, 2u);
        float3 p20 = p - float3(0.0, 0.452, 0.0);
        float3 p21 = repeatCentered(p20, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        Frame f22 = revolved(p21, 0.0);
        R v23 = sdfEgg<R>(f22.p, 0.006, 0.0012, 3u);
        R v24 = f22.apply(v23);
        R v25 = R.opUnion(v16, v19);
        R v26 = R.opUnion(v25, v24);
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
