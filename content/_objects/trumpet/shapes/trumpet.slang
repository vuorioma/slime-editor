// Generated from trumpet.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "pearl" (0 unused).
import sdf;

public struct SlimeTrumpet : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        float3 c0 = float3(-0.24, 0.0, 0.0);
        float3 c1 = float3(0.05, 0.0, 0.0);
        Aabb b2 = Aabb.around(c0, c1, 0.0);
        Aabb b3 = b2.grown(float3((0.006 * max(1.0, 1.0))));
        Aabb b4 = Aabb.centered(float3(0.0), float3(max(0.012, 0.006), 0.01, max(0.012, 0.006)));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b6 = b5.moved(float3(-0.245, 0.0, 0.0));
        float3 c7 = float3(0.05, 0.0, 0.0);
        float3 c8 = float3(0.14, 0.0, 0.0);
        float3 c9 = float3(0.14, -0.04, 0.0);
        Aabb b10 = Aabb.around(c7, c9, 0.0).join(Aabb.around(c8, c8, 0.0));
        Aabb b11 = b10.grown(float3((0.006 * max(1.0, 1.0))));
        float3 c12 = float3(0.14, -0.04, 0.0);
        float3 c13 = float3(0.14, -0.08, 0.0);
        float3 c14 = float3(0.05, -0.08, 0.0);
        Aabb b15 = Aabb.around(c12, c14, 0.0).join(Aabb.around(c13, c13, 0.0));
        Aabb b16 = b15.grown(float3((0.006 * max(1.0, 1.0))));
        float3 c17 = float3(0.05, -0.08, 0.0);
        float3 c18 = float3(-0.1, -0.08, 0.0);
        Aabb b19 = Aabb.around(c17, c18, 0.0);
        Aabb b20 = b19.grown(float3((0.006 * max(1.0, 1.0))));
        float3 c21 = float3(-0.1, -0.08, 0.0);
        float3 c22 = float3(-0.16, -0.08, 0.0);
        float3 c23 = float3(-0.16, -0.04, 0.0);
        Aabb b24 = Aabb.around(c21, c23, 0.0).join(Aabb.around(c22, c22, 0.0));
        Aabb b25 = b24.grown(float3((0.006 * max(1.0, 1.167))));
        float3 c26 = float3(-0.16, -0.04, 0.0);
        float3 c27 = float3(-0.16, 0.04, 0.0);
        float3 c28 = float3(-0.08, 0.04, 0.0);
        Aabb b29 = Aabb.around(c26, c28, 0.0).join(Aabb.around(c27, c27, 0.0));
        Aabb b30 = b29.grown(float3((0.007 * max(1.0, 1.143))));
        float3 c31 = float3(-0.08, 0.04, 0.0);
        float3 c32 = float3(0.12, 0.04, 0.0);
        Aabb b33 = Aabb.around(c31, c32, 0.0);
        Aabb b34 = b33.grown(float3((0.008 * max(1.0, 1.0))));
        Aabb b35 = Aabb.centered(float3(0.0), float3(max(0.01, 0.06), 0.06, max(0.01, 0.06)));
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b37 = b36.moved(float3(0.17, 0.04, 0.0));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.009, 0.045, 0.009));
        Aabb b39 = b38.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b40 = b39.moved(float3(-0.04, -0.02, 0.0));
        Aabb b41 = Aabb.centered(float3(0.0), float3(0.006, 0.01, 0.006));
        Aabb b42 = b41.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b43 = b42.moved(float3(-0.04, 0.035, 0.0));
        Aabb b44 = b3.join(b6);
        Aabb b45 = b44.join(b11);
        Aabb b46 = b45.join(b16);
        Aabb b47 = b46.join(b20);
        Aabb b48 = b47.join(b25);
        Aabb b49 = b48.join(b30);
        Aabb b50 = b49.join(b34);
        Aabb b51 = b50.join(b37);
        Aabb b52 = b51.join(b40);
        Aabb b53 = b52.join(b43);
        Aabb b54 = Aabb.centered(float3(0.0), float3(0.008, 0.003, 0.008));
        Aabb b55 = b54.grown(float3(0.025, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b56 = b55.moved(float3(-0.04, 0.048, 0.0));
        Aabb b57 = b53.join(b56);
        Aabb b58 = b57.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b59 = b58.moved(float3(0.0, 0.065, 0.0));
        return b59;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.065, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        float3 q2 = f1.p;
        float3 c3 = float3(-0.24, 0.0, 0.0);
        float3 c4 = float3(0.05, 0.0, 0.0);
        CurveHit h5 = CurveHit.start();
        h5 = no_diff(curveLine(h5, q2, c3, c4));
        R v6 = sdfWire<R>(q2, h5, 0.006, 0.006 * 1.0, 1u);
        float3 p7 = f1.p - float3(-0.245, 0.0, 0.0);
        Frame f8 = rotated(p7, float3(0.0, 0.0, 1.0), 90.0);
        R v9 = sdfCone<R>(f8.p, 0.01, 0.012, 0.006, 1u);
        R v10 = f8.apply(v9);
        float3 q11 = f1.p;
        float3 c12 = float3(0.05, 0.0, 0.0);
        float3 c13 = float3(0.14, 0.0, 0.0);
        float3 c14 = float3(0.14, -0.04, 0.0);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveQuadratic(h15, q11, c12, c13, c14));
        R v16 = sdfWire<R>(q11, h15, 0.006, 0.006 * 1.0, 1u);
        float3 q17 = f1.p;
        float3 c18 = float3(0.14, -0.04, 0.0);
        float3 c19 = float3(0.14, -0.08, 0.0);
        float3 c20 = float3(0.05, -0.08, 0.0);
        CurveHit h21 = CurveHit.start();
        h21 = no_diff(curveQuadratic(h21, q17, c18, c19, c20));
        R v22 = sdfWire<R>(q17, h21, 0.006, 0.006 * 1.0, 1u);
        float3 q23 = f1.p;
        float3 c24 = float3(0.05, -0.08, 0.0);
        float3 c25 = float3(-0.1, -0.08, 0.0);
        CurveHit h26 = CurveHit.start();
        h26 = no_diff(curveLine(h26, q23, c24, c25));
        R v27 = sdfWire<R>(q23, h26, 0.006, 0.006 * 1.0, 1u);
        float3 q28 = f1.p;
        float3 c29 = float3(-0.1, -0.08, 0.0);
        float3 c30 = float3(-0.16, -0.08, 0.0);
        float3 c31 = float3(-0.16, -0.04, 0.0);
        CurveHit h32 = CurveHit.start();
        h32 = no_diff(curveQuadratic(h32, q28, c29, c30, c31));
        R v33 = sdfWire<R>(q28, h32, 0.006, 0.006 * 1.167, 1u);
        float3 q34 = f1.p;
        float3 c35 = float3(-0.16, -0.04, 0.0);
        float3 c36 = float3(-0.16, 0.04, 0.0);
        float3 c37 = float3(-0.08, 0.04, 0.0);
        CurveHit h38 = CurveHit.start();
        h38 = no_diff(curveQuadratic(h38, q34, c35, c36, c37));
        R v39 = sdfWire<R>(q34, h38, 0.007, 0.007 * 1.143, 1u);
        float3 q40 = f1.p;
        float3 c41 = float3(-0.08, 0.04, 0.0);
        float3 c42 = float3(0.12, 0.04, 0.0);
        CurveHit h43 = CurveHit.start();
        h43 = no_diff(curveLine(h43, q40, c41, c42));
        R v44 = sdfWire<R>(q40, h43, 0.008, 0.008 * 1.0, 1u);
        float3 p45 = f1.p - float3(0.17, 0.04, 0.0);
        Frame f46 = rotated(p45, float3(0.0, 0.0, 1.0), -90.0);
        R v47 = sdfCone<R>(f46.p, 0.06, 0.01, 0.06, 1u);
        R v48 = sdfCone<R>(f46.p, 0.065, 0.006, 0.057, 1u);
        R v49 = R.opSubtract(v47, v48);
        R v50 = f46.apply(v49);
        float3 p51 = f1.p - float3(-0.04, -0.02, 0.0);
        float3 p52 = repeatCentered(p51, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v53 = sdfCylinder<R>(p52, 0.009, 0.045, 0.002, 1u);
        float3 p54 = f1.p - float3(-0.04, 0.035, 0.0);
        float3 p55 = repeatCentered(p54, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v56 = sdfCylinder<R>(p55, 0.006, 0.01, 0.0, 1u);
        R v57 = R.opUnion(v6, v10);
        R v58 = R.opUnion(v57, v16);
        R v59 = R.opUnion(v58, v22);
        R v60 = R.opUnion(v59, v27);
        R v61 = R.opUnion(v60, v33);
        R v62 = R.opUnion(v61, v39);
        R v63 = R.opUnion(v62, v44);
        R v64 = R.opUnion(v63, v50);
        R v65 = R.opUnion(v64, v53);
        R v66 = R.opUnion(v65, v56);
        float3 p67 = f1.p - float3(-0.04, 0.048, 0.0);
        float3 p68 = repeatCentered(p67, float3(0.025, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v69 = sdfCylinder<R>(p68, 0.008, 0.003, 0.002, 2u);
        R v70 = R.opUnion(v66, v69);
        R v71 = f1.apply(v70);
        return v71;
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
