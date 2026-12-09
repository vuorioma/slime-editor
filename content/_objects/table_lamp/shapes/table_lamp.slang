// Generated from table_lamp.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "ceramic" 2 "brass" 3 "bulb" 4 "shade" (0 unused).
import sdf;

public struct SlimeTableLamp : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.1, 0.08), 0.0)), float3(float2(0.11, 0.15), 0.0)), float3(float2(0.08, 0.24), 0.0)), float3(float2(0.03, 0.28), 0.0)), float3(float2(0.0, 0.28), 0.0)), max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.1, 0.08), 0.0)), float3(float2(0.11, 0.15), 0.0)), float3(float2(0.08, 0.24), 0.0)), float3(float2(0.03, 0.28), 0.0)), float3(float2(0.0, 0.28), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.0, 0.0));
        Aabb b4 = Aabb.around(float3(0.0, 0.28, 0.0), float3(0.0, 0.36, 0.0), 0.012);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.018, 0.01, 0.018));
        Aabb b6 = b5.moved(float3(0.0, 0.37, 0.0));
        Aabb b7 = b4.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b9 = b8.moved(float3(0.0, 0.4, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(max(0.17, 0.11), 0.11, max(0.17, 0.11)));
        Aabb b11 = b10.moved(float3(0.0, 0.43, 0.0));
        Aabb b12 = b3.join(b7);
        Aabb b13 = b12.join(b9);
        Aabb b14 = b13.join(b11);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0, 0.0);
        Frame f1 = revolved(p0, 0.0);
        float2 corners2[7] = { float2(0.0, 0.0), float2(0.07, 0.0), float2(0.1, 0.08), float2(0.11, 0.15), float2(0.08, 0.24), float2(0.03, 0.28), float2(0.0, 0.28) };
        R v3 = sdfPolygon<R, 7>(f1.p, corners2, 1u);
        R v4 = f1.apply(v3);
        R v5 = sdfCylinder<R>(p, float3(0.0, 0.28, 0.0), float3(0.0, 0.36, 0.0), 0.012, 0.0, 2u);
        float3 p6 = p - float3(0.0, 0.37, 0.0);
        R v7 = sdfCylinder<R>(p6, 0.018, 0.01, 0.0, 2u);
        R v8 = R.opUnion(v5, v7);
        float3 p9 = p - float3(0.0, 0.4, 0.0);
        R v10 = sdfSphere<R>(p9, 0.03, 3u);
        float3 p11 = p - float3(0.0, 0.43, 0.0);
        R v12 = sdfCone<R>(p11, 0.11, 0.17, 0.11, 4u);
        float3 p13 = p - float3(0.0, 0.43, 0.0);
        R v14 = sdfCone<R>(p13, 0.12, 0.165, 0.105, 4u);
        float3 p15 = p - float3(0.0, 0.43, 0.0);
        Frame f16 = repeatedPolar(p15, 24);
        float3 p17 = f16.p - float3(0.145, 0.0, 0.0);
        Frame f18 = rotated(p17, float3(0.0, 0.0, 1.0), 15.0);
        R v19 = sdfCylinder<R>(f18.p, 0.006, 0.13, 0.0, 4u);
        R v20 = f18.apply(v19);
        R v21 = f16.apply(v20);
        R v22 = R.opSubtract(v12, v14);
        R v23 = R.opSubtract(v22, v21);
        R v24 = R.opUnion(v4, v8);
        R v25 = R.opUnion(v24, v10);
        R v26 = R.opUnion(v25, v23);
        return v26;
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
