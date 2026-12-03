// Generated from camp_chair.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "frame" 2 "fabric" 3 "arm" (0 unused).
import sdf;

public struct SealCampChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.28, 0.0, 0.22), float3(0.28, 0.45, -0.22), 0.01);
        Aabb b1 = b0.join(Aabb.around(float3(0.28, 0.45, -0.22), float3(0.28, 0.9, -0.32), 0.01));
        Aabb b2 = Aabb.around(float3(0.28, 0.0, -0.22), float3(0.28, 0.62, 0.22), 0.01);
        Aabb b3 = Aabb.around(float3(0.28, 0.62, 0.22), float3(0.28, 0.62, -0.24), 0.01);
        Aabb b4 = b1.join(b2);
        Aabb b5 = b4.join(b3);
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = Aabb.around(float3(-0.28, 0.04, 0.22), float3(0.28, 0.04, 0.22), 0.008);
        Aabb b8 = b7.mirrored(false, false, true);
        Aabb b9 = Aabb.around(float3(-0.28, 0.42, 0.2), float3(0.28, 0.42, 0.2), 0.008);
        Aabb b10 = b6.join(b8);
        Aabb b11 = b10.join(b9);
        Aabb b12 = Aabb.around(float3(-0.27, 0.0, 0.0), float3(0.27, 0.0, 0.0), 0.55);
        Aabb b13 = b12.grown(float3(0.003));
        Aabb b14 = b13.moved(float3(0.0, 0.95, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.28, 0.1, 0.22));
        Aabb b16 = b15.moved(float3(0.0, 0.4, 0.0));
        Aabb b17 = overlap(b14, b16);
        Aabb b18 = Aabb.around(float3(-0.27, 0.0, 0.45), float3(0.27, 0.0, 0.45), 0.5);
        Aabb b19 = b18.grown(float3(0.003));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.28, 0.21, 0.1));
        Aabb b21 = overlap(b19, b20);
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b23 = b22.moved(float3(0.0, 0.67, -0.29));
        Aabb b24 = b17.join(b23);
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.03, 0.015, 0.2));
        Aabb b26 = b25.moved(float3(0.29, 0.64, 0.0));
        Aabb b27 = b26.mirrored(true, false, false);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.035 + 0.002, 0.025, 0.035 + 0.002));
        Aabb b29 = b28.moved(float3(0.32, 0.6, 0.15));
        Aabb b30 = b11.join(b24);
        Aabb b31 = b30.join(b27);
        Aabb b32 = b31.join(b29);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfCapsule<R>(f0.p, float3(0.28, 0.0, 0.22), float3(0.28, 0.45, -0.22), 0.01, 1u);
        R v2 = sdfCapsule<R>(f0.p, float3(0.28, 0.45, -0.22), float3(0.28, 0.9, -0.32), 0.01, 1u);
        R v3 = R.opUnion(v1, v2);
        R v4 = sdfCapsule<R>(f0.p, float3(0.28, 0.0, -0.22), float3(0.28, 0.62, 0.22), 0.01, 1u);
        R v5 = sdfCapsule<R>(f0.p, float3(0.28, 0.62, 0.22), float3(0.28, 0.62, -0.24), 0.01, 1u);
        R v6 = R.opUnion(v3, v4);
        R v7 = R.opUnion(v6, v5);
        R v8 = f0.apply(v7);
        Frame f9 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v10 = sdfCylinder<R>(f9.p, float3(-0.28, 0.04, 0.22), float3(0.28, 0.04, 0.22), 0.008, 0.0, 1u);
        R v11 = f9.apply(v10);
        R v12 = sdfCylinder<R>(p, float3(-0.28, 0.42, 0.2), float3(0.28, 0.42, 0.2), 0.008, 0.0, 1u);
        R v13 = R.opUnion(v8, v11);
        R v14 = R.opUnion(v13, v12);
        float3 p15 = p - float3(0.0, 0.95, 0.0);
        R v16 = sdfCylinder<R>(p15, float3(-0.27, 0.0, 0.0), float3(0.27, 0.0, 0.0), 0.55, 0.0, 2u);
        R v17 = onion(v16, 0.003);
        float3 p18 = p - float3(0.0, 0.4, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.28, 0.1, 0.22), 0.0, 2u);
        R v20 = R.opIntersect(v17, v19);
        float3 p21 = p - float3(0.0, 0.67, -0.29);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), -12.0);
        R v23 = sdfCylinder<R>(f22.p, float3(-0.27, 0.0, 0.45), float3(0.27, 0.0, 0.45), 0.5, 0.0, 2u);
        R v24 = onion(v23, 0.003);
        R v25 = sdfBox<R>(f22.p, float3(0.28, 0.21, 0.1), 0.0, 2u);
        R v26 = R.opIntersect(v24, v25);
        R v27 = f22.apply(v26);
        R v28 = R.opUnion(v20, v27);
        Frame f29 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p30 = f29.p - float3(0.29, 0.64, 0.0);
        R v31 = sdfBox<R>(p30, float3(0.03, 0.015, 0.2), 0.012, 3u);
        R v32 = f29.apply(v31);
        float3 p33 = p - float3(0.32, 0.6, 0.15);
        R v34 = sdfTube<R>(p33, 0.035, 0.002, 0.025, 1u);
        R v35 = R.opUnion(v14, v28);
        R v36 = R.opUnion(v35, v32);
        R v37 = R.opUnion(v36, v34);
        return v37;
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
