// Generated from camera.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "lens" 3 "ring" 4 "glass" (0 unused).
import sdf;

public struct SlimeCamera : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.065, 0.045), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.02), float3(b0.hi.xy, 0.02));
        Aabb b2 = b1.moved(float3(0.0, 0.045, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(float2(0.02, 0.0425), 0.0));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.03), float3(b3.hi.xy, 0.03));
        Aabb b5 = Aabb(min(b4.lo * float3(0.6, 1.0, 1.0), b4.hi * float3(0.6, 1.0, 1.0)), max(b4.lo * float3(0.6, 1.0, 1.0), b4.hi * float3(0.6, 1.0, 1.0)));
        Aabb b6 = b5.moved(float3(-0.05, 0.045, 0.01));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.02, 0.0125, 0.02));
        Aabb b8 = b7.moved(float3(0.015, 0.095, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.006 + 0.00075, 0.00075, 0.006 + 0.00075));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b11 = b10.moved(float3(0.066, 0.08, 0.0));
        Aabb b12 = b11.mirrored(true, false, false);
        Aabb b13 = b2.join(b6);
        Aabb b14 = b13.join(b8);
        Aabb b15 = b14.join(b12);
        Aabb b16 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.07, 0.0), 0.03);
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.01, 0.045, 0.02));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.006, 0.004, 0.006));
        Aabb b20 = b19.moved(float3(-0.045, 0.1, 0.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.01, 0.004, 0.01));
        Aabb b22 = b21.moved(float3(0.045, 0.095, 0.0));
        Aabb b23 = b18.join(b20);
        Aabb b24 = b23.join(b22);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.032, 0.006, 0.032));
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b27 = b26.grown(float3(0.0, 0.0, 0.025) * (float3(1.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b28 = b27.moved(float3(0.01, 0.045, 0.04));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.024));
        Aabb b30 = Aabb(min(b29.lo * float3(1.0, 1.0, 0.25), b29.hi * float3(1.0, 1.0, 0.25)), max(b29.lo * float3(1.0, 1.0, 0.25), b29.hi * float3(1.0, 1.0, 0.25)));
        Aabb b31 = b30.moved(float3(0.01, 0.045, 0.091));
        Aabb b32 = b15.join(b24);
        Aabb b33 = b32.join(b28);
        Aabb b34 = b33.join(b31);
        return b34;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.045, 0.0);
        Extrusion e1 = extruded(p0, 0.02);
        R v2 = sdfSquircle<R>(e1.p, float2(0.065, 0.045), 6.0, 1u);
        R v3 = e1.apply(v2);
        float3 p4 = p - float3(-0.05, 0.045, 0.01);
        Frame f5 = scaledUneven(p4, float3(0.6, 1.0, 1.0));
        Extrusion e6 = extruded(f5.p, 0.03);
        R v7 = sdfSquircle<R>(e6.p, float2(0.02, 0.0425), 4.0, 1u);
        R v8 = e6.apply(v7);
        R v9 = f5.apply(v8);
        float3 p10 = p - float3(0.015, 0.095, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.02, 0.0125, 0.02), 0.006, 1u);
        Frame f12 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p13 = f12.p - float3(0.066, 0.08, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), 90.0);
        R v15 = sdfTorus<R>(f14.p, 0.006, 0.00075, 1u);
        R v16 = f14.apply(v15);
        R v17 = f12.apply(v16);
        R v18 = R.opUnion(v3, v9);
        R v19 = R.opUnion(v18, v11);
        R v20 = R.opUnion(v19, v17);
        float3 p21 = p - float3(0.01, 0.045, 0.02);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 90.0);
        R v23 = sdfCylinder<R>(f22.p, float3(0.0, 0.0, 0.0), float3(0.0, 0.07, 0.0), 0.03, 0.003, 2u);
        R v24 = f22.apply(v23);
        float3 p25 = p - float3(-0.045, 0.1, 0.0);
        R v26 = sdfCylinder<R>(p25, 0.006, 0.004, 0.002, 2u);
        float3 p27 = p - float3(0.045, 0.095, 0.0);
        R v28 = sdfCylinder<R>(p27, 0.01, 0.004, 0.002, 2u);
        R v29 = R.opUnion(v24, v26);
        R v30 = R.opUnion(v29, v28);
        float3 p31 = p - float3(0.01, 0.045, 0.04);
        float3 p32 = repeatCentered(p31, float3(0.0, 0.0, 0.025), float3(1.0, 1.0, 2.0));
        Frame f33 = rotated(p32, float3(1.0, 0.0, 0.0), 90.0);
        R v34 = sdfCylinder<R>(f33.p, 0.032, 0.006, 0.0, 3u);
        R v35 = f33.apply(v34);
        float3 p36 = p - float3(0.01, 0.045, 0.091);
        Frame f37 = scaledUneven(p36, float3(1.0, 1.0, 0.25));
        R v38 = sdfSphere<R>(f37.p, 0.024, 4u);
        R v39 = f37.apply(v38);
        R v40 = R.opUnion(v20, v30);
        R v41 = R.opUnion(v40, v35);
        R v42 = R.opUnion(v41, v39);
        return v42;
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
