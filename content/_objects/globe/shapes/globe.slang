// Generated from globe.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "brass" 3 "land" 4 "sea" (0 unused).
import sdf;

public struct SlimeGlobe : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.1, 0.0), 0.0)), float3(float2(0.1, 0.015), 0.0)), float3(float2(0.07, 0.03), 0.0)), float3(float2(0.02, 0.04), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.025, 0.115), 0.0)), float3(float2(0.0, 0.115), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.1, 0.0), 0.0)), float3(float2(0.1, 0.015), 0.0)), float3(float2(0.07, 0.03), 0.0)), float3(float2(0.02, 0.04), 0.0)), float3(float2(0.015, 0.1), 0.0)), float3(float2(0.025, 0.115), 0.0)), float3(float2(0.0, 0.115), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.165 + 0.006, 0.006, 0.165 + 0.006));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.004, 0.175, 0.004));
        Aabb b7 = b5.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.15));
        Aabb b9 = b7.join(b8);
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), 23.5));
        Aabb b11 = b10.moved(float3(0.0, 0.29, 0.0));
        Aabb b12 = Aabb.around(float3(0.0, 0.1, 0.0), float3(-0.06, 0.14, 0.0), 0.01);
        Aabb b13 = b2.join(b11);
        Aabb b14 = b13.join(b12);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[8] = { float2(0.0, 0.0), float2(0.1, 0.0), float2(0.1, 0.015), float2(0.07, 0.03), float2(0.02, 0.04), float2(0.015, 0.1), float2(0.025, 0.115), float2(0.0, 0.115) };
        R v2 = sdfPolygon<R, 8>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.29, 0.0);
        Frame f5 = rotated(p4, float3(0.0, 0.0, 1.0), 23.5);
        Frame f6 = rotated(f5.p, float3(1.0, 0.0, 0.0), 90.0);
        Frame f7 = rotated(f6.p, float3(0.0, 1.0, 0.0), 90.0);
        R v8 = sdfCappedTorus<R>(f7.p, 0.165, 0.006, 100.0, 2u);
        R v9 = f7.apply(v8);
        R v10 = f6.apply(v9);
        R v11 = sdfCylinder<R>(f5.p, 0.004, 0.175, 0.0, 2u);
        R v12 = R.opUnion(v10, v11);
        R v13 = sdfSphere<R>(f5.p, 0.15, 4u);
        float v14 = sdfSphere<float>(f5.p, 0.149, 0u);
        float v15 = withNoise3(v14, f5.p, 0.03, 7.0, 3, noise3Factor(0.03, 7.0, 3));
        R v16 = v15 < 0.0 ? v13.withSlot(3u) : v13;
        R v17 = R.opUnion(v12, v16);
        R v18 = f5.apply(v17);
        R v19 = sdfCylinder<R>(p, float3(0.0, 0.1, 0.0), float3(-0.06, 0.14, 0.0), 0.01, 0.0, 2u);
        R v20 = R.opUnion(v3, v18);
        R v21 = R.opUnion(v20, v19);
        return v21;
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
