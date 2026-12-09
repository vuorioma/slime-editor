// Generated from workbench.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "board" 3 "steel" 4 "red" (0 unused).
import sdf;

public struct SlimeWorkbench : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.9, 0.03, 0.35));
        Aabb b1 = b0.moved(float3(0.0, 0.87, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.04, 0.42, 0.04));
        Aabb b3 = b2.moved(float3(0.82, 0.42, 0.28));
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.8, 0.04, 0.02));
        Aabb b7 = b6.moved(float3(0.0, 0.78, 0.28));
        Aabb b8 = b7.mirrored(false, false, true);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.82, 0.0125, 0.06));
        Aabb b10 = b9.grown(float3(0.0, 0.0, 0.14) * (float3(1.0, 1.0, 4.0) - 1.0) * 0.5);
        Aabb b11 = b10.moved(float3(0.0, 0.18, 0.0));
        Aabb b12 = b1.join(b5);
        Aabb b13 = b12.join(b8);
        Aabb b14 = b13.join(b11);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.9, 0.4, 0.01));
        Aabb b16 = b15.moved(float3(0.0, 1.3, -0.33));
        Aabb b17 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.25, 0.0, 0.0), length(float2(0.005, 0.01)));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b19 = b18.moved(float3(-0.6, 1.45, -0.3));
        float3 c20 = float3(0.0, 0.15, 0.0);
        float3 c21 = float3(0.0, 0.0, 0.0);
        float3 c22 = float3(0.04, -0.05, 0.0);
        Aabb b23 = Aabb.around(c20, c21, 0.0).join(Aabb.around(c21, c22, 0.0));
        Aabb b24 = b23.grown(float3((0.006 * max(1.0, 1.0))));
        Aabb b25 = b24.moved(float3(-0.3, 1.3, -0.3));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.15, 0.03, 0.002));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 20.0));
        Aabb b28 = b27.moved(float3(0.4, 1.25, -0.31));
        Aabb b29 = b19.join(b25);
        Aabb b30 = b29.join(b28);
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.1, 0.04, 0.01));
        Aabb b32 = b31.moved(float3(0.0, 1.5, -0.31));
        Aabb b33 = b14.join(b16);
        Aabb b34 = b33.join(b30);
        Aabb b35 = b34.join(b32);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.87, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.9, 0.03, 0.35), 0.006, 1u);
        Frame f2 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f3 = mirrorAcross(f2.p, float3(0.0, 0.0, 1.0));
        float3 p4 = f3.p - float3(0.82, 0.42, 0.28);
        R v5 = sdfBox<R>(p4, float3(0.04, 0.42, 0.04), 0.006, 1u);
        R v6 = f3.apply(v5);
        R v7 = f2.apply(v6);
        Frame f8 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p9 = f8.p - float3(0.0, 0.78, 0.28);
        R v10 = sdfBox<R>(p9, float3(0.8, 0.04, 0.02), 0.0, 1u);
        R v11 = f8.apply(v10);
        float3 p12 = p - float3(0.0, 0.18, 0.0);
        float3 p13 = repeatCentered(p12, float3(0.0, 0.0, 0.14), float3(1.0, 1.0, 4.0));
        R v14 = sdfBox<R>(p13, float3(0.82, 0.0125, 0.06), 0.004, 1u);
        R v15 = R.opUnion(v1, v7);
        R v16 = R.opUnion(v15, v11);
        R v17 = R.opUnion(v16, v14);
        float3 p18 = p - float3(0.0, 1.3, -0.33);
        R v19 = sdfBox<R>(p18, float3(0.9, 0.4, 0.01), 0.0, 2u);
        float3 p20 = p - float3(-0.6, 1.45, -0.3);
        Frame f21 = rotated(p20, float3(0.0, 0.0, 1.0), 90.0);
        R v22 = sdfBeam<R>(f21.p, float3(0.0, 0.0, 0.0), float3(0.25, 0.0, 0.0), float2(0.005, 0.01), 0.0, 3u);
        R v23 = f21.apply(v22);
        float3 p24 = p - float3(-0.3, 1.3, -0.3);
        float3 q25 = p24;
        float3 c26 = float3(0.0, 0.15, 0.0);
        float3 c27 = float3(0.0, 0.0, 0.0);
        float3 c28 = float3(0.04, -0.05, 0.0);
        CurveHit h29 = CurveHit.start();
        h29 = no_diff(curveLine(h29, q25, c26, c27));
        h29 = no_diff(curveLine(h29, q25, c27, c28));
        R v30 = sdfWire<R>(q25, h29, 0.006, 0.006 * 1.0, 3u);
        float3 p31 = p - float3(0.4, 1.25, -0.31);
        Frame f32 = rotated(p31, float3(0.0, 0.0, 1.0), 20.0);
        R v33 = sdfBox<R>(f32.p, float3(0.15, 0.03, 0.002), 0.002, 3u);
        R v34 = f32.apply(v33);
        R v35 = R.opUnion(v23, v30);
        R v36 = R.opUnion(v35, v34);
        float3 p37 = p - float3(0.0, 1.5, -0.31);
        R v38 = sdfBox<R>(p37, float3(0.1, 0.04, 0.01), 0.008, 4u);
        R v39 = R.opUnion(v17, v19);
        R v40 = R.opUnion(v39, v36);
        R v41 = R.opUnion(v40, v38);
        return v41;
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
