// Generated from avocado.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "flesh" 2 "pale" 3 "skin" 4 "stone" (0 unused).
import sdf;

public struct SealAvocado : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-0.035, -0.035, 0.0), float3(0.035, 1.7320508 * (0.035 - 0.02) + 0.02, 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b4 = b3.grown(float3(abs(7e-04)));
        Aabb b5 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b6 = overlap(b4, b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b8 = Aabb(min(b7.lo * float3(1.1, 1.0, 1.0), b7.hi * float3(1.1, 1.0, 1.0)), max(b7.lo * float3(1.1, 1.0, 1.0), b7.hi * float3(1.1, 1.0, 1.0)));
        Aabb b9 = b8.moved(float3(0.012, 0.0, 0.0));
        Aabb b10 = b6.join(b9);
        Aabb b11 = b10.moved(float3(0.0, 0.035, 0.0));
        Aabb b12 = Aabb(float3(-0.035, -0.035, 0.0), float3(0.035, 1.7320508 * (0.035 - 0.02) + 0.02, 0.0));
        float r13 = max(abs(b12.lo.x + 0.0), abs(b12.hi.x + 0.0));
        Aabb b14 = Aabb(float3(-r13, b12.lo.y, -r13), float3(r13, b12.hi.y, r13));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b16 = b15.grown(float3(abs(7e-04)));
        Aabb b17 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b18 = overlap(b16, b17);
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b20 = b19.moved(float3(0.0, 0.0, 0.08));
        Aabb b21 = b11.join(b20);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        Frame f2 = revolved(f1.p, 0.0);
        R v3 = sdfEgg<R>(f2.p, 0.035, 0.02, 3u);
        R v4 = f2.apply(v3);
        R v5 = f1.apply(v4);
        R v6 = withNoise3(v5, p0, 7e-04, 80.0, 1, noise3Factor(7e-04, 80.0, 1));
        R v7 = sdfPlane<R>(p0, float3(0.0, 1.0, 0.0), 0.0, 3u);
        R v8 = R.opIntersect(v6, v7);
        float3 p9 = p0 - float3(0.01, 0.0, 0.0);
        Frame f10 = scaledUneven(p9, float3(1.1, 1.0, 1.0));
        float v11 = sdfSphere<float>(f10.p, 0.028, 0u);
        float v12 = f10.apply(v11);
        float v13 = sdfPlane<float>(p0, float3(0.0, -1.0, 0.0), 0.003, 0u);
        float v14 = float.opIntersect(v12, v13);
        R v15 = v14 < 0.0 ? v8.withSlot(2u) : v8;
        float v16 = sdfPlane<float>(p0, float3(0.0, -1.0, 0.0), 0.005, 0u);
        R v17 = v16 < 0.0 ? v15.withSlot(1u) : v15;
        float3 p18 = p0 - float3(0.012, 0.0, 0.0);
        Frame f19 = scaledUneven(p18, float3(1.1, 1.0, 1.0));
        R v20 = sdfSphere<R>(f19.p, 0.02, 4u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v17, v21);
        float3 p23 = p - float3(0.0, 0.0, 0.08);
        Frame f24 = rotated(p23, float3(1.0, 0.0, 0.0), 180.0);
        Frame f25 = rotated(f24.p, float3(0.0, 0.0, 1.0), -90.0);
        Frame f26 = revolved(f25.p, 0.0);
        R v27 = sdfEgg<R>(f26.p, 0.035, 0.02, 3u);
        R v28 = f26.apply(v27);
        R v29 = f25.apply(v28);
        R v30 = withNoise3(v29, f24.p, 7e-04, 80.0, 1, noise3Factor(7e-04, 80.0, 1));
        R v31 = sdfPlane<R>(f24.p, float3(0.0, 1.0, 0.0), 0.0, 3u);
        R v32 = R.opIntersect(v30, v31);
        float3 p33 = f24.p - float3(0.01, 0.0, 0.0);
        Frame f34 = scaledUneven(p33, float3(1.1, 1.0, 1.0));
        float v35 = sdfSphere<float>(f34.p, 0.028, 0u);
        float v36 = f34.apply(v35);
        float v37 = sdfPlane<float>(f24.p, float3(0.0, -1.0, 0.0), 0.003, 0u);
        float v38 = float.opIntersect(v36, v37);
        R v39 = v38 < 0.0 ? v32.withSlot(2u) : v32;
        float v40 = sdfPlane<float>(f24.p, float3(0.0, -1.0, 0.0), 0.005, 0u);
        R v41 = v40 < 0.0 ? v39.withSlot(1u) : v39;
        R v42 = f24.apply(v41);
        R v43 = R.opUnion(v22, v42);
        return v43;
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
