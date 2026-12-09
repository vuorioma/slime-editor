// Generated from ironing_board.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "cover" 2 "steel" 3 "iron" (0 unused).
import sdf;

public struct SlimeIroningBoard : IShape {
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
        float3 c13 = float3(-0.4, 0.85, 0.12);
        float3 c14 = float3(-0.55, 0.85, 0.12);
        float3 c15 = float3(-0.55, 0.85, -0.12);
        float3 c16 = float3(-0.4, 0.85, -0.12);
        Aabb b17 = Aabb.around(c13, c14, 0.0).join(Aabb.around(c14, c15, 0.0)).join(Aabb.around(c15, c16, 0.0));
        Aabb b18 = b17.grown(float3((0.006 * max(1.0, 1.0))));
        Aabb b19 = b10.join(b11);
        Aabb b20 = b19.join(b12);
        Aabb b21 = b20.join(b18);
        Aabb b22 = Aabb.centered(float3(0.0), float3(float2(0.08, 0.13), 0.0));
        Aabb b23 = b22.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b24 = Aabb(float3(b23.lo.xy, -0.09), float3(b23.hi.xy, 0.09));
        Aabb b25 = Aabb(float3(b24.lo.x * max(1.0, 0.85), b24.lo.y, b24.lo.z * max(1.0, 0.85)), float3(b24.hi.x * max(1.0, 0.85), b24.hi.y, b24.hi.z * max(1.0, 0.85)));
        Aabb b26 = Aabb(min(b25.lo * float3(1.0, 1.0, 0.55), b25.hi * float3(1.0, 1.0, 0.55)), max(b25.lo * float3(1.0, 1.0, 0.55), b25.hi * float3(1.0, 1.0, 0.55)));
        Aabb b27 = b26.moved(float3(0.0, 0.04, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.06 + 0.011, 0.011, 0.06 + 0.011));
        Aabb b29 = Aabb(min(b28.lo * float3(1.0, 1.0, 0.5), b28.hi * float3(1.0, 1.0, 0.5)), max(b28.lo * float3(1.0, 1.0, 0.5), b28.hi * float3(1.0, 1.0, 0.5)));
        Aabb b30 = b29.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b31 = b30.moved(float3(0.0, 0.09, 0.0));
        Aabb b32 = b27.join(b31);
        Aabb b33 = Aabb.centered(float3(0.0), float3(0.07, 0.002, 0.125));
        Aabb b34 = Aabb(min(b33.lo * float3(1.0, 1.0, 0.55), b33.hi * float3(1.0, 1.0, 0.55)), max(b33.lo * float3(1.0, 1.0, 0.55), b33.hi * float3(1.0, 1.0, 0.55)));
        Aabb b35 = b34.moved(float3(0.0, 0.002, 0.0));
        Aabb b36 = b32.join(b35);
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b38 = b37.moved(float3(-0.48, 0.86, 0.0));
        Aabb b39 = b6.join(b21);
        Aabb b40 = b39.join(b38);
        return b40;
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
        float3 q16 = p;
        float3 c17 = float3(-0.4, 0.85, 0.12);
        float3 c18 = float3(-0.55, 0.85, 0.12);
        float3 c19 = float3(-0.55, 0.85, -0.12);
        float3 c20 = float3(-0.4, 0.85, -0.12);
        CurveHit h21 = CurveHit.start();
        h21 = no_diff(curveLine(h21, q16, c17, c18));
        h21 = no_diff(curveLine(h21, q16, c18, c19));
        h21 = no_diff(curveLine(h21, q16, c19, c20));
        R v22 = sdfWire<R>(q16, h21, 0.006, 0.006 * 1.0, 2u);
        R v23 = R.opUnion(v13, v14);
        R v24 = R.opUnion(v23, v15);
        R v25 = R.opUnion(v24, v22);
        float3 p26 = p - float3(-0.48, 0.86, 0.0);
        Frame f27 = rotated(p26, float3(0.0, 0.0, 1.0), 90.0);
        float3 p28 = f27.p - float3(0.0, 0.04, 0.0);
        Frame f29 = scaledUneven(p28, float3(1.0, 1.0, 0.55));
        Aabb b30 = Aabb.centered(float3(0.0), float3(float2(0.08, 0.13), 0.0));
        Aabb b31 = b30.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b32 = Aabb(float3(b31.lo.xy, -0.09), float3(b31.hi.xy, 0.09));
        Frame f33 = tapered(f29.p, 1.0, 0.85, 0.04, no_diff(taperFactor(1.0, 0.85, 0.04, length(max(abs(b32.lo.xz), abs(b32.hi.xz))))));
        Extrusion e34 = extruded(f33.p, 0.09);
        Frame f35 = rotatedZ(e34.p, -90.0);
        R v36 = sdfLens<R>(f35.p, 0.08, 0.13, 3u);
        R v37 = f35.apply(v36);
        R v38 = e34.apply(v37);
        R v39 = f33.apply(v38);
        R v40 = f29.apply(v39);
        float3 p41 = f27.p - float3(0.0, 0.09, 0.0);
        Frame f42 = rotated(p41, float3(1.0, 0.0, 0.0), 90.0);
        Frame f43 = scaledUneven(f42.p, float3(1.0, 1.0, 0.5));
        R v44 = sdfCappedTorus<R>(f43.p, 0.06, 0.011, 90.0, 3u);
        R v45 = f43.apply(v44);
        R v46 = f42.apply(v45);
        R v47 = R.opUnion(v40, v46);
        float3 p48 = f27.p - float3(0.0, 0.002, 0.0);
        Frame f49 = scaledUneven(p48, float3(1.0, 1.0, 0.55));
        R v50 = sdfBox<R>(f49.p, float3(0.07, 0.002, 0.125), 0.002, 2u);
        R v51 = f49.apply(v50);
        R v52 = R.opUnion(v47, v51);
        R v53 = f27.apply(v52);
        R v54 = R.opUnion(v8, v25);
        R v55 = R.opUnion(v54, v53);
        return v55;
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
