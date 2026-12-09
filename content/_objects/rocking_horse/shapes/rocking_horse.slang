// Generated from rocking_horse.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rocker" 2 "wood" 3 "mane" 4 "saddle" (0 unused).
import sdf;

public struct SlimeRockingHorse : IShape {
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
        float3 c9 = float3(0.22, 0.55, 0.0);
        float3 c10 = float3(0.32, 0.68, 0.0);
        float3 c11 = float3(0.36, 0.75, 0.0);
        Aabb b12 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0));
        Aabb b13 = b12.grown(float3((0.08 * max(1.0, 0.875))));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b15 = Aabb(min(b14.lo * float3(1.6, 0.8, 0.7), b14.hi * float3(1.6, 0.8, 0.7)), max(b14.lo * float3(1.6, 0.8, 0.7), b14.hi * float3(1.6, 0.8, 0.7)));
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b17 = b16.moved(float3(0.42, 0.75, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(max(0.02, 0.0), 0.035, max(0.02, 0.0)));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), -10.0));
        Aabb b20 = b19.moved(float3(0.33, 0.85, 0.035));
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = Aabb.around(float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035);
        Aabb b23 = b22.mirrored(true, false, false);
        Aabb b24 = b23.mirrored(false, false, true);
        Aabb b25 = Aabb.around(float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012);
        Aabb b26 = b25.mirrored(false, false, true);
        Aabb b27 = b8.join(b13);
        Aabb b28 = b27.join(b17);
        Aabb b29 = b28.join(b21);
        Aabb b30 = b29.join(b24);
        Aabb b31 = b30.join(b26);
        float3 c32 = float3(0.2, 0.65, 0.0);
        float3 c33 = float3(0.27, 0.82, 0.0);
        float3 c34 = float3(0.33, 0.84, 0.0);
        Aabb b35 = Aabb.around(c32, c34, 0.0).join(Aabb.around(c33, c33, 0.0));
        Aabb b36 = b35.grown(float3((0.025 * max(1.0, 0.8))));
        float3 c37 = float3(-0.28, 0.5, 0.0);
        float3 c38 = float3(-0.42, 0.48, 0.0);
        float3 c39 = float3(-0.42, 0.3, 0.0);
        Aabb b40 = Aabb.around(c37, c39, 0.0).join(Aabb.around(c38, c38, 0.0));
        Aabb b41 = b40.grown(float3((0.03 * max(1.0, 0.3333))));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.16));
        Aabb b43 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b44 = overlap(b42, b43);
        Aabb b45 = Aabb(min(b44.lo * float3(1.0, 0.35, 1.0), b44.hi * float3(1.0, 0.35, 1.0)), max(b44.lo * float3(1.0, 0.35, 1.0), b44.hi * float3(1.0, 0.35, 1.0)));
        Aabb b46 = b45.moved(float3(0.0, 0.67, 0.0));
        Aabb b47 = b5.join(b31);
        Aabb b48 = b47.join(b36);
        Aabb b49 = b48.join(b41);
        Aabb b50 = b49.join(b46);
        return b50;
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
        float3 q14 = p;
        float3 c15 = float3(0.22, 0.55, 0.0);
        float3 c16 = float3(0.32, 0.68, 0.0);
        float3 c17 = float3(0.36, 0.75, 0.0);
        CurveHit h18 = CurveHit.start();
        h18 = no_diff(curveQuadratic(h18, q14, c15, c16, c17));
        R v19 = sdfWire<R>(q14, h18, 0.08, 0.08 * 0.875, 2u);
        float3 p20 = p - float3(0.42, 0.75, 0.0);
        Frame f21 = rotated(p20, float3(0.0, 0.0, 1.0), -30.0);
        Frame f22 = scaledUneven(f21.p, float3(1.6, 0.8, 0.7));
        R v23 = sdfSphere<R>(f22.p, 0.08, 2u);
        R v24 = f22.apply(v23);
        R v25 = f21.apply(v24);
        Frame f26 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p27 = f26.p - float3(0.33, 0.85, 0.035);
        Frame f28 = rotated(p27, float3(0.0, 0.0, 1.0), -10.0);
        R v29 = sdfCone<R>(f28.p, 0.035, 0.02, 0.0, 2u);
        R v30 = f28.apply(v29);
        R v31 = f26.apply(v30);
        Frame f32 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f33 = mirrorAcross(f32.p, float3(0.0, 0.0, 1.0));
        R v34 = sdfCylinder<R>(f33.p, float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035, 0.015, 2u);
        R v35 = f33.apply(v34);
        R v36 = f32.apply(v35);
        Frame f37 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v38 = sdfCylinder<R>(f37.p, float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012, 0.0, 2u);
        R v39 = f37.apply(v38);
        R v40 = R.opUnion(v13, v19);
        R v41 = R.opUnion(v40, v25);
        R v42 = R.opUnion(v41, v31);
        R v43 = R.opUnion(v42, v36);
        R v44 = R.opUnion(v43, v39);
        float3 q45 = p;
        float3 c46 = float3(0.2, 0.65, 0.0);
        float3 c47 = float3(0.27, 0.82, 0.0);
        float3 c48 = float3(0.33, 0.84, 0.0);
        CurveHit h49 = CurveHit.start();
        h49 = no_diff(curveQuadratic(h49, q45, c46, c47, c48));
        R v50 = sdfWire<R>(q45, h49, 0.025, 0.025 * 0.8, 3u);
        float3 q51 = p;
        float3 c52 = float3(-0.28, 0.5, 0.0);
        float3 c53 = float3(-0.42, 0.48, 0.0);
        float3 c54 = float3(-0.42, 0.3, 0.0);
        CurveHit h55 = CurveHit.start();
        h55 = no_diff(curveQuadratic(h55, q51, c52, c53, c54));
        R v56 = sdfWire<R>(q51, h55, 0.03, 0.03 * 0.3333, 3u);
        float3 p57 = p - float3(0.0, 0.67, 0.0);
        Frame f58 = scaledUneven(p57, float3(1.0, 0.35, 1.0));
        R v59 = sdfSphere<R>(f58.p, 0.16, 4u);
        R v60 = sdfPlane<R>(f58.p, float3(0.0, -1.0, 0.0), 0.0, 4u);
        R v61 = R.opIntersect(v59, v60);
        R v62 = f58.apply(v61);
        R v63 = R.opUnion(v9, v44);
        R v64 = R.opUnion(v63, v50);
        R v65 = R.opUnion(v64, v56);
        R v66 = R.opUnion(v65, v62);
        return v66;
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
