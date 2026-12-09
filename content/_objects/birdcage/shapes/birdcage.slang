// Generated from birdcage.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "bird" 3 "beak" 4 "eye" (0 unused).
import sdf;

public struct SlimeBirdcage : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.18, 0.02, 0.18));
        Aabb b1 = b0.moved(float3(0.0, 0.02, 0.0));
        float3 c2 = float3(0.17, 0.04, 0.0);
        float3 c3 = float3(0.19, 0.42, 0.0);
        float3 c4 = float3(0.0, 0.5, 0.0);
        Aabb b5 = Aabb.around(c2, c4, 0.0).join(Aabb.around(c3, c3, 0.0));
        Aabb b6 = b5.grown(float3((0.003 * max(1.0, 1.0))));
        Aabb b7 = b6.aroundY();
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.177 + 0.003, 0.003, 0.177 + 0.003));
        Aabb b9 = b8.moved(float3(0.0, 0.16, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.181 + 0.003, 0.003, 0.181 + 0.003));
        Aabb b11 = b10.moved(float3(0.0, 0.3, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.03 + 0.004, 0.004, 0.03 + 0.004));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.moved(float3(0.0, 0.53, 0.0));
        Aabb b15 = Aabb.around(float3(-0.17, 0.2, 0.0), float3(0.17, 0.2, 0.0), 0.005);
        Aabb b16 = b1.join(b7);
        Aabb b17 = b16.join(b9);
        Aabb b18 = b17.join(b11);
        Aabb b19 = b18.join(b14);
        Aabb b20 = b19.join(b15);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b22 = Aabb(min(b21.lo * float3(1.4, 1.0, 1.0), b21.hi * float3(1.4, 1.0, 1.0)), max(b21.lo * float3(1.4, 1.0, 1.0), b21.hi * float3(1.4, 1.0, 1.0)));
        Aabb b23 = b22.moved(float3(0.0, 0.04, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.018));
        Aabb b25 = b24.moved(float3(0.03, 0.07, 0.0));
        float3 c26 = float3(-0.02, 0.04, 0.0);
        float3 c27 = float3(-0.05, 0.04, 0.0);
        float3 c28 = float3(-0.07, 0.03, 0.0);
        Aabb b29 = Aabb.around(c26, c28, 0.0).join(Aabb.around(c27, c27, 0.0));
        Aabb b30 = b29.grown(float3((0.012 * max(1.0, 0.3333))));
        Aabb b31 = b23.join(b25);
        Aabb b32 = b31.join(b30);
        Aabb b33 = Aabb.centered(float3(0.0), float3(max(0.006, 0.0), 0.007, max(0.006, 0.0)));
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b35 = b34.moved(float3(0.05, 0.07, 0.0));
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.003));
        Aabb b37 = b36.moved(float3(0.038, 0.076, 0.012));
        Aabb b38 = b37.mirrored(false, false, true);
        Aabb b39 = b32.join(b35);
        Aabb b40 = b39.join(b38);
        Aabb b41 = b40.moved(float3(0.02, 0.2, 0.0));
        Aabb b42 = b20.join(b41);
        return b42;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.18, 0.02, 0.01, 1u);
        Frame f2 = repeatedPolar(p, 24);
        float3 q3 = f2.p;
        float3 c4 = float3(0.17, 0.04, 0.0);
        float3 c5 = float3(0.19, 0.42, 0.0);
        float3 c6 = float3(0.0, 0.5, 0.0);
        CurveHit h7 = CurveHit.start();
        h7 = no_diff(curveQuadratic(h7, q3, c4, c5, c6));
        R v8 = sdfWire<R>(q3, h7, 0.003, 0.003 * 1.0, 1u);
        R v9 = f2.apply(v8);
        float3 p10 = p - float3(0.0, 0.16, 0.0);
        R v11 = sdfTorus<R>(p10, 0.177, 0.003, 1u);
        float3 p12 = p - float3(0.0, 0.3, 0.0);
        R v13 = sdfTorus<R>(p12, 0.181, 0.003, 1u);
        float3 p14 = p - float3(0.0, 0.53, 0.0);
        Frame f15 = rotated(p14, float3(1.0, 0.0, 0.0), 90.0);
        R v16 = sdfTorus<R>(f15.p, 0.03, 0.004, 1u);
        R v17 = f15.apply(v16);
        R v18 = sdfCylinder<R>(p, float3(-0.17, 0.2, 0.0), float3(0.17, 0.2, 0.0), 0.005, 0.0, 1u);
        R v19 = R.opUnion(v1, v9);
        R v20 = R.opUnion(v19, v11);
        R v21 = R.opUnion(v20, v13);
        R v22 = R.opUnion(v21, v17);
        R v23 = R.opUnion(v22, v18);
        float3 p24 = p - float3(0.02, 0.2, 0.0);
        float3 p25 = p24 - float3(0.0, 0.04, 0.0);
        Frame f26 = scaledUneven(p25, float3(1.4, 1.0, 1.0));
        R v27 = sdfSphere<R>(f26.p, 0.025, 2u);
        R v28 = f26.apply(v27);
        float3 p29 = p24 - float3(0.03, 0.07, 0.0);
        R v30 = sdfSphere<R>(p29, 0.018, 2u);
        float3 q31 = p24;
        float3 c32 = float3(-0.02, 0.04, 0.0);
        float3 c33 = float3(-0.05, 0.04, 0.0);
        float3 c34 = float3(-0.07, 0.03, 0.0);
        CurveHit h35 = CurveHit.start();
        h35 = no_diff(curveQuadratic(h35, q31, c32, c33, c34));
        R v36 = sdfWire<R>(q31, h35, 0.012, 0.012 * 0.3333, 2u);
        R v37 = R.opUnion(v28, v30);
        R v38 = R.opUnion(v37, v36);
        float3 p39 = p24 - float3(0.05, 0.07, 0.0);
        Frame f40 = rotated(p39, float3(0.0, 0.0, 1.0), -90.0);
        R v41 = sdfCone<R>(f40.p, 0.007, 0.006, 0.0, 3u);
        R v42 = f40.apply(v41);
        Frame f43 = mirrorAcross(p24, float3(0.0, 0.0, 1.0));
        float3 p44 = f43.p - float3(0.038, 0.076, 0.012);
        R v45 = sdfSphere<R>(p44, 0.003, 4u);
        R v46 = f43.apply(v45);
        R v47 = R.opUnion(v38, v42);
        R v48 = R.opUnion(v47, v46);
        R v49 = R.opUnion(v23, v48);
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
