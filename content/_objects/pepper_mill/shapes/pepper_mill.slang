// Generated from pepper_mill.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "steel" 3 "salt" (0 unused).
import sdf;

public struct SlimePepperMill : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.03, 0.0), 0.0)), float3(float2(0.031, 0.01), 0.0)), float3(float2(0.022, 0.07), 0.0)), float3(float2(0.02, 0.1), 0.0)), float3(float2(0.026, 0.14), 0.0)), float3(float2(0.026, 0.145), 0.0)), float3(float2(0.0, 0.145), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.03, 0.0), 0.0)), float3(float2(0.031, 0.01), 0.0)), float3(float2(0.022, 0.07), 0.0)), float3(float2(0.02, 0.1), 0.0)), float3(float2(0.026, 0.14), 0.0)), float3(float2(0.026, 0.145), 0.0)), float3(float2(0.0, 0.145), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.027, 0.0), 0.0)), float3(float2(0.022, 0.035), 0.0)), float3(float2(0.01, 0.06), 0.0)), float3(float2(0.0, 0.065), 0.0)), max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.027, 0.0), 0.0)), float3(float2(0.022, 0.035), 0.0)), float3(float2(0.01, 0.06), 0.0)), float3(float2(0.0, 0.065), 0.0)));
        float r4 = max(abs(b3.lo.x + 0.0), abs(b3.hi.x + 0.0));
        Aabb b5 = Aabb(float3(-r4, b3.lo.y, -r4), float3(r4, b3.hi.y, r4));
        Aabb b6 = b5.moved(float3(0.0, 0.145, 0.0));
        Aabb b7 = b2.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b9 = b8.moved(float3(0.0, 0.214, 0.0));
        Aabb b10 = Aabb(float3(-(0.018 + 0.001)), float3((0.018 + 0.001), min(0.0 + 0.001, (0.018 + 0.001)), (0.018 + 0.001)));
        Aabb b11 = b10.moved(float3(0.08, 0.075, 0.0));
        Aabb b12 = b9.join(b11);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.016, 0.035, 0.016));
        Aabb b14 = b13.moved(float3(0.08, 0.035, 0.0));
        Aabb b15 = b7.join(b12);
        Aabb b16 = b15.join(b14);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[8] = { float2(0.0, 0.0), float2(0.03, 0.0), float2(0.031, 0.01), float2(0.022, 0.07), float2(0.02, 0.1), float2(0.026, 0.14), float2(0.026, 0.145), float2(0.0, 0.145) };
        R v2 = sdfPolygon<R, 8>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.145, 0.0);
        Frame f5 = revolved(p4, 0.0);
        float2 corners6[5] = { float2(0.0, 0.0), float2(0.027, 0.0), float2(0.022, 0.035), float2(0.01, 0.06), float2(0.0, 0.065) };
        R v7 = sdfPolygon<R, 5>(f5.p, corners6, 1u);
        R v8 = f5.apply(v7);
        R v9 = R.opUnion(v3, v8);
        float3 p10 = p - float3(0.0, 0.214, 0.0);
        R v11 = sdfSphere<R>(p10, 0.008, 2u);
        float3 p12 = p - float3(0.08, 0.075, 0.0);
        R v13 = sdfBowl<R>(p12, 0.018, 0.0, 0.001, 2u);
        R v14 = R.opUnion(v11, v13);
        float3 p15 = p - float3(0.08, 0.035, 0.0);
        R v16 = sdfCylinder<R>(p15, 0.016, 0.035, 0.003, 3u);
        R v17 = R.opUnion(v9, v14);
        R v18 = R.opUnion(v17, v16);
        return v18;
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
