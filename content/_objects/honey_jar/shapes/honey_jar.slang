// Generated from honey_jar.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glass" 2 "honey" 3 "cloth" 4 "string" 5 "wood" (0 unused).
import sdf;

public struct SlimeHoneyJar : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(float3(float2(0.0, -0.05), 0.0), float3(float2(0.04, -0.05), 0.0)), float3(float2(0.045, -0.03), 0.0)), float3(float2(0.045, 0.04), 0.0)), float3(float2(0.033, 0.055), 0.0)), float3(float2(0.033, 0.065), 0.0)), float3(float2(0.0, 0.065), 0.0)), max(max(max(max(max(max(float3(float2(0.0, -0.05), 0.0), float3(float2(0.04, -0.05), 0.0)), float3(float2(0.045, -0.03), 0.0)), float3(float2(0.045, 0.04), 0.0)), float3(float2(0.033, 0.055), 0.0)), float3(float2(0.033, 0.065), 0.0)), float3(float2(0.0, 0.065), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.05, 0.0));
        Aabb b4 = Aabb(min(min(min(min(float3(float2(0.0, -0.043), 0.0), float3(float2(0.039, -0.043), 0.0)), float3(float2(0.0425, -0.03), 0.0)), float3(float2(0.0425, 0.03), 0.0)), float3(float2(0.0, 0.03), 0.0)), max(max(max(max(float3(float2(0.0, -0.043), 0.0), float3(float2(0.039, -0.043), 0.0)), float3(float2(0.0425, -0.03), 0.0)), float3(float2(0.0425, 0.03), 0.0)), float3(float2(0.0, 0.03), 0.0)));
        float r5 = max(abs(b4.lo.x + 0.0), abs(b4.hi.x + 0.0));
        Aabb b6 = Aabb(float3(-r5, b4.lo.y, -r5), float3(r5, b4.hi.y, r5));
        Aabb b7 = b6.moved(float3(0.0, 0.045, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.045));
        Aabb b9 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b10 = overlap(b8, b9);
        Aabb b11 = b10.grown(float3(abs(0.002)));
        Aabb b12 = b11.moved(float3(0.0, 0.118, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(max(0.045, 0.036), 0.01, max(0.045, 0.036)));
        Aabb b14 = b13.moved(float3(0.0, 0.11, 0.0));
        Aabb b15 = b12.join(b14);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.037 + 0.0015, 0.0015, 0.037 + 0.0015));
        Aabb b17 = b16.moved(float3(0.0, 0.11, 0.0));
        Aabb b18 = Aabb.around(float3(0.03, 0.0, 0.05), float3(0.09, 0.13, 0.06), 0.004);
        Aabb b19 = Aabb.around(float3(0.031, 0.003, 0.05), float3(0.04, 0.025, 0.052), 0.013);
        Aabb b20 = b18.join(b19);
        Aabb b21 = b3.join(b7);
        Aabb b22 = b21.join(b15);
        Aabb b23 = b22.join(b17);
        Aabb b24 = b23.join(b20);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        Frame f1 = revolved(p0, 0.0);
        float2 corners2[7] = { float2(0.0, -0.05), float2(0.04, -0.05), float2(0.045, -0.03), float2(0.045, 0.04), float2(0.033, 0.055), float2(0.033, 0.065), float2(0.0, 0.065) };
        R v3 = sdfPolygon<R, 7>(f1.p, corners2, 1u);
        R v4 = f1.apply(v3);
        float3 p5 = p - float3(0.0, 0.06, 0.0);
        R v6 = sdfCylinder<R>(p5, 0.028, 0.05, 0.0, 1u);
        R v7 = R.opSubtract(v4, v6);
        float3 p8 = p - float3(0.0, 0.045, 0.0);
        Frame f9 = revolved(p8, 0.0);
        float2 corners10[5] = { float2(0.0, -0.043), float2(0.039, -0.043), float2(0.0425, -0.03), float2(0.0425, 0.03), float2(0.0, 0.03) };
        R v11 = sdfPolygon<R, 5>(f9.p, corners10, 2u);
        R v12 = f9.apply(v11);
        float3 p13 = p - float3(0.0, 0.118, 0.0);
        R v14 = sdfSphere<R>(p13, 0.045, 3u);
        R v15 = sdfPlane<R>(p13, float3(0.0, -1.0, 0.0), 0.0, 3u);
        R v16 = R.opIntersect(v14, v15);
        R v17 = withNoise3(v16, p13, 0.002, 40.0, 1, noise3Factor(0.002, 40.0, 1));
        float3 p18 = p - float3(0.0, 0.11, 0.0);
        R v19 = sdfCone<R>(p18, 0.01, 0.045, 0.036, 3u);
        R v20 = R.opUnion(v17, v19);
        float3 p21 = p - float3(0.0, 0.11, 0.0);
        R v22 = sdfTorus<R>(p21, 0.037, 0.0015, 4u);
        R v23 = sdfCylinder<R>(p, float3(0.03, 0.0, 0.05), float3(0.09, 0.13, 0.06), 0.004, 0.002, 5u);
        R v24 = sdfCylinder<R>(p, float3(0.031, 0.003, 0.05), float3(0.04, 0.025, 0.052), 0.013, 0.004, 5u);
        R v25 = R.opUnion(v23, v24);
        R v26 = R.opUnion(v7, v12);
        R v27 = R.opUnion(v26, v20);
        R v28 = R.opUnion(v27, v22);
        R v29 = R.opUnion(v28, v25);
        return v29;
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
