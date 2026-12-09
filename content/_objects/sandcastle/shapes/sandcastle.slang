// Generated from sandcastle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "sand" 2 "water" 3 "stick" 4 "flag" (0 unused).
import sdf;

public struct SlimeSandcastle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.35));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.2, 1.0), b0.hi * float3(1.0, 0.2, 1.0)), max(b0.lo * float3(1.0, 0.2, 1.0), b0.hi * float3(1.0, 0.2, 1.0)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.06, 0.09, 0.06));
        Aabb b3 = Aabb(float3(b2.lo.x * max(1.0, 0.85), b2.lo.y, b2.lo.z * max(1.0, 0.85)), float3(b2.hi.x * max(1.0, 0.85), b2.hi.y, b2.hi.z * max(1.0, 0.85)));
        Aabb b4 = b3.moved(float3(0.0, 0.09, 0.0));
        Aabb b5 = b4.moved(float3(0.17, 0.03, 0.17));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = b6.mirrored(false, false, true);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.02, 0.06, 0.17));
        Aabb b9 = b8.moved(float3(0.17, 0.1, 0.0));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.17, 0.06, 0.02));
        Aabb b12 = b11.moved(float3(0.0, 0.1, 0.17));
        Aabb b13 = b12.mirrored(false, false, true);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.06, 0.11, 0.06));
        Aabb b15 = Aabb(float3(b14.lo.x * max(1.0, 0.85), b14.lo.y, b14.lo.z * max(1.0, 0.85)), float3(b14.hi.x * max(1.0, 0.85), b14.hi.y, b14.hi.z * max(1.0, 0.85)));
        Aabb b16 = b15.moved(float3(0.0, 0.11, 0.0));
        Aabb b17 = b16.scaled(1.4);
        Aabb b18 = b17.moved(float3(0.0, 0.03, 0.0));
        Aabb b19 = b1.join(b7);
        Aabb b20 = b19.join(b10);
        Aabb b21 = b20.join(b13);
        Aabb b22 = b21.join(b18);
        Aabb b23 = b22.grown(float3(abs(0.003)));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.4 + 0.04, 0.003, 0.4 + 0.04));
        Aabb b25 = b24.moved(float3(0.0, 0.003, 0.0));
        Aabb b26 = Aabb.around(float3(0.0, 0.33, 0.0), float3(0.0, 0.45, 0.0), 0.003);
        Aabb b27 = Aabb(min(min(float3(float2(-0.03, -0.02), 0.0), float3(float2(-0.03, 0.02), 0.0)), float3(float2(0.03, 0.0), 0.0)), max(max(float3(float2(-0.03, -0.02), 0.0), float3(float2(-0.03, 0.02), 0.0)), float3(float2(0.03, 0.0), 0.0)));
        Aabb b28 = Aabb(float3(b27.lo.xy, -0.001), float3(b27.hi.xy, 0.001));
        Aabb b29 = b28.moved(float3(0.03, 0.43, 0.0));
        Aabb b30 = b23.join(b25);
        Aabb b31 = b30.join(b26);
        Aabb b32 = b31.join(b29);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = scaledUneven(p, float3(1.0, 0.2, 1.0));
        R v1 = sdfSphere<R>(f0.p, 0.35, 1u);
        R v2 = f0.apply(v1);
        Frame f3 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f4 = mirrorAcross(f3.p, float3(0.0, 0.0, 1.0));
        float3 p5 = f4.p - float3(0.17, 0.03, 0.17);
        float3 p6 = p5 - float3(0.0, 0.09, 0.0);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.06, 0.09, 0.06));
        Frame f8 = tapered(p6, 1.0, 0.85, 0.09, no_diff(taperFactor(1.0, 0.85, 0.09, length(max(abs(b7.lo.xz), abs(b7.hi.xz))))));
        R v9 = sdfCylinder<R>(f8.p, 0.06, 0.09, 0.0, 1u);
        R v10 = f8.apply(v9);
        float3 p11 = p5 - float3(0.0, 0.18, 0.0);
        Frame f12 = repeatedPolar(p11, 6);
        float3 p13 = f12.p - float3(0.06, 0.0, 0.0);
        R v14 = sdfBox<R>(p13, float3(0.02, 0.015, 0.0125), 0.0, 1u);
        R v15 = f12.apply(v14);
        R v16 = R.opSubtract(v10, v15);
        R v17 = f4.apply(v16);
        R v18 = f3.apply(v17);
        Frame f19 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p20 = f19.p - float3(0.17, 0.1, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.02, 0.06, 0.17), 0.0, 1u);
        R v22 = f19.apply(v21);
        Frame f23 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p24 = f23.p - float3(0.0, 0.1, 0.17);
        R v25 = sdfBox<R>(p24, float3(0.17, 0.06, 0.02), 0.0, 1u);
        R v26 = f23.apply(v25);
        float3 p27 = p - float3(0.0, 0.03, 0.0);
        Frame f28 = scaled(p27, 1.4);
        float3 p29 = f28.p - float3(0.0, 0.11, 0.0);
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.06, 0.11, 0.06));
        Frame f31 = tapered(p29, 1.0, 0.85, 0.11, no_diff(taperFactor(1.0, 0.85, 0.11, length(max(abs(b30.lo.xz), abs(b30.hi.xz))))));
        R v32 = sdfCylinder<R>(f31.p, 0.06, 0.11, 0.0, 1u);
        R v33 = f31.apply(v32);
        float3 p34 = f28.p - float3(0.0, 0.22, 0.0);
        Frame f35 = repeatedPolar(p34, 6);
        float3 p36 = f35.p - float3(0.06, 0.0, 0.0);
        R v37 = sdfBox<R>(p36, float3(0.02, 0.015, 0.0125), 0.0, 1u);
        R v38 = f35.apply(v37);
        R v39 = R.opSubtract(v33, v38);
        R v40 = f28.apply(v39);
        R v41 = R.opUnion(v2, v18);
        R v42 = R.opUnion(v41, v22);
        R v43 = R.opUnion(v42, v26);
        R v44 = R.opUnion(v43, v40);
        R v45 = withNoise3(v44, p, 0.003, 30.0, 1, noise3Factor(0.003, 30.0, 1));
        float3 p46 = p - float3(0.0, 0.003, 0.0);
        R v47 = sdfTube<R>(p46, 0.4, 0.04, 0.003, 2u);
        R v48 = sdfCylinder<R>(p, float3(0.0, 0.33, 0.0), float3(0.0, 0.45, 0.0), 0.003, 0.0, 3u);
        float3 p49 = p - float3(0.03, 0.43, 0.0);
        Extrusion e50 = extruded(p49, 0.001);
        R v51 = sdfTriangle<R>(e50.p, float2(-0.03, -0.02), float2(-0.03, 0.02), float2(0.03, 0.0), 4u);
        R v52 = e50.apply(v51);
        R v53 = R.opUnion(v45, v47);
        R v54 = R.opUnion(v53, v48);
        R v55 = R.opUnion(v54, v52);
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
