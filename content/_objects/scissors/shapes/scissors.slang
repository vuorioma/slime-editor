// Generated from scissors.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "grip" (0 unused).
import sdf;

public struct SlimeScissors : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.01, 0.055), 0.0));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b2 = b1.moved(float3(float2(0.055, 0.0), 0.0));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 0.0, 1.0), -7.0));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.001), float3(b3.hi.xy, 0.001));
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.01, 0.055), 0.0));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b7 = b6.moved(float3(float2(0.055, 0.0), 0.0));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 7.0));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.001), float3(b8.hi.xy, 0.001));
        Aabb b10 = b9.moved(float3(0.0, 0.0, 0.002));
        Aabb b11 = Aabb.around(float3(0.0, 0.0, -0.003), float3(0.0, 0.0, 0.005), 0.004);
        Aabb b12 = b11.moved(float3(0.0, 0.0, 0.001));
        Aabb b13 = b4.join(b10);
        Aabb b14 = b13.join(b12);
        Aabb b15 = Aabb.centered(float3(0.0), float3(float2(0.028, 0.016), 0.0));
        Aabb b16 = b15.grown(float3(0.0025));
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 0.0, 1.0), 10.0));
        Aabb b18 = b17.moved(float3(float2(-0.05, -0.018), 0.0));
        Aabb b19 = Aabb(float3(b18.lo.xy, -0.003), float3(b18.hi.xy, 0.003));
        Aabb b20 = Aabb.centered(float3(0.0), float3(float2(0.016), 0.0));
        Aabb b21 = b20.grown(float3(0.0025));
        Aabb b22 = b21.moved(float3(float2(-0.045, 0.02), 0.0));
        Aabb b23 = Aabb(float3(b22.lo.xy, -0.003), float3(b22.hi.xy, 0.003));
        float3 c24 = float3(float2(-0.025, -0.012), 0.0);
        float3 c25 = float3(float2(0.0, -0.002), 0.0);
        Aabb b26 = Aabb.around(c24, c25, 0.0);
        Aabb b27 = b26.grown(float3((0.005 * max(1.0, 1.0)), (0.005 * max(1.0, 1.0)), 0.0));
        float3 c28 = float3(float2(-0.03, 0.012), 0.0);
        float3 c29 = float3(float2(0.0, 0.002), 0.0);
        Aabb b30 = Aabb.around(c28, c29, 0.0);
        Aabb b31 = b30.grown(float3((0.005 * max(1.0, 1.0)), (0.005 * max(1.0, 1.0)), 0.0));
        Aabb b32 = b27.join(b31);
        Aabb b33 = Aabb(float3(b32.lo.xy, -0.003), float3(b32.hi.xy, 0.003));
        Aabb b34 = b19.join(b23);
        Aabb b35 = b34.join(b33);
        Aabb b36 = b14.join(b35);
        Aabb b37 = b36.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b38 = b37.moved(float3(0.0, 0.004, 0.0));
        return b38;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.004, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.001);
        Frame f3 = rotatedZ(e2.p, -7.0);
        float3 p4 = f3.p - float3(float2(0.055, 0.0), 0.0);
        Frame f5 = rotatedZ(p4, 90.0);
        R v6 = sdfLens<R>(f5.p, 0.01, 0.055, 1u);
        R v7 = f5.apply(v6);
        R v8 = f3.apply(v7);
        R v9 = e2.apply(v8);
        float3 p10 = f1.p - float3(0.0, 0.0, 0.002);
        Extrusion e11 = extruded(p10, 0.001);
        Frame f12 = rotatedZ(e11.p, 7.0);
        float3 p13 = f12.p - float3(float2(0.055, 0.0), 0.0);
        Frame f14 = rotatedZ(p13, 90.0);
        R v15 = sdfLens<R>(f14.p, 0.01, 0.055, 1u);
        R v16 = f14.apply(v15);
        R v17 = f12.apply(v16);
        R v18 = e11.apply(v17);
        float3 p19 = f1.p - float3(0.0, 0.0, 0.001);
        R v20 = sdfCylinder<R>(p19, float3(0.0, 0.0, -0.003), float3(0.0, 0.0, 0.005), 0.004, 0.0, 1u);
        R v21 = R.opUnion(v9, v18);
        R v22 = R.opUnion(v21, v20);
        Extrusion e23 = extruded(f1.p, 0.003);
        float3 p24 = e23.p - float3(float2(-0.05, -0.018), 0.0);
        Frame f25 = rotatedZ(p24, 10.0);
        R v26 = sdfEllipse<R>(f25.p, float2(0.028, 0.016), 2u);
        R v27 = onion(v26, 0.0025);
        R v28 = f25.apply(v27);
        R v29 = e23.apply(v28);
        Extrusion e30 = extruded(f1.p, 0.003);
        float3 p31 = e30.p - float3(float2(-0.045, 0.02), 0.0);
        R v32 = sdfCircle<R>(p31, 0.016, 2u);
        R v33 = onion(v32, 0.0025);
        R v34 = e30.apply(v33);
        Extrusion e35 = extruded(f1.p, 0.003);
        float3 q36 = float3((e35.p).xy, 0.0);
        float3 c37 = float3(float2(-0.025, -0.012), 0.0);
        float3 c38 = float3(float2(0.0, -0.002), 0.0);
        CurveHit h39 = CurveHit.start();
        h39 = no_diff(curveLine(h39, q36, c37, c38));
        R v40 = sdfStroke<R>(q36, h39, 0.005, 0.005 * 1.0, 2u);
        float3 q41 = float3((e35.p).xy, 0.0);
        float3 c42 = float3(float2(-0.03, 0.012), 0.0);
        float3 c43 = float3(float2(0.0, 0.002), 0.0);
        CurveHit h44 = CurveHit.start();
        h44 = no_diff(curveLine(h44, q41, c42, c43));
        R v45 = sdfStroke<R>(q41, h44, 0.005, 0.005 * 1.0, 2u);
        R v46 = R.opUnion(v40, v45);
        R v47 = e35.apply(v46);
        R v48 = R.opUnion(v29, v34);
        R v49 = R.opUnion(v48, v47);
        R v50 = R.opUnion(v22, v49);
        R v51 = f1.apply(v50);
        return v51;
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
