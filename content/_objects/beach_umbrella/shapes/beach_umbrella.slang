// Generated from beach_umbrella.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "sand" 2 "pole" 3 "white" 4 "red" (0 unused).
import sdf;

public struct SealBeachUmbrella : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.25, 1.0), b0.hi * float3(1.0, 0.25, 1.0)), max(b0.lo * float3(1.0, 0.25, 1.0), b0.hi * float3(1.0, 0.25, 1.0)));
        Aabb b2 = Aabb.around(float3(0.0, -0.1, 0.0), float3(0.0, 2.15, 0.0), 0.02);
        Aabb b3 = Aabb.centered(float3(0.0), float3(max(0.9, 0.02), 0.175, max(0.9, 0.02)));
        Aabb b4 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b5 = overlap(b3, b4);
        Aabb b6 = b5.grown(float3(0.003));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b8 = Aabb(min(b7.lo * float3(0.3, 1.0, 1.0), b7.hi * float3(0.3, 1.0, 1.0)), max(b7.lo * float3(0.3, 1.0, 1.0), b7.hi * float3(0.3, 1.0, 1.0)));
        Aabb b9 = b8.moved(float3(0.85, -0.17, 0.0));
        Aabb b10 = b9.aroundY();
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b12 = b11.moved(float3(0.0, 0.18, 0.0));
        Aabb b13 = b6.join(b10);
        Aabb b14 = b13.join(b12);
        Aabb b15 = b14.moved(float3(0.0, 1.9, 0.0));
        Aabb b16 = b2.join(b15);
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 0.0, 1.0), -8.0));
        Aabb b18 = b1.join(b17);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = scaledUneven(p, float3(1.0, 0.25, 1.0));
        R v1 = sdfSphere<R>(f0.p, 0.25, 1u);
        R v2 = f0.apply(v1);
        Frame f3 = rotated(p, float3(0.0, 0.0, 1.0), -8.0);
        R v4 = sdfCylinder<R>(f3.p, float3(0.0, -0.1, 0.0), float3(0.0, 2.15, 0.0), 0.02, 0.0, 2u);
        float3 p5 = f3.p - float3(0.0, 1.9, 0.0);
        R v6 = sdfCone<R>(p5, 0.175, 0.9, 0.02, 4u);
        R v7 = sdfPlane<R>(p5, float3(0.0, 1.0, 0.0), 0.15, 4u);
        R v8 = R.opIntersect(v6, v7);
        R v9 = onion(v8, 0.003);
        Frame f10 = repeatedPolar(p5, 4);
        Frame f11 = rotated(f10.p, float3(0.0, 1.0, 0.0), 22.5);
        float v12 = sdfPlane<float>(f11.p, float3(0.0, 0.0, 1.0), 0.0, 0u);
        Frame f13 = rotated(f11.p, float3(0.0, 1.0, 0.0), 45.0);
        float v14 = sdfPlane<float>(f13.p, float3(0.0, 0.0, -1.0), 0.0, 0u);
        float v15 = f13.apply(v14);
        float v16 = float.opIntersect(v12, v15);
        float v17 = f11.apply(v16);
        float v18 = f10.apply(v17);
        R v19 = v18 < 0.0 ? v9.withSlot(3u) : v9;
        Frame f20 = repeatedPolar(p5, 16);
        float3 p21 = f20.p - float3(0.85, -0.17, 0.0);
        Frame f22 = scaledUneven(p21, float3(0.3, 1.0, 1.0));
        R v23 = sdfSphere<R>(f22.p, 0.06, 4u);
        R v24 = f22.apply(v23);
        R v25 = f20.apply(v24);
        float3 p26 = p5 - float3(0.0, 0.18, 0.0);
        R v27 = sdfSphere<R>(p26, 0.035, 2u);
        R v28 = R.opUnion(v19, v25);
        R v29 = R.opUnion(v28, v27);
        R v30 = R.opUnion(v4, v29);
        R v31 = f3.apply(v30);
        R v32 = R.opUnion(v2, v31);
        return v32;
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
