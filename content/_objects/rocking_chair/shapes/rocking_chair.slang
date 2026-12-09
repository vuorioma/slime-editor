// Generated from rocking_chair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" (0 unused).
import sdf;

public struct SlimeRockingChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.2, 1.2, 0.0));
        Aabb b1 = b0.grown(float3((0.02 * max(1.0, 1.0)), (0.02 * max(1.0, 1.0)), 0.0));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 180.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.015), float3(b2.hi.xy, 0.015));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b5 = b4.moved(float3(0.0, 1.22, 0.0));
        Aabb b6 = b5.moved(float3(0.26, 0.0, 0.0));
        Aabb b7 = Aabb.around(float3(0.26, 0.03, 0.22), float3(0.25, 0.42, 0.2), 0.018);
        Aabb b8 = Aabb.around(float3(0.26, 0.03, -0.2), float3(0.25, 0.42, -0.2), 0.018);
        Aabb b9 = Aabb.around(float3(0.25, 0.42, 0.2), float3(0.26, 0.64, 0.2), 0.015);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.03, 0.0125, 0.25));
        Aabb b11 = b10.moved(float3(0.27, 0.65, 0.0));
        Aabb b12 = Aabb.around(float3(0.25, 0.42, -0.2), float3(0.24, 1.02, -0.34), 0.02);
        Aabb b13 = b6.join(b7);
        Aabb b14 = b13.join(b8);
        Aabb b15 = b14.join(b9);
        Aabb b16 = b15.join(b11);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.26, 0.0175, 0.23));
        Aabb b20 = b19.moved(float3(0.0, 0.44, 0.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.009, 0.29, 0.009));
        Aabb b22 = b21.grown(float3(0.07, 0.0, 0.0) * (float3(7.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b23 = b22.turned(rotationAbout(float3(1.0, 0.0, 0.0), -13.0));
        Aabb b24 = b23.moved(float3(0.0, 0.73, -0.27));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.26, 0.03, 0.015));
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), -13.0));
        Aabb b27 = b26.moved(float3(0.0, 1.02, -0.34));
        Aabb b28 = b18.join(b20);
        Aabb b29 = b28.join(b24);
        Aabb b30 = b29.join(b27);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.26, 0.0, 0.0);
        float3 p2 = p1 - float3(0.0, 1.22, 0.0);
        Frame f3 = rotated(p2, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e4 = extruded(f3.p, 0.015);
        Frame f5 = rotatedZ(e4.p, 180.0);
        float3 q6 = float3((f5.p).xy, 0.0);
        CurveHit h7 = CurveHit.start();
        h7 = no_diff(curveArc(h7, q6, float3(0.0), 1.2, 69.0, 111.0));
        R v8 = sdfStroke<R>(q6, h7, 0.02, 0.02 * 1.0, 1u);
        R v9 = f5.apply(v8);
        R v10 = e4.apply(v9);
        R v11 = f3.apply(v10);
        R v12 = sdfCylinder<R>(f0.p, float3(0.26, 0.03, 0.22), float3(0.25, 0.42, 0.2), 0.018, 0.004, 1u);
        R v13 = sdfCylinder<R>(f0.p, float3(0.26, 0.03, -0.2), float3(0.25, 0.42, -0.2), 0.018, 0.004, 1u);
        R v14 = sdfCylinder<R>(f0.p, float3(0.25, 0.42, 0.2), float3(0.26, 0.64, 0.2), 0.015, 0.004, 1u);
        float3 p15 = f0.p - float3(0.27, 0.65, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.03, 0.0125, 0.25), 0.008, 1u);
        R v17 = sdfCylinder<R>(f0.p, float3(0.25, 0.42, -0.2), float3(0.24, 1.02, -0.34), 0.02, 0.004, 1u);
        R v18 = R.opUnion(v11, v12);
        R v19 = R.opUnion(v18, v13);
        R v20 = R.opUnion(v19, v14);
        R v21 = R.opUnion(v20, v16);
        R v22 = R.opUnion(v21, v17);
        R v23 = f0.apply(v22);
        float3 p24 = p - float3(0.0, 0.44, 0.0);
        R v25 = sdfBox<R>(p24, float3(0.26, 0.0175, 0.23), 0.01, 1u);
        float3 p26 = p - float3(0.0, 0.73, -0.27);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), -13.0);
        float3 p28 = repeatCentered(f27.p, float3(0.07, 0.0, 0.0), float3(7.0, 1.0, 1.0));
        R v29 = sdfCylinder<R>(p28, 0.009, 0.29, 0.003, 1u);
        R v30 = f27.apply(v29);
        float3 p31 = p - float3(0.0, 1.02, -0.34);
        Frame f32 = rotated(p31, float3(1.0, 0.0, 0.0), -13.0);
        R v33 = sdfBox<R>(f32.p, float3(0.26, 0.03, 0.015), 0.01, 1u);
        R v34 = f32.apply(v33);
        R v35 = R.opUnion(v23, v25);
        R v36 = R.opUnion(v35, v30);
        R v37 = R.opUnion(v36, v34);
        return v37;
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
