// Generated from ironing_board.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "cover" 2 "steel" 3 "iron" (0 unused).
import sdf;

public struct SealIroningBoard : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.4, 0.19), 0.0));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.19, 0.5), 0.0));
        Aabb b2 = b1.moved(float3(float2(0.4, 0.0), 0.0));
        Aabb b3 = b0.join(b2);
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.0125), float3(b3.hi.xy, 0.0125));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = b5.moved(float3(0.0, 0.85, 0.0));
        Aabb b7 = Aabb.around(float3(-0.35, 0.84, 0.12), float3(0.3, 0.0, 0.17), 0.011);
        Aabb b8 = Aabb.around(float3(0.3, 0.84, 0.12), float3(-0.35, 0.0, 0.17), 0.011);
        Aabb b9 = b7.join(b8);
        Aabb b10 = b9.mirrored(false, false, true);
        Aabb b11 = Aabb.around(float3(-0.35, 0.0, -0.17), float3(-0.35, 0.0, 0.17), 0.011);
        Aabb b12 = Aabb.around(float3(0.3, 0.0, -0.17), float3(0.3, 0.0, 0.17), 0.011);
        Aabb b13 = Aabb.around(float3(-0.4, 0.85, 0.12), float3(-0.55, 0.85, 0.12), 0.006);
        Aabb b14 = b13.join(Aabb.around(float3(-0.55, 0.85, 0.12), float3(-0.55, 0.85, -0.12), 0.006));
        Aabb b15 = b14.join(Aabb.around(float3(-0.55, 0.85, -0.12), float3(-0.4, 0.85, -0.12), 0.006));
        Aabb b16 = b10.join(b11);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.join(b15);
        Aabb b19 = Aabb.centered(float3(0.0), float3(float2(0.08, 0.13), 0.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b21 = Aabb(float3(b20.lo.xy, -0.09), float3(b20.hi.xy, 0.09));
        Aabb b22 = Aabb(float3(b21.lo.x * max(1.0, 0.85), b21.lo.y, b21.lo.z * max(1.0, 0.85)), float3(b21.hi.x * max(1.0, 0.85), b21.hi.y, b21.hi.z * max(1.0, 0.85)));
        Aabb b23 = Aabb(min(b22.lo * float3(1.0, 1.0, 0.55), b22.hi * float3(1.0, 1.0, 0.55)), max(b22.lo * float3(1.0, 1.0, 0.55), b22.hi * float3(1.0, 1.0, 0.55)));
        Aabb b24 = b23.moved(float3(0.0, 0.04, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.06 + 0.011, 0.011, 0.06 + 0.011));
        Aabb b26 = Aabb(min(b25.lo * float3(1.0, 1.0, 0.5), b25.hi * float3(1.0, 1.0, 0.5)), max(b25.lo * float3(1.0, 1.0, 0.5), b25.hi * float3(1.0, 1.0, 0.5)));
        Aabb b27 = b26.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b28 = b27.moved(float3(0.0, 0.09, 0.0));
        Aabb b29 = b24.join(b28);
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.07, 0.002, 0.125));
        Aabb b31 = Aabb(min(b30.lo * float3(1.0, 1.0, 0.55), b30.hi * float3(1.0, 1.0, 0.55)), max(b30.lo * float3(1.0, 1.0, 0.55), b30.hi * float3(1.0, 1.0, 0.55)));
        Aabb b32 = b31.moved(float3(0.0, 0.002, 0.0));
        Aabb b33 = b29.join(b32);
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b35 = b34.moved(float3(-0.48, 0.86, 0.0));
        Aabb b36 = b6.join(b18);
        Aabb b37 = b36.join(b35);
        return b37;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.85, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.0125);
        R v3 = sdfRectangle<R>(e2.p, float2(0.4, 0.19), 0.1, 1u);
        float3 p4 = e2.p - float3(float2(0.4, 0.0), 0.0);
        R v5 = sdfLens<R>(p4, 0.19, 0.5, 1u);
        R v6 = R.opUnion(v3, v5);
        R v7 = e2.apply(v6);
        R v8 = f1.apply(v7);
        Frame f9 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v10 = sdfCylinder<R>(f9.p, float3(-0.35, 0.84, 0.12), float3(0.3, 0.0, 0.17), 0.011, 0.0, 2u);
        R v11 = sdfCylinder<R>(f9.p, float3(0.3, 0.84, 0.12), float3(-0.35, 0.0, 0.17), 0.011, 0.0, 2u);
        R v12 = R.opUnion(v10, v11);
        R v13 = f9.apply(v12);
        R v14 = sdfCylinder<R>(p, float3(-0.35, 0.0, -0.17), float3(-0.35, 0.0, 0.17), 0.011, 0.0, 2u);
        R v15 = sdfCylinder<R>(p, float3(0.3, 0.0, -0.17), float3(0.3, 0.0, 0.17), 0.011, 0.0, 2u);
        R v16 = sdfCapsule<R>(p, float3(-0.4, 0.85, 0.12), float3(-0.55, 0.85, 0.12), 0.006, 2u);
        R v17 = sdfCapsule<R>(p, float3(-0.55, 0.85, 0.12), float3(-0.55, 0.85, -0.12), 0.006, 2u);
        R v18 = sdfCapsule<R>(p, float3(-0.55, 0.85, -0.12), float3(-0.4, 0.85, -0.12), 0.006, 2u);
        R v19 = R.opUnion(v16, v17);
        R v20 = R.opUnion(v19, v18);
        R v21 = R.opUnion(v13, v14);
        R v22 = R.opUnion(v21, v15);
        R v23 = R.opUnion(v22, v20);
        float3 p24 = p - float3(-0.48, 0.86, 0.0);
        Frame f25 = rotated(p24, float3(0.0, 0.0, 1.0), 90.0);
        float3 p26 = f25.p - float3(0.0, 0.04, 0.0);
        Frame f27 = scaledUneven(p26, float3(1.0, 1.0, 0.55));
        Aabb b28 = Aabb.centered(float3(0.0), float3(float2(0.08, 0.13), 0.0));
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b30 = Aabb(float3(b29.lo.xy, -0.09), float3(b29.hi.xy, 0.09));
        Frame f31 = tapered(f27.p, 1.0, 0.85, 0.04, no_diff(taperFactor(1.0, 0.85, 0.04, length(max(abs(b30.lo.xz), abs(b30.hi.xz))))));
        Extrusion e32 = extruded(f31.p, 0.09);
        Frame f33 = rotatedZ(e32.p, -90.0);
        R v34 = sdfLens<R>(f33.p, 0.08, 0.13, 3u);
        R v35 = f33.apply(v34);
        R v36 = e32.apply(v35);
        R v37 = f31.apply(v36);
        R v38 = f27.apply(v37);
        float3 p39 = f25.p - float3(0.0, 0.09, 0.0);
        Frame f40 = rotated(p39, float3(1.0, 0.0, 0.0), 90.0);
        Frame f41 = scaledUneven(f40.p, float3(1.0, 1.0, 0.5));
        R v42 = sdfCappedTorus<R>(f41.p, 0.06, 0.011, 90.0, 3u);
        R v43 = f41.apply(v42);
        R v44 = f40.apply(v43);
        R v45 = R.opUnion(v38, v44);
        float3 p46 = f25.p - float3(0.0, 0.002, 0.0);
        Frame f47 = scaledUneven(p46, float3(1.0, 1.0, 0.55));
        R v48 = sdfBox<R>(f47.p, float3(0.07, 0.002, 0.125), 0.002, 2u);
        R v49 = f47.apply(v48);
        R v50 = R.opUnion(v45, v49);
        R v51 = f25.apply(v50);
        R v52 = R.opUnion(v8, v23);
        R v53 = R.opUnion(v52, v51);
        return v53;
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
