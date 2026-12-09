// Generated from retro_radio.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "cloth" 3 "fret" 4 "dial" 5 "knob" (0 unused).
import sdf;

public struct SlimeRetroRadio : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.2, 0.1), 0.0));
        Aabb b1 = b0.moved(float3(float2(0.0, -0.04), 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.2, 0.14), 0.0));
        Aabb b3 = b1.join(b2);
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.09), float3(b3.hi.xy, 0.09));
        Aabb b5 = b4.moved(float3(0.0, 0.14, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(float2(0.13, 0.075), 0.0));
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.002), float3(b6.hi.xy, 0.002));
        Aabb b8 = b7.moved(float3(0.0, 0.17, 0.077));
        Aabb b9 = Aabb.centered(float3(0.0), float3(float2(0.128, 0.073), 0.0));
        Aabb b10 = b9.grown(float3(0.0025));
        Aabb b11 = Aabb(float3(b10.lo.xy, -0.003), float3(b10.hi.xy, 0.003));
        Aabb b12 = Aabb.centered(float3(0.0), float3(float2(0.13, 0.075), 0.0));
        Aabb b13 = Aabb(float3(b12.lo.xy, -0.002), float3(b12.hi.xy, 0.002));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.003, 0.1, 0.002));
        Aabb b15 = b14.grown(float3(0.026, 0.0, 0.0) * (float3(9.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b16 = overlap(b13, b15);
        Aabb b17 = b11.join(b16);
        Aabb b18 = b17.moved(float3(0.0, 0.17, 0.082));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.09, 0.0175, 0.003));
        Aabb b20 = b19.moved(float3(0.0, 0.05, 0.092));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.02, 0.01, 0.02));
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b23 = b22.moved(float3(0.15, 0.05, 0.095));
        Aabb b24 = b23.mirrored(true, false, false);
        Aabb b25 = b5.join(b8);
        Aabb b26 = b25.join(b18);
        Aabb b27 = b26.join(b20);
        Aabb b28 = b27.join(b24);
        return b28;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.14, 0.0);
        Extrusion e1 = extruded(p0, 0.09);
        float3 p2 = e1.p - float3(float2(0.0, -0.04), 0.0);
        R v3 = sdfRectangle<R>(p2, float2(0.2, 0.1), 0.0, 1u);
        R v4 = sdfEllipse<R>(e1.p, float2(0.2, 0.14), 1u);
        R v5 = R.opUnion(v3, v4);
        R v6 = e1.apply(v5);
        float3 p7 = p - float3(0.0, 0.17, 0.09);
        Extrusion e8 = extruded(p7, 0.015);
        R v9 = sdfEllipse<R>(e8.p, float2(0.13, 0.075), 1u);
        R v10 = e8.apply(v9);
        R v11 = R.opSubtract(v6, v10);
        float3 p12 = p - float3(0.0, 0.17, 0.077);
        Extrusion e13 = extruded(p12, 0.002);
        R v14 = sdfEllipse<R>(e13.p, float2(0.13, 0.075), 2u);
        R v15 = e13.apply(v14);
        float3 p16 = p - float3(0.0, 0.17, 0.082);
        Extrusion e17 = extruded(p16, 0.003);
        R v18 = sdfEllipse<R>(e17.p, float2(0.128, 0.073), 3u);
        R v19 = onion(v18, 0.0025);
        R v20 = e17.apply(v19);
        Extrusion e21 = extruded(p16, 0.002);
        R v22 = sdfEllipse<R>(e21.p, float2(0.13, 0.075), 3u);
        R v23 = e21.apply(v22);
        float3 p24 = repeatCentered(p16, float3(0.026, 0.0, 0.0), float3(9.0, 1.0, 1.0));
        R v25 = sdfBox<R>(p24, float3(0.003, 0.1, 0.002), 0.0, 3u);
        R v26 = R.opIntersect(v23, v25);
        R v27 = R.opUnion(v20, v26);
        float3 p28 = p - float3(0.0, 0.05, 0.092);
        R v29 = sdfBox<R>(p28, float3(0.09, 0.0175, 0.003), 0.003, 4u);
        Frame f30 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p31 = f30.p - float3(0.15, 0.05, 0.095);
        Frame f32 = rotated(p31, float3(1.0, 0.0, 0.0), 90.0);
        R v33 = sdfCylinder<R>(f32.p, 0.02, 0.01, 0.004, 5u);
        R v34 = f32.apply(v33);
        R v35 = f30.apply(v34);
        R v36 = R.opUnion(v11, v15);
        R v37 = R.opUnion(v36, v27);
        R v38 = R.opUnion(v37, v29);
        R v39 = R.opUnion(v38, v35);
        return v39;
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
