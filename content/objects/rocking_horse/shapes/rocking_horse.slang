// Generated from rocking_horse.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rocker" 2 "wood" 3 "mane" 4 "saddle" (0 unused).
import sdf;

public struct SealRockingHorse : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(1.5 + 0.025), 0.0));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 180.0));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.015), float3(b1.hi.xy, 0.015));
        Aabb b3 = b2.moved(float3(0.0, 1.52, 0.14));
        Aabb b4 = b3.mirrored(false, false, true);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.3));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 0.65, 0.6), b5.hi * float3(1.0, 0.65, 0.6)), max(b5.lo * float3(1.0, 0.65, 0.6), b5.hi * float3(1.0, 0.65, 0.6)));
        Aabb b7 = b6.moved(float3(0.0, 0.48, 0.0));
        Aabb b8 = Aabb(min(min(float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0)), float3(0.36, 0.75, 0.0)), max(max(float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0)), float3(0.36, 0.75, 0.0))).grown(float3(max(0.08, 0.07)));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.08));
        Aabb b10 = Aabb(min(b9.lo * float3(1.6, 0.8, 0.7), b9.hi * float3(1.6, 0.8, 0.7)), max(b9.lo * float3(1.6, 0.8, 0.7), b9.hi * float3(1.6, 0.8, 0.7)));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b12 = b11.moved(float3(0.42, 0.75, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(max(0.02, 0.0), 0.035, max(0.02, 0.0)));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), -10.0));
        Aabb b15 = b14.moved(float3(0.33, 0.85, 0.035));
        Aabb b16 = b15.mirrored(false, false, true);
        Aabb b17 = Aabb.around(float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035);
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = Aabb.around(float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012);
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b7.join(b8);
        Aabb b23 = b22.join(b12);
        Aabb b24 = b23.join(b16);
        Aabb b25 = b24.join(b19);
        Aabb b26 = b25.join(b21);
        Aabb b27 = Aabb(min(min(float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0)), float3(0.33, 0.84, 0.0)), max(max(float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0)), float3(0.33, 0.84, 0.0))).grown(float3(max(0.025, 0.02)));
        Aabb b28 = Aabb(min(min(float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0)), float3(-0.42, 0.3, 0.0)), max(max(float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0)), float3(-0.42, 0.3, 0.0))).grown(float3(max(0.03, 0.01)));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.16));
        Aabb b30 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b31 = overlap(b29, b30);
        Aabb b32 = Aabb(min(b31.lo * float3(1.0, 0.35, 1.0), b31.hi * float3(1.0, 0.35, 1.0)), max(b31.lo * float3(1.0, 0.35, 1.0), b31.hi * float3(1.0, 0.35, 1.0)));
        Aabb b33 = b32.moved(float3(0.0, 0.67, 0.0));
        Aabb b34 = b4.join(b26);
        Aabb b35 = b34.join(b27);
        Aabb b36 = b35.join(b28);
        Aabb b37 = b36.join(b33);
        return b37;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p1 = f0.p - float3(0.0, 1.52, 0.14);
        Extrusion e2 = extruded(p1, 0.015);
        Frame f3 = rotatedZ(e2.p, 180.0);
        R v4 = sdfArc<R>(f3.p, 1.5, 44.0, 0.025, 1u);
        R v5 = f3.apply(v4);
        R v6 = e2.apply(v5);
        R v7 = f0.apply(v6);
        float3 p8 = p - float3(0.0, 0.48, 0.0);
        Frame f9 = scaledUneven(p8, float3(1.0, 0.65, 0.6));
        R v10 = sdfSphere<R>(f9.p, 0.3, 2u);
        R v11 = f9.apply(v10);
        R v12 = sdfCurve<R>(p, float3(0.22, 0.55, 0.0), float3(0.32, 0.68, 0.0), float3(0.36, 0.75, 0.0), 0.08, 0.07, 2u);
        float3 p13 = p - float3(0.42, 0.75, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), -30.0);
        Frame f15 = scaledUneven(f14.p, float3(1.6, 0.8, 0.7));
        R v16 = sdfSphere<R>(f15.p, 0.08, 2u);
        R v17 = f15.apply(v16);
        R v18 = f14.apply(v17);
        Frame f19 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p20 = f19.p - float3(0.33, 0.85, 0.035);
        Frame f21 = rotated(p20, float3(0.0, 0.0, 1.0), -10.0);
        R v22 = sdfCone<R>(f21.p, 0.035, 0.02, 0.0, 2u);
        R v23 = f21.apply(v22);
        R v24 = f19.apply(v23);
        Frame f25 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f26 = mirrorAcross(f25.p, float3(0.0, 0.0, 1.0));
        R v27 = sdfCylinder<R>(f26.p, float3(0.18, 0.4, 0.1), float3(0.3, 0.06, 0.14), 0.035, 0.015, 2u);
        R v28 = f26.apply(v27);
        R v29 = f25.apply(v28);
        Frame f30 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v31 = sdfCylinder<R>(f30.p, float3(0.37, 0.75, 0.0), float3(0.37, 0.75, 0.09), 0.012, 0.0, 2u);
        R v32 = f30.apply(v31);
        R v33 = R.opUnion(v11, v12);
        R v34 = R.opUnion(v33, v18);
        R v35 = R.opUnion(v34, v24);
        R v36 = R.opUnion(v35, v29);
        R v37 = R.opUnion(v36, v32);
        R v38 = sdfCurve<R>(p, float3(0.2, 0.65, 0.0), float3(0.27, 0.82, 0.0), float3(0.33, 0.84, 0.0), 0.025, 0.02, 3u);
        R v39 = sdfCurve<R>(p, float3(-0.28, 0.5, 0.0), float3(-0.42, 0.48, 0.0), float3(-0.42, 0.3, 0.0), 0.03, 0.01, 3u);
        float3 p40 = p - float3(0.0, 0.67, 0.0);
        Frame f41 = scaledUneven(p40, float3(1.0, 0.35, 1.0));
        R v42 = sdfSphere<R>(f41.p, 0.16, 4u);
        R v43 = sdfPlane<R>(f41.p, float3(0.0, -1.0, 0.0), 0.0, 4u);
        R v44 = R.opIntersect(v42, v43);
        R v45 = f41.apply(v44);
        R v46 = R.opUnion(v7, v37);
        R v47 = R.opUnion(v46, v38);
        R v48 = R.opUnion(v47, v39);
        R v49 = R.opUnion(v48, v45);
        return v49;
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
