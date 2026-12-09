// Generated from brick_chimney.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brick" 2 "stone" 3 "clay" (0 unused).
import sdf;

public struct SlimeBrickChimney : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.4, 0.8, 0.4));
        Aabb b1 = b0.moved(float3(0.0, 0.8, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.45, 0.06, 0.45));
        Aabb b3 = b2.moved(float3(0.0, 1.4, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.46, 0.04, 0.46));
        Aabb b6 = b5.moved(float3(0.0, 1.64, 0.0));
        Aabb b7 = Aabb(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.12, 0.0), 0.0)), float3(float2(0.1, 0.08), 0.0)), float3(float2(0.09, 0.3), 0.0)), float3(float2(0.11, 0.32), 0.0)), float3(float2(0.11, 0.35), 0.0)), float3(float2(0.0, 0.35), 0.0)), max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.12, 0.0), 0.0)), float3(float2(0.1, 0.08), 0.0)), float3(float2(0.09, 0.3), 0.0)), float3(float2(0.11, 0.32), 0.0)), float3(float2(0.11, 0.35), 0.0)), float3(float2(0.0, 0.35), 0.0)));
        float r8 = max(abs(b7.lo.x + 0.0), abs(b7.hi.x + 0.0));
        Aabb b9 = Aabb(float3(-r8, b7.lo.y, -r8), float3(r8, b7.hi.y, r8));
        Aabb b10 = b9.moved(float3(0.18, 1.68, 0.0));
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = b4.join(b6);
        Aabb b13 = b12.join(b11);
        return b13;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.8, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.4, 0.8, 0.4), 0.01, 1u);
        float3 p2 = p - float3(0.0, 1.4, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.45, 0.06, 0.45), 0.01, 1u);
        R v4 = R.opUnion(v1, v3);
        float3 p5 = p - float3(0.0, 1.64, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.46, 0.04, 0.46), 0.01, 2u);
        Frame f7 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p8 = f7.p - float3(0.18, 1.68, 0.0);
        Frame f9 = revolved(p8, 0.0);
        float2 corners10[7] = { float2(0.0, 0.0), float2(0.12, 0.0), float2(0.1, 0.08), float2(0.09, 0.3), float2(0.11, 0.32), float2(0.11, 0.35), float2(0.0, 0.35) };
        R v11 = sdfPolygon<R, 7>(f9.p, corners10, 3u);
        R v12 = f9.apply(v11);
        R v13 = sdfCylinder<R>(p8, 0.07, 0.4, 0.0, 3u);
        R v14 = R.opSubtract(v12, v13);
        R v15 = f7.apply(v14);
        R v16 = R.opUnion(v4, v6);
        R v17 = R.opUnion(v16, v15);
        return v17;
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
