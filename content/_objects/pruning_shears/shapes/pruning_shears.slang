// Generated from pruning_shears.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "grip" (0 unused).
import sdf;

public struct SlimePruningShears : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.03, 0.0125), 0.0));
        Aabb b1 = b0.moved(float3(float2(0.03, 0.0), 0.0));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), -8.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.0025), float3(b2.hi.xy, 0.0025));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b6 = b5.moved(float3(float2(0.028, 0.0), 0.0));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 0.0, 1.0), 10.0));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.0025), float3(b7.hi.xy, 0.0025));
        Aabb b9 = b8.moved(float3(0.0, 0.0, 0.006));
        Aabb b10 = Aabb.around(float3(0.0, 0.0, -0.008), float3(0.0, 0.0, 0.012), 0.006);
        Aabb b11 = b10.moved(float3(0.0, 0.0, 0.003));
        Aabb b12 = b4.join(b9);
        Aabb b13 = b12.join(b11);
        float3 c14 = float3(-0.005, 0.005, 0.0);
        float3 c15 = float3(-0.06, 0.02, 0.0);
        float3 c16 = float3(-0.14, 0.022, 0.0);
        Aabb b17 = Aabb.around(c14, c16, 0.0).join(Aabb.around(c15, c15, 0.0));
        Aabb b18 = b17.grown(float3((0.007 * max(1.0, 1.286))));
        float3 c19 = float3(-0.005, -0.005, 0.006);
        float3 c20 = float3(-0.06, -0.02, 0.006);
        float3 c21 = float3(-0.14, -0.026, 0.006);
        Aabb b22 = Aabb.around(c19, c21, 0.0).join(Aabb.around(c20, c20, 0.0));
        Aabb b23 = b22.grown(float3((0.007 * max(1.0, 1.286))));
        Aabb b24 = b18.join(b23);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.005 + 6e-04, 0.003, 0.005 + 6e-04));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b27 = b26.moved(float3(-0.035, 0.0, 0.003));
        Aabb b28 = b13.join(b24);
        Aabb b29 = b28.join(b27);
        Aabb b30 = b29.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b31 = b30.moved(float3(0.0, 0.012, 0.0));
        return b31;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Frame f2 = rotated(f1.p, float3(0.0, 0.0, 1.0), 0.0);
        Extrusion e3 = extruded(f2.p, 0.0025);
        Frame f4 = rotatedZ(e3.p, -8.0);
        float3 p5 = f4.p - float3(float2(0.03, 0.0), 0.0);
        R v6 = sdfLens<R>(p5, 0.03, 0.0125, 1u);
        R v7 = f4.apply(v6);
        R v8 = e3.apply(v7);
        R v9 = f2.apply(v8);
        float3 p10 = f1.p - float3(0.0, 0.0, 0.006);
        Extrusion e11 = extruded(p10, 0.0025);
        Frame f12 = rotatedZ(e11.p, 10.0);
        float3 p13 = f12.p - float3(float2(0.028, 0.0), 0.0);
        R v14 = sdfMoon<R>(p13, 0.02, 0.016, 0.012, 1u);
        R v15 = f12.apply(v14);
        R v16 = e11.apply(v15);
        float3 p17 = f1.p - float3(0.0, 0.0, 0.003);
        R v18 = sdfCylinder<R>(p17, float3(0.0, 0.0, -0.008), float3(0.0, 0.0, 0.012), 0.006, 0.0, 1u);
        R v19 = R.opUnion(v9, v16);
        R v20 = R.opUnion(v19, v18);
        float3 q21 = f1.p;
        float3 c22 = float3(-0.005, 0.005, 0.0);
        float3 c23 = float3(-0.06, 0.02, 0.0);
        float3 c24 = float3(-0.14, 0.022, 0.0);
        CurveHit h25 = CurveHit.start();
        h25 = no_diff(curveQuadratic(h25, q21, c22, c23, c24));
        R v26 = sdfWire<R>(q21, h25, 0.007, 0.007 * 1.286, 2u);
        float3 q27 = f1.p;
        float3 c28 = float3(-0.005, -0.005, 0.006);
        float3 c29 = float3(-0.06, -0.02, 0.006);
        float3 c30 = float3(-0.14, -0.026, 0.006);
        CurveHit h31 = CurveHit.start();
        h31 = no_diff(curveQuadratic(h31, q27, c28, c29, c30));
        R v32 = sdfWire<R>(q27, h31, 0.007, 0.007 * 1.286, 2u);
        R v33 = R.opUnion(v26, v32);
        float3 p34 = f1.p - float3(-0.035, 0.0, 0.003);
        Frame f35 = rotated(p34, float3(0.0, 0.0, 1.0), 90.0);
        R v36 = sdfHelix<R>(f35.p, 0.005, 0.03, 0.003, 6e-04, 1u);
        R v37 = f35.apply(v36);
        R v38 = R.opUnion(v20, v33);
        R v39 = R.opUnion(v38, v37);
        R v40 = f1.apply(v39);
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
