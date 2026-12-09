// Generated from bistro_chair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" (0 unused).
import sdf;

public struct SlimeBistroChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.2, 0.0075, 0.2));
        Aabb b1 = b0.moved(float3(0.0, 0.45, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.2 + 0.008, 0.008, 0.2 + 0.008));
        Aabb b3 = b2.moved(float3(0.0, 0.44, 0.0));
        Aabb b4 = Aabb.around(float3(0.13, 0.44, 0.13), float3(0.2, 0.0, 0.2), 0.012);
        Aabb b5 = b4.mirrored(true, false, false);
        Aabb b6 = b5.mirrored(false, false, true);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.21 + 0.005, 0.005, 0.21 + 0.005));
        Aabb b8 = b7.moved(float3(0.0, 0.18, 0.0));
        float3 c9 = float3(0.16, 0.44, -0.12);
        float3 c10 = float3(0.18, 0.82, -0.2);
        float3 c11 = float3(0.0, 0.86, -0.24);
        Aabb b12 = Aabb.around(c9, c10, 0.0).join(Aabb.around(c10, c11, 0.0));
        Aabb b13 = b12.grown(float3((0.012 * max(1.0, 1.0))));
        Aabb b14 = b13.mirrored(true, false, false);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.3 + 0.004, 0.025, 0.3 + 0.004));
        Aabb b16 = b15.moved(float3(0.0, 0.0, 0.05));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.18, 0.03, 0.1));
        Aabb b18 = b17.moved(float3(0.0, 0.0, -0.2));
        Aabb b19 = overlap(b16, b18);
        Aabb b20 = b19.grown(float3(0.0, 0.09, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b21 = b20.moved(float3(0.0, 0.66, 0.0));
        Aabb b22 = b1.join(b3);
        Aabb b23 = b22.join(b6);
        Aabb b24 = b23.join(b8);
        Aabb b25 = b24.join(b14);
        Aabb b26 = b25.join(b21);
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.19, 0.004, 0.19));
        Aabb b28 = b27.moved(float3(0.0, 0.452, 0.0));
        Aabb b29 = b26.join(b28);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.45, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.2, 0.0075, 0.005, 1u);
        float3 p2 = p - float3(0.0, 0.44, 0.0);
        R v3 = sdfTorus<R>(p2, 0.2, 0.008, 1u);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f5 = mirrorAcross(f4.p, float3(0.0, 0.0, 1.0));
        R v6 = sdfCylinder<R>(f5.p, float3(0.13, 0.44, 0.13), float3(0.2, 0.0, 0.2), 0.012, 0.004, 1u);
        R v7 = f5.apply(v6);
        R v8 = f4.apply(v7);
        float3 p9 = p - float3(0.0, 0.18, 0.0);
        R v10 = sdfTorus<R>(p9, 0.21, 0.005, 1u);
        Frame f11 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 q12 = f11.p;
        float3 c13 = float3(0.16, 0.44, -0.12);
        float3 c14 = float3(0.18, 0.82, -0.2);
        float3 c15 = float3(0.0, 0.86, -0.24);
        CurveHit h16 = CurveHit.start();
        h16 = no_diff(curveLine(h16, q12, c13, c14));
        h16 = no_diff(curveLine(h16, q12, c14, c15));
        R v17 = sdfWire<R>(q12, h16, 0.012, 0.012 * 1.0, 1u);
        R v18 = f11.apply(v17);
        float3 p19 = p - float3(0.0, 0.66, 0.0);
        float3 p20 = repeatCentered(p19, float3(0.0, 0.09, 0.0), float3(1.0, 3.0, 1.0));
        float3 p21 = p20 - float3(0.0, 0.0, 0.05);
        R v22 = sdfTube<R>(p21, 0.3, 0.004, 0.025, 1u);
        float3 p23 = p20 - float3(0.0, 0.0, -0.2);
        R v24 = sdfBox<R>(p23, float3(0.18, 0.03, 0.1), 0.0, 1u);
        R v25 = R.opIntersect(v22, v24);
        R v26 = R.opUnion(v1, v3);
        R v27 = R.opUnion(v26, v8);
        R v28 = R.opUnion(v27, v10);
        R v29 = R.opUnion(v28, v18);
        R v30 = R.opUnion(v29, v25);
        float3 p31 = p - float3(0.0, 0.452, 0.0);
        R v32 = sdfCylinder<R>(p31, 0.19, 0.004, 0.0, 1u);
        R v33 = R.opUnion(v30, v32);
        return v33;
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
