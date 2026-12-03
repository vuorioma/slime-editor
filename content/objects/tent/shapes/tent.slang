// Generated from tent.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "canvas" 2 "flap" 3 "pole" 4 "rope" (0 unused).
import sdf;

public struct SealTent : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(float3(float2(-0.8, -0.6), 0.0), float3(float2(0.8, -0.6), 0.0)), float3(float2(0.0, 0.6), 0.0)), max(max(float3(float2(-0.8, -0.6), 0.0), float3(float2(0.8, -0.6), 0.0)), float3(float2(0.0, 0.6), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -1.1), float3(b0.hi.xy, 1.1));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b3 = b2.grown(float3(0.005));
        Aabb b4 = b3.moved(float3(0.0, 0.6, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.01, 0.3, 0.07));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 1.0, 0.0), -30.0));
        Aabb b8 = b7.moved(float3(1.1, 0.3, 0.28));
        Aabb b9 = b8.mirrored(false, false, true);
        Aabb b10 = Aabb.around(float3(-1.12, 0.0, 0.0), float3(-1.12, 1.24, 0.0), 0.015);
        Aabb b11 = Aabb.around(float3(1.12, 0.0, 0.0), float3(1.12, 1.24, 0.0), 0.015);
        Aabb b12 = Aabb.around(float3(-1.12, 1.21, 0.0), float3(1.12, 1.21, 0.0), 0.012);
        Aabb b13 = b10.join(b11);
        Aabb b14 = b13.join(b12);
        Aabb b15 = Aabb.around(float3(1.12, 1.22, 0.0), float3(1.7, 0.02, 0.0), 0.004);
        Aabb b16 = Aabb.around(float3(-1.12, 1.22, 0.0), float3(-1.7, 0.02, 0.0), 0.004);
        Aabb b17 = Aabb.around(float3(0.0, 0.4, 0.55), float3(0.0, 0.02, 1.0), 0.003);
        Aabb b18 = b17.grown(float3(1.4, 0.0, 0.0) * (float3(2.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = b15.join(b16);
        Aabb b21 = b20.join(b19);
        Aabb b22 = Aabb.centered(float3(0.0), float3(max(0.01, 0.02), 0.05, max(0.01, 0.02)));
        Aabb b23 = b22.moved(float3(1.7, 0.05, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(max(0.01, 0.02), 0.05, max(0.01, 0.02)));
        Aabb b25 = b24.moved(float3(-1.7, 0.05, 0.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(max(0.01, 0.02), 0.05, max(0.01, 0.02)));
        Aabb b27 = b26.moved(float3(0.0, 0.05, 1.0));
        Aabb b28 = b27.grown(float3(1.4, 0.0, 0.0) * (float3(2.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b29 = b28.mirrored(false, false, true);
        Aabb b30 = b23.join(b25);
        Aabb b31 = b30.join(b29);
        Aabb b32 = b4.join(b9);
        Aabb b33 = b32.join(b14);
        Aabb b34 = b33.join(b21);
        Aabb b35 = b34.join(b31);
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), -90.0);
        float3 p1 = f0.p - float3(0.0, 0.6, 0.0);
        Frame f2 = rotated(p1, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e3 = extruded(f2.p, 1.1);
        R v4 = sdfTriangle<R>(e3.p, float2(-0.8, -0.6), float2(0.8, -0.6), float2(0.0, 0.6), 1u);
        R v5 = e3.apply(v4);
        R v6 = f2.apply(v5);
        R v7 = onion(v6, 0.005);
        float3 p8 = f0.p - float3(1.12, 0.33, 0.0);
        Frame f9 = rotated(p8, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e10 = extruded(f9.p, 0.05);
        R v11 = sdfTriangle<R>(e10.p, float2(-0.35, -0.34), float2(0.35, -0.34), float2(0.0, 0.45), 1u);
        R v12 = e10.apply(v11);
        R v13 = f9.apply(v12);
        R v14 = R.opSubtract(v7, v13);
        Frame f15 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p16 = f15.p - float3(1.1, 0.3, 0.28);
        Frame f17 = rotated(p16, float3(0.0, 1.0, 0.0), -30.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), 0.0);
        R v19 = sdfBox<R>(f18.p, float3(0.01, 0.3, 0.07), 0.01, 2u);
        R v20 = f18.apply(v19);
        R v21 = f17.apply(v20);
        R v22 = f15.apply(v21);
        R v23 = sdfCylinder<R>(f0.p, float3(-1.12, 0.0, 0.0), float3(-1.12, 1.24, 0.0), 0.015, 0.0, 3u);
        R v24 = sdfCylinder<R>(f0.p, float3(1.12, 0.0, 0.0), float3(1.12, 1.24, 0.0), 0.015, 0.0, 3u);
        R v25 = sdfCylinder<R>(f0.p, float3(-1.12, 1.21, 0.0), float3(1.12, 1.21, 0.0), 0.012, 0.0, 3u);
        R v26 = R.opUnion(v23, v24);
        R v27 = R.opUnion(v26, v25);
        R v28 = sdfCapsule<R>(f0.p, float3(1.12, 1.22, 0.0), float3(1.7, 0.02, 0.0), 0.004, 4u);
        R v29 = sdfCapsule<R>(f0.p, float3(-1.12, 1.22, 0.0), float3(-1.7, 0.02, 0.0), 0.004, 4u);
        Frame f30 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p31 = repeatCentered(f30.p, float3(1.4, 0.0, 0.0), float3(2.0, 1.0, 1.0));
        R v32 = sdfCapsule<R>(p31, float3(0.0, 0.4, 0.55), float3(0.0, 0.02, 1.0), 0.003, 4u);
        R v33 = f30.apply(v32);
        R v34 = R.opUnion(v28, v29);
        R v35 = R.opUnion(v34, v33);
        float3 p36 = f0.p - float3(1.7, 0.05, 0.0);
        R v37 = sdfCone<R>(p36, 0.05, 0.01, 0.02, 3u);
        float3 p38 = f0.p - float3(-1.7, 0.05, 0.0);
        R v39 = sdfCone<R>(p38, 0.05, 0.01, 0.02, 3u);
        Frame f40 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p41 = repeatCentered(f40.p, float3(1.4, 0.0, 0.0), float3(2.0, 1.0, 1.0));
        float3 p42 = p41 - float3(0.0, 0.05, 1.0);
        R v43 = sdfCone<R>(p42, 0.05, 0.01, 0.02, 3u);
        R v44 = f40.apply(v43);
        R v45 = R.opUnion(v37, v39);
        R v46 = R.opUnion(v45, v44);
        R v47 = R.opUnion(v14, v22);
        R v48 = R.opUnion(v47, v27);
        R v49 = R.opUnion(v48, v35);
        R v50 = R.opUnion(v49, v46);
        R v51 = f0.apply(v50);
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
