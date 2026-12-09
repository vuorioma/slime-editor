// Generated from bus_stop.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "glass" 3 "wood" 4 "sign" (0 unused).
import sdf;

public struct SlimeBusStop : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03, 1.2, 0.03));
        Aabb b1 = b0.moved(float3(1.45, 1.2, 0.6));
        Aabb b2 = b1.mirrored(false, false, true);
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.centered(float3(0.0), float3(2.0, 1.55, 2.0));
        Aabb b5 = b4.grown(float3(0.01));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(1.55, 0.15, 0.75));
        Aabb b8 = b7.moved(float3(0.0, 1.9, 0.0));
        Aabb b9 = overlap(b6, b8);
        Aabb b10 = b9.moved(float3(0.0, 0.55, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(1.5, 0.02, 0.65));
        Aabb b12 = b11.moved(float3(0.0, 2.35, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(1.45, 0.02, 0.02));
        Aabb b14 = b13.moved(float3(0.0, 0.06, -0.6));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.02, 0.225, 0.02));
        Aabb b16 = b15.moved(float3(1.0, 0.0, 0.0));
        Aabb b17 = b16.mirrored(true, false, false);
        Aabb b18 = b17.moved(float3(0.0, 0.45, -0.35));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.04, 1.3, 0.04));
        Aabb b20 = b19.moved(float3(1.9, 1.3, 0.6));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.25, 0.025, 0.25));
        Aabb b22 = b21.moved(float3(1.9, 2.5, 0.65));
        Aabb b23 = b3.join(b10);
        Aabb b24 = b23.join(b12);
        Aabb b25 = b24.join(b14);
        Aabb b26 = b25.join(b18);
        Aabb b27 = b26.join(b20);
        Aabb b28 = b27.join(b22);
        Aabb b29 = Aabb.centered(float3(0.0), float3(1.42, 1.05, 0.006));
        Aabb b30 = b29.moved(float3(0.0, 1.25, -0.6));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.006, 1.05, 0.57));
        Aabb b32 = b31.moved(float3(1.45, 1.25, 0.0));
        Aabb b33 = b30.join(b32);
        Aabb b34 = Aabb.centered(float3(0.0), float3(1.2, 0.02, 0.035));
        Aabb b35 = b34.grown(float3(0.0, 0.0, 0.09) * (float3(1.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b36 = b35.moved(float3(0.0, 0.47, -0.35));
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.2, 0.004, 0.2));
        Aabb b38 = b37.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b39 = b38.moved(float3(1.9, 2.5, 0.678));
        Aabb b40 = b28.join(b33);
        Aabb b41 = b40.join(b36);
        Aabb b42 = b41.join(b39);
        return b42;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f1 = mirrorAcross(f0.p, float3(0.0, 0.0, 1.0));
        float3 p2 = f1.p - float3(1.45, 1.2, 0.6);
        R v3 = sdfBox<R>(p2, float3(0.03, 1.2, 0.03), 0.01, 1u);
        R v4 = f1.apply(v3);
        R v5 = f0.apply(v4);
        float3 p6 = p - float3(0.0, 0.55, 0.0);
        Frame f7 = rotated(p6, float3(0.0, 0.0, 1.0), 90.0);
        R v8 = sdfCylinder<R>(f7.p, 2.0, 1.55, 0.0, 1u);
        R v9 = onion(v8, 0.01);
        R v10 = f7.apply(v9);
        float3 p11 = p6 - float3(0.0, 1.9, 0.0);
        R v12 = sdfBox<R>(p11, float3(1.55, 0.15, 0.75), 0.0, 1u);
        R v13 = R.opIntersect(v10, v12);
        float3 p14 = p - float3(0.0, 2.35, 0.0);
        R v15 = sdfBox<R>(p14, float3(1.5, 0.02, 0.65), 0.0, 1u);
        float3 p16 = p - float3(0.0, 0.06, -0.6);
        R v17 = sdfBox<R>(p16, float3(1.45, 0.02, 0.02), 0.0, 1u);
        float3 p18 = p - float3(0.0, 0.45, -0.35);
        Frame f19 = mirrorAcross(p18, float3(1.0, 0.0, 0.0));
        float3 p20 = f19.p - float3(1.0, 0.0, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.02, 0.225, 0.02), 0.0, 1u);
        R v22 = f19.apply(v21);
        float3 p23 = p - float3(1.9, 1.3, 0.6);
        R v24 = sdfCylinder<R>(p23, 0.04, 1.3, 0.0, 1u);
        float3 p25 = p - float3(1.9, 2.5, 0.65);
        R v26 = sdfCylinder<R>(p25, 0.25, 0.025, 0.01, 1u);
        R v27 = R.opUnion(v5, v13);
        R v28 = R.opUnion(v27, v15);
        R v29 = R.opUnion(v28, v17);
        R v30 = R.opUnion(v29, v22);
        R v31 = R.opUnion(v30, v24);
        R v32 = R.opUnion(v31, v26);
        float3 p33 = p - float3(0.0, 1.25, -0.6);
        R v34 = sdfBox<R>(p33, float3(1.42, 1.05, 0.006), 0.0, 2u);
        float3 p35 = p - float3(1.45, 1.25, 0.0);
        R v36 = sdfBox<R>(p35, float3(0.006, 1.05, 0.57), 0.0, 2u);
        R v37 = R.opUnion(v34, v36);
        float3 p38 = p - float3(0.0, 0.47, -0.35);
        float3 p39 = repeatCentered(p38, float3(0.0, 0.0, 0.09), float3(1.0, 1.0, 3.0));
        R v40 = sdfBox<R>(p39, float3(1.2, 0.02, 0.035), 0.008, 3u);
        float3 p41 = p - float3(1.9, 2.5, 0.678);
        Frame f42 = rotated(p41, float3(1.0, 0.0, 0.0), 90.0);
        R v43 = sdfCylinder<R>(f42.p, 0.2, 0.004, 0.0, 4u);
        R v44 = f42.apply(v43);
        R v45 = R.opUnion(v32, v37);
        R v46 = R.opUnion(v45, v40);
        R v47 = R.opUnion(v46, v44);
        return v47;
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
