// Generated from lawn_mower.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "deck" 2 "tyre" 3 "hub" 4 "engine" 5 "black" (0 unused).
import sdf;

public struct SlimeLawnMower : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.25, 0.12), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.25), float3(b0.hi.xy, 0.25));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b4 = overlap(b2, b3);
        Aabb b5 = b4.moved(float3(0.0, 0.1, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.25, 0.005, 0.25));
        Aabb b7 = b6.moved(float3(0.0, 0.1, 0.0));
        Aabb b8 = b5.join(b7);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.09, 0.02, 0.09));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b11 = b10.moved(float3(0.27, 0.09, 0.2));
        Aabb b12 = b11.mirrored(false, false, true);
        Aabb b13 = b12.mirrored(true, false, false);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.04, 0.005, 0.04));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b16 = b15.moved(float3(0.292, 0.09, 0.2));
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.1, 0.06, 0.11));
        Aabb b20 = b19.moved(float3(0.0, 0.27, 0.02));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.07, 0.025, 0.07));
        Aabb b22 = b21.moved(float3(0.0, 0.35, 0.06));
        Aabb b23 = b20.join(b22);
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.018, 0.015, 0.018));
        Aabb b25 = b24.moved(float3(-0.06, 0.34, -0.04));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.18, 0.13, 0.15));
        Aabb b27 = b26.moved(float3(0.0, 0.3, -0.42));
        Aabb b28 = Aabb.around(float3(0.2, 0.15, -0.22), float3(0.22, 0.85, -0.65), 0.012);
        Aabb b29 = b28.mirrored(true, false, false);
        Aabb b30 = Aabb.around(float3(-0.22, 0.85, -0.65), float3(0.22, 0.85, -0.65), 0.014);
        Aabb b31 = b25.join(b27);
        Aabb b32 = b31.join(b29);
        Aabb b33 = b32.join(b30);
        Aabb b34 = b8.join(b13);
        Aabb b35 = b34.join(b18);
        Aabb b36 = b35.join(b23);
        Aabb b37 = b36.join(b33);
        return b37;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.25);
        R v3 = sdfSquircle<R>(e2.p, float2(0.25, 0.12), 4.0, 1u);
        R v4 = e2.apply(v3);
        R v5 = f1.apply(v4);
        R v6 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v7 = R.opIntersect(v5, v6);
        float3 p8 = p - float3(0.0, 0.1, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.25, 0.005, 0.25), 0.004, 1u);
        R v10 = R.opUnion(v7, v9);
        Frame f11 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f12 = mirrorAcross(f11.p, float3(0.0, 0.0, 1.0));
        float3 p13 = f12.p - float3(0.27, 0.09, 0.2);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), 90.0);
        R v15 = sdfCylinder<R>(f14.p, 0.09, 0.02, 0.012, 2u);
        R v16 = f14.apply(v15);
        R v17 = f12.apply(v16);
        R v18 = f11.apply(v17);
        Frame f19 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f20 = mirrorAcross(f19.p, float3(0.0, 0.0, 1.0));
        float3 p21 = f20.p - float3(0.292, 0.09, 0.2);
        Frame f22 = rotated(p21, float3(0.0, 0.0, 1.0), 90.0);
        R v23 = sdfCylinder<R>(f22.p, 0.04, 0.005, 0.0, 3u);
        R v24 = f22.apply(v23);
        R v25 = f20.apply(v24);
        R v26 = f19.apply(v25);
        float3 p27 = p - float3(0.0, 0.27, 0.02);
        R v28 = sdfBox<R>(p27, float3(0.1, 0.06, 0.11), 0.03, 4u);
        float3 p29 = p - float3(0.0, 0.35, 0.06);
        R v30 = sdfCylinder<R>(p29, 0.07, 0.025, 0.01, 4u);
        R v31 = R.opUnion(v28, v30);
        float3 p32 = p - float3(-0.06, 0.34, -0.04);
        R v33 = sdfCylinder<R>(p32, 0.018, 0.015, 0.004, 5u);
        float3 p34 = p - float3(0.0, 0.3, -0.42);
        R v35 = sdfBox<R>(p34, float3(0.18, 0.13, 0.15), 0.05, 5u);
        Frame f36 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v37 = sdfCylinder<R>(f36.p, float3(0.2, 0.15, -0.22), float3(0.22, 0.85, -0.65), 0.012, 0.0, 5u);
        R v38 = f36.apply(v37);
        R v39 = sdfCylinder<R>(p, float3(-0.22, 0.85, -0.65), float3(0.22, 0.85, -0.65), 0.014, 0.0, 5u);
        R v40 = R.opUnion(v33, v35);
        R v41 = R.opUnion(v40, v38);
        R v42 = R.opUnion(v41, v39);
        R v43 = R.opUnion(v10, v18);
        R v44 = R.opUnion(v43, v26);
        R v45 = R.opUnion(v44, v31);
        R v46 = R.opUnion(v45, v42);
        return v46;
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
