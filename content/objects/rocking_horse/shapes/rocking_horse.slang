// Generated from rocking_horse.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rocker" 2 "wood" 3 "mane" 4 "saddle" (0 unused).
import sdf;

public struct SealRockingHorse : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.5, 1.5, 0.0));
        Aabb b1 = b0.grown(float3((0.025 * max(1.0, 1.0)), (0.025 * max(1.0, 1.0)), 0.0));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 180.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.015), float3(b2.hi.xy, 0.015));
        Aabb b4 = b3.moved(float3(0.0, 1.52, 0.14));
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.3));
        Aabb b7 = Aabb(min(b6.lo * float3(1.0, 0.65, 0.6), b6.hi * float3(1.0, 0.65, 0.6)), max(b6.lo * float3(1.0, 0.65, 0.6), b6.hi * float3(1.0, 0.65, 0.6)));
        Aabb b8 = b7.moved(float3(0.0, 0.48, 0.0));
        Aabb b9 = Aabb(min(min(float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0)), float3(0.36, 0.75, 0.0)), max(max(float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0)), float3(0.36, 0.75, 0.0))).grown(float3(max(0.08, 0.07)));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b11 = Aabb(min(b10.lo * float3(1.6, 0.8, 0.7), b10.hi * float3(1.6, 0.8, 0.7)), max(b10.lo * float3(1.6, 0.8, 0.7), b10.hi * float3(1.6, 0.8, 0.7)));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b13 = b12.moved(float3(0.42, 0.75, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(max(0.02, 0.0), 0.035, max(0.02, 0.0)));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), -10.0));
        Aabb b16 = b15.moved(float3(0.33, 0.85, 0.035));
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = Aabb.around(float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035);
        Aabb b19 = b18.mirrored(true, false, false);
        Aabb b20 = b19.mirrored(false, false, true);
        Aabb b21 = Aabb.around(float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012);
        Aabb b22 = b21.mirrored(false, false, true);
        Aabb b23 = b8.join(b9);
        Aabb b24 = b23.join(b13);
        Aabb b25 = b24.join(b17);
        Aabb b26 = b25.join(b20);
        Aabb b27 = b26.join(b22);
        Aabb b28 = Aabb(min(min(float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0)), float3(0.33, 0.84, 0.0)), max(max(float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0)), float3(0.33, 0.84, 0.0))).grown(float3(max(0.025, 0.02)));
        Aabb b29 = Aabb(min(min(float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0)), float3(-0.42, 0.3, 0.0)), max(max(float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0)), float3(-0.42, 0.3, 0.0))).grown(float3(max(0.03, 0.01)));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.16));
        Aabb b31 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b32 = overlap(b30, b31);
        Aabb b33 = Aabb(min(b32.lo * float3(1.0, 0.35, 1.0), b32.hi * float3(1.0, 0.35, 1.0)), max(b32.lo * float3(1.0, 0.35, 1.0), b32.hi * float3(1.0, 0.35, 1.0)));
        Aabb b34 = b33.moved(float3(0.0, 0.67, 0.0));
        Aabb b35 = b5.join(b27);
        Aabb b36 = b35.join(b28);
        Aabb b37 = b36.join(b29);
        Aabb b38 = b37.join(b34);
        return b38;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p1 = f0.p - float3(0.0, 1.52, 0.14);
        Extrusion e2 = extruded(p1, 0.015);
        Frame f3 = rotatedZ(e2.p, 180.0);
        float3 q4 = float3((f3.p).xy, 0.0);
        CurveHit h5 = CurveHit.start();
        h5 = no_diff(curveArc(h5, q4, float3(0.0), 1.5, 68.0, 112.0));
        R v6 = sdfStroke<R>(q4, h5, 0.025, 0.025 * 1.0, 1u);
        R v7 = f3.apply(v6);
        R v8 = e2.apply(v7);
        R v9 = f0.apply(v8);
        float3 p10 = p - float3(0.0, 0.48, 0.0);
        Frame f11 = scaledUneven(p10, float3(1.0, 0.65, 0.6));
        R v12 = sdfSphere<R>(f11.p, 0.3, 2u);
        R v13 = f11.apply(v12);
        R v14 = sdfCurve<R>(p, float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0), float3(0.36, 0.75, 0.0), 0.08, 0.07, 2u);
        float3 p15 = p - float3(0.42, 0.75, 0.0);
        Frame f16 = rotated(p15, float3(0.0, 0.0, 1.0), -30.0);
        Frame f17 = scaledUneven(f16.p, float3(1.6, 0.8, 0.7));
        R v18 = sdfSphere<R>(f17.p, 0.08, 2u);
        R v19 = f17.apply(v18);
        R v20 = f16.apply(v19);
        Frame f21 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p22 = f21.p - float3(0.33, 0.85, 0.035);
        Frame f23 = rotated(p22, float3(0.0, 0.0, 1.0), -10.0);
        R v24 = sdfCone<R>(f23.p, 0.035, 0.02, 0.0, 2u);
        R v25 = f23.apply(v24);
        R v26 = f21.apply(v25);
        Frame f27 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f28 = mirrorAcross(f27.p, float3(0.0, 0.0, 1.0));
        R v29 = sdfCylinder<R>(f28.p, float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035, 0.015, 2u);
        R v30 = f28.apply(v29);
        R v31 = f27.apply(v30);
        Frame f32 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v33 = sdfCylinder<R>(f32.p, float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012, 0.0, 2u);
        R v34 = f32.apply(v33);
        R v35 = R.opUnion(v13, v14);
        R v36 = R.opUnion(v35, v20);
        R v37 = R.opUnion(v36, v26);
        R v38 = R.opUnion(v37, v31);
        R v39 = R.opUnion(v38, v34);
        R v40 = sdfCurve<R>(p, float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0), float3(0.33, 0.84, 0.0), 0.025, 0.02, 3u);
        R v41 = sdfCurve<R>(p, float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0), float3(-0.42, 0.3, 0.0), 0.03, 0.01, 3u);
        float3 p42 = p - float3(0.0, 0.67, 0.0);
        Frame f43 = scaledUneven(p42, float3(1.0, 0.35, 1.0));
        R v44 = sdfSphere<R>(f43.p, 0.16, 4u);
        R v45 = sdfPlane<R>(f43.p, float3(0.0, -1.0, 0.0), 0.0, 4u);
        R v46 = R.opIntersect(v44, v45);
        R v47 = f43.apply(v46);
        R v48 = R.opUnion(v9, v39);
        R v49 = R.opUnion(v48, v40);
        R v50 = R.opUnion(v49, v41);
        R v51 = R.opUnion(v50, v47);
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
