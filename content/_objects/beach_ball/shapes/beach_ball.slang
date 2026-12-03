// Generated from beach_ball.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "yellow" 3 "blue" 4 "red" (0 unused).
import sdf;

public struct SealBeachBall : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.012, 0.006, 0.012));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 0.2));
        Aabb b4 = b0.join(b3);
        Aabb b5 = b4.moved(float3(0.0, 0.2, 0.0));
        return b5;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.2, 0.0);
        R v1 = sdfSphere<R>(p0, 0.2, 4u);
        Frame f2 = rotated(p0, float3(0.0, 1.0, 0.0), 300.0);
        float v3 = sdfPlane<float>(f2.p, float3(0.0, 0.0, 1.0), 0.0, 0u);
        Frame f4 = rotated(f2.p, float3(0.0, 1.0, 0.0), 60.0);
        float v5 = sdfPlane<float>(f4.p, float3(0.0, 0.0, -1.0), 0.0, 0u);
        float v6 = f4.apply(v5);
        float v7 = float.opIntersect(v3, v6);
        float v8 = f2.apply(v7);
        R v9 = v8 < 0.0 ? v1.withSlot(3u) : v1;
        Frame f10 = rotated(p0, float3(0.0, 1.0, 0.0), 120.0);
        float v11 = sdfPlane<float>(f10.p, float3(0.0, 0.0, 1.0), 0.0, 0u);
        Frame f12 = rotated(f10.p, float3(0.0, 1.0, 0.0), 60.0);
        float v13 = sdfPlane<float>(f12.p, float3(0.0, 0.0, -1.0), 0.0, 0u);
        float v14 = f12.apply(v13);
        float v15 = float.opIntersect(v11, v14);
        float v16 = f10.apply(v15);
        R v17 = v16 < 0.0 ? v9.withSlot(3u) : v9;
        Frame f18 = rotated(p0, float3(0.0, 1.0, 0.0), 240.0);
        float v19 = sdfPlane<float>(f18.p, float3(0.0, 0.0, 1.0), 0.0, 0u);
        Frame f20 = rotated(f18.p, float3(0.0, 1.0, 0.0), 60.0);
        float v21 = sdfPlane<float>(f20.p, float3(0.0, 0.0, -1.0), 0.0, 0u);
        float v22 = f20.apply(v21);
        float v23 = float.opIntersect(v19, v22);
        float v24 = f18.apply(v23);
        R v25 = v24 < 0.0 ? v17.withSlot(2u) : v17;
        Frame f26 = rotated(p0, float3(0.0, 1.0, 0.0), 60.0);
        float v27 = sdfPlane<float>(f26.p, float3(0.0, 0.0, 1.0), 0.0, 0u);
        Frame f28 = rotated(f26.p, float3(0.0, 1.0, 0.0), 60.0);
        float v29 = sdfPlane<float>(f28.p, float3(0.0, 0.0, -1.0), 0.0, 0u);
        float v30 = f28.apply(v29);
        float v31 = float.opIntersect(v27, v30);
        float v32 = f26.apply(v31);
        R v33 = v32 < 0.0 ? v25.withSlot(2u) : v25;
        float3 p34 = p0 - float3(0.0, 0.18, 0.0);
        float v35 = sdfCylinder<float>(p34, 0.07, 0.03, 0.0, 0u);
        float3 p36 = p0 - float3(0.0, -0.18, 0.0);
        float v37 = sdfCylinder<float>(p36, 0.07, 0.03, 0.0, 0u);
        float v38 = float.opUnion(v35, v37);
        R v39 = v38 < 0.0 ? v33.withSlot(1u) : v33;
        float3 p40 = p0 - float3(0.0, 0.0, 0.2);
        Frame f41 = rotated(p40, float3(1.0, 0.0, 0.0), 90.0);
        R v42 = sdfCylinder<R>(f41.p, 0.012, 0.006, 0.004, 1u);
        R v43 = f41.apply(v42);
        R v44 = R.opUnion(v39, v43);
        return v44;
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
