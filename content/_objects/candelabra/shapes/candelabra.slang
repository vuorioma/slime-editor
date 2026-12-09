// Generated from candelabra.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "wax" 3 "flame" (0 unused).
import sdf;

public struct SlimeCandelabra : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.03, 0.05), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.012, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.09, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.03, 0.05), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.02, 0.2), 0.0)), float3(float2(0.012, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 0.0));
        float3 c4 = float3(0.0, 0.22, 0.0);
        float3 c5 = float3(0.2, 0.18, 0.0);
        float3 c6 = float3(0.2, 0.3, 0.0);
        Aabb b7 = Aabb.around(c4, c6, 0.0).join(Aabb.around(c5, c5, 0.0));
        Aabb b8 = b7.grown(float3((0.008 * max(1.0, 1.0))));
        float3 c9 = float3(0.0, 0.24, 0.0);
        float3 c10 = float3(0.11, 0.22, 0.0);
        float3 c11 = float3(0.11, 0.32, 0.0);
        Aabb b12 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0));
        Aabb b13 = b12.grown(float3((0.007 * max(1.0, 1.0))));
        Aabb b14 = b8.join(b13);
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.025, 0.005, 0.025));
        Aabb b17 = b16.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b18 = b17.moved(float3(0.0, 0.3, 0.0));
        Aabb b19 = Aabb.around(float3(0.0, 0.25, 0.0), float3(0.0, 0.3, 0.0), 0.012);
        Aabb b20 = b3.join(b15);
        Aabb b21 = b20.join(b18);
        Aabb b22 = b21.join(b19);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.011, 0.07, 0.011));
        Aabb b24 = b23.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b25 = b24.moved(float3(0.0, 0.375, 0.0));
        Aabb b26 = Aabb(float3(-0.006, -0.006, 0.0), float3(0.006, 1.7320508 * (0.006 - 0.0012) + 0.0012, 0.0));
        float r27 = max(abs(b26.lo.x + 0.0), abs(b26.hi.x + 0.0));
        Aabb b28 = Aabb(float3(-r27, b26.lo.y, -r27), float3(r27, b26.hi.y, r27));
        Aabb b29 = b28.grown(float3(0.1, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b30 = b29.moved(float3(0.0, 0.452, 0.0));
        Aabb b31 = b22.join(b25);
        Aabb b32 = b31.join(b30);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0, 0.0);
        Frame f1 = revolved(p0, 0.0);
        float2 corners2[8] = { float2(0.0, 0.0), float2(0.09, 0.0), float2(0.08, 0.02), float2(0.03, 0.05), float2(0.015, 0.1), float2(0.02, 0.2), float2(0.012, 0.25), float2(0.0, 0.25) };
        R v3 = sdfPolygon<R, 8>(f1.p, corners2, 1u);
        R v4 = f1.apply(v3);
        Frame f5 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 q6 = f5.p;
        float3 c7 = float3(0.0, 0.22, 0.0);
        float3 c8 = float3(0.2, 0.18, 0.0);
        float3 c9 = float3(0.2, 0.3, 0.0);
        CurveHit h10 = CurveHit.start();
        h10 = no_diff(curveQuadratic(h10, q6, c7, c8, c9));
        R v11 = sdfWire<R>(q6, h10, 0.008, 0.008 * 1.0, 1u);
        float3 q12 = f5.p;
        float3 c13 = float3(0.0, 0.24, 0.0);
        float3 c14 = float3(0.11, 0.22, 0.0);
        float3 c15 = float3(0.11, 0.32, 0.0);
        CurveHit h16 = CurveHit.start();
        h16 = no_diff(curveQuadratic(h16, q12, c13, c14, c15));
        R v17 = sdfWire<R>(q12, h16, 0.007, 0.007 * 1.0, 1u);
        R v18 = R.opUnion(v11, v17);
        R v19 = f5.apply(v18);
        float3 p20 = p - float3(0.0, 0.3, 0.0);
        float3 p21 = repeatCentered(p20, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        R v22 = sdfCylinder<R>(p21, 0.025, 0.005, 0.004, 1u);
        R v23 = sdfCylinder<R>(p, float3(0.0, 0.25, 0.0), float3(0.0, 0.3, 0.0), 0.012, 0.0, 1u);
        R v24 = R.opUnion(v4, v19);
        R v25 = R.opUnion(v24, v22);
        R v26 = R.opUnion(v25, v23);
        float3 p27 = p - float3(0.0, 0.375, 0.0);
        float3 p28 = repeatCentered(p27, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        R v29 = sdfCylinder<R>(p28, 0.011, 0.07, 0.002, 2u);
        float3 p30 = p - float3(0.0, 0.452, 0.0);
        float3 p31 = repeatCentered(p30, float3(0.1, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        Frame f32 = revolved(p31, 0.0);
        R v33 = sdfEgg<R>(f32.p, 0.006, 0.0012, 3u);
        R v34 = f32.apply(v33);
        R v35 = R.opUnion(v26, v29);
        R v36 = R.opUnion(v35, v34);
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
