// Generated from speaker.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "baffle" 3 "cone" 4 "surround" 5 "cap" (0 unused).
import sdf;

public struct SlimeSpeaker : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.1, 0.165, 0.115));
        Aabb b1 = b0.moved(float3(0.0, 0.165, -0.01));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.1, 0.165, 0.01));
        Aabb b3 = b2.moved(float3(0.0, 0.165, 0.11));
        Aabb b4 = Aabb(float3(-(0.07 + 0.0015)), float3((0.07 + 0.0015), min(0.0 + 0.0015, (0.07 + 0.0015)), (0.07 + 0.0015)));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.072 + 0.003, 0.003, 0.072 + 0.003));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b9 = Aabb(min(b8.lo * float3(1.0, 1.0, 0.5), b8.hi * float3(1.0, 1.0, 0.5)), max(b8.lo * float3(1.0, 1.0, 0.5), b8.hi * float3(1.0, 1.0, 0.5)));
        Aabb b10 = b5.join(b7);
        Aabb b11 = b10.join(b9);
        Aabb b12 = b11.moved(float3(0.0, 0.14, 0.12));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.028, 0.002, 0.028));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.014));
        Aabb b16 = Aabb(min(b15.lo * float3(1.0, 1.0, 0.6), b15.hi * float3(1.0, 1.0, 0.6)), max(b15.lo * float3(1.0, 1.0, 0.6), b15.hi * float3(1.0, 1.0, 0.6)));
        Aabb b17 = b14.join(b16);
        Aabb b18 = b17.moved(float3(0.0, 0.27, 0.12));
        Aabb b19 = b1.join(b3);
        Aabb b20 = b19.join(b12);
        Aabb b21 = b20.join(b18);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.165, -0.01);
        R v1 = sdfBox<R>(p0, float3(0.1, 0.165, 0.115), 0.006, 1u);
        float3 p2 = p - float3(0.0, 0.165, 0.11);
        R v3 = sdfBox<R>(p2, float3(0.1, 0.165, 0.01), 0.004, 2u);
        float3 p4 = p - float3(0.0, 0.04, 0.12);
        Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), 90.0);
        R v6 = sdfCylinder<R>(f5.p, 0.018, 0.05, 0.0, 2u);
        R v7 = f5.apply(v6);
        R v8 = R.opSubtract(v3, v7);
        float3 p9 = p - float3(0.0, 0.14, 0.12);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v11 = sdfBowl<R>(f10.p, 0.07, 0.0, 0.0015, 3u);
        R v12 = f10.apply(v11);
        Frame f13 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        R v14 = sdfTorus<R>(f13.p, 0.072, 0.003, 4u);
        R v15 = f13.apply(v14);
        Frame f16 = scaledUneven(p9, float3(1.0, 1.0, 0.5));
        R v17 = sdfSphere<R>(f16.p, 0.022, 5u);
        R v18 = f16.apply(v17);
        R v19 = R.opUnion(v12, v15);
        R v20 = R.opUnion(v19, v18);
        float3 p21 = p - float3(0.0, 0.27, 0.12);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 90.0);
        R v23 = sdfCylinder<R>(f22.p, 0.028, 0.002, 0.0, 4u);
        R v24 = f22.apply(v23);
        Frame f25 = scaledUneven(p21, float3(1.0, 1.0, 0.6));
        R v26 = sdfSphere<R>(f25.p, 0.014, 5u);
        R v27 = f25.apply(v26);
        R v28 = R.opUnion(v24, v27);
        R v29 = R.opUnion(v1, v8);
        R v30 = R.opUnion(v29, v20);
        R v31 = R.opUnion(v30, v28);
        return v31;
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
