// Generated from road_barrier.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "red" 3 "white" 4 "black" 5 "lamp" (0 unused).
import sdf;

public struct SlimeRoadBarrier : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.85, 0.0), float3(0.0, 0.02, 0.25), length(float2(0.02, 0.0125)));
        Aabb b1 = b0.mirrored(false, false, true);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.04, 0.01, 0.3));
        Aabb b3 = b2.moved(float3(0.0, 0.01, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.moved(float3(0.65, 0.0, 0.0));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.75, 0.11, 0.0125));
        Aabb b8 = b7.moved(float3(0.0, 0.78, 0.03));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.02, 0.04, 0.02));
        Aabb b10 = b9.moved(float3(0.0, 0.93, 0.03));
        Aabb b11 = Aabb.around(float3(0.0, 0.0, -0.03), float3(0.0, 0.0, 0.03), 0.06);
        Aabb b12 = b11.moved(float3(0.0, 1.0, 0.03));
        Aabb b13 = b6.join(b8);
        Aabb b14 = b13.join(b10);
        Aabb b15 = b14.join(b12);
        return b15;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.65, 0.0, 0.0);
        Frame f2 = mirrorAcross(p1, float3(0.0, 0.0, 1.0));
        R v3 = sdfBeam<R>(f2.p, float3(0.0, 0.85, 0.0), float3(0.0, 0.02, 0.25), float2(0.02, 0.0125), 0.006, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p1 - float3(0.0, 0.01, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.04, 0.01, 0.3), 0.004, 1u);
        R v7 = R.opUnion(v4, v6);
        R v8 = f0.apply(v7);
        float3 p9 = p - float3(0.0, 0.78, 0.03);
        R v10 = sdfBox<R>(p9, float3(0.75, 0.11, 0.0125), 0.006, 3u);
        float3 p11 = p - float3(0.0, 0.78, 0.0);
        float3 p12 = repeatCentered(p11, float3(0.3, 0.0, 0.0), float3(6.0, 1.0, 1.0));
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), 45.0);
        float v14 = sdfBox<float>(f13.p, float3(0.055, 0.2, 0.05), 0.0, 0u);
        float v15 = f13.apply(v14);
        R v16 = v15 < 0.0 ? v10.withSlot(2u) : v10;
        float3 p17 = p - float3(0.0, 0.93, 0.03);
        R v18 = sdfCylinder<R>(p17, 0.02, 0.04, 0.0, 4u);
        float3 p19 = p - float3(0.0, 1.0, 0.03);
        R v20 = sdfCylinder<R>(p19, float3(0.0, 0.0, -0.03), float3(0.0, 0.0, 0.03), 0.06, 0.01, 5u);
        R v21 = R.opUnion(v8, v16);
        R v22 = R.opUnion(v21, v18);
        R v23 = R.opUnion(v22, v20);
        return v23;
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
