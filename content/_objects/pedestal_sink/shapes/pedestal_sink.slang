// Generated from pedestal_sink.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "porcelain" 2 "chrome" (0 unused).
import sdf;

public struct SlimePedestalSink : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09, 0.36, 0.09));
        Aabb b1 = b0.grown(float3(0.02, 0.0, 0.0));
        Aabb b2 = Aabb(float3(b1.lo.x * max(1.0, 0.7), b1.lo.y, b1.lo.z * max(1.0, 0.7)), float3(b1.hi.x * max(1.0, 0.7), b1.hi.y, b1.hi.z * max(1.0, 0.7)));
        Aabb b3 = b2.moved(float3(0.0, 0.36, -0.02));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.18, 0.06, 0.18));
        Aabb b5 = b4.grown(float3(0.06, 0.0, 0.02));
        Aabb b6 = b5.moved(float3(0.0, 0.8, 0.0));
        Aabb b7 = b3.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.018, 0.003, 0.018));
        Aabb b9 = b8.moved(float3(0.0, 0.75, 0.03));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.02));
        Aabb b11 = b10.moved(float3(0.0, 0.88, -0.17));
        float3 c12 = float3(0.0, 0.9, -0.17);
        float3 c13 = float3(0.0, 0.98, -0.17);
        float3 c14 = float3(0.0, 0.95, -0.08);
        Aabb b15 = Aabb.around(c12, c14, 0.0).join(Aabb.around(c13, c13, 0.0));
        Aabb b16 = b15.grown(float3((0.012 * max(1.0, 0.8333))));
        Aabb b17 = Aabb.around(float3(0.0, 0.91, -0.2), float3(0.0, 0.93, -0.12), length(float2(0.01, 0.005)));
        Aabb b18 = b9.join(b11);
        Aabb b19 = b18.join(b16);
        Aabb b20 = b19.join(b17);
        Aabb b21 = b7.join(b20);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.36, -0.02);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.09, 0.36, 0.09));
        Aabb b2 = b1.grown(float3(0.02, 0.0, 0.0));
        Frame f3 = tapered(p0, 1.0, 0.7, 0.36, no_diff(taperFactor(1.0, 0.7, 0.36, length(max(abs(b2.lo.xz), abs(b2.hi.xz))))));
        float3 p4 = elongated(f3.p, float3(0.02, 0.0, 0.0));
        R v5 = sdfCylinder<R>(p4, 0.09, 0.36, 0.02, 1u);
        R v6 = f3.apply(v5);
        float3 p7 = p - float3(0.0, 0.8, 0.0);
        float3 p8 = elongated(p7, float3(0.06, 0.0, 0.02));
        R v9 = sdfCylinder<R>(p8, 0.18, 0.06, 0.03, 1u);
        float3 p10 = p - float3(0.0, 0.86, 0.03);
        Frame f11 = scaledUneven(p10, float3(1.0, 0.55, 0.85));
        R v12 = sdfSphere<R>(f11.p, 0.2, 1u);
        R v13 = f11.apply(v12);
        R v14 = R.opSubtract(v9, v13);
        R v15 = R.opUnion(v6, v14);
        float3 p16 = p - float3(0.0, 0.75, 0.03);
        R v17 = sdfCylinder<R>(p16, 0.018, 0.003, 0.0, 2u);
        float3 p18 = p - float3(0.0, 0.88, -0.17);
        R v19 = sdfCylinder<R>(p18, 0.02, 0.02, 0.006, 2u);
        float3 q20 = p;
        float3 c21 = float3(0.0, 0.9, -0.17);
        float3 c22 = float3(0.0, 0.98, -0.17);
        float3 c23 = float3(0.0, 0.95, -0.08);
        CurveHit h24 = CurveHit.start();
        h24 = no_diff(curveQuadratic(h24, q20, c21, c22, c23));
        R v25 = sdfWire<R>(q20, h24, 0.012, 0.012 * 0.8333, 2u);
        R v26 = sdfBeam<R>(p, float3(0.0, 0.91, -0.2), float3(0.0, 0.93, -0.12), float2(0.01, 0.005), 0.004, 2u);
        R v27 = R.opUnion(v17, v19);
        R v28 = R.opUnion(v27, v25);
        R v29 = R.opUnion(v28, v26);
        R v30 = R.opUnion(v15, v29);
        return v30;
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
