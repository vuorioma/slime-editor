// Generated from sword.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "brass" 3 "leather" (0 unused).
import sdf;

public struct SlimeSword : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(float3(float2(0.0, -0.025), 0.0), float3(float2(0.68, -0.02), 0.0)), float3(float2(0.78, 0.0), 0.0)), float3(float2(0.68, 0.02), 0.0)), float3(float2(0.0, 0.025), 0.0)), max(max(max(max(float3(float2(0.0, -0.025), 0.0), float3(float2(0.68, -0.02), 0.0)), float3(float2(0.78, 0.0), 0.0)), float3(float2(0.68, 0.02), 0.0)), float3(float2(0.0, 0.025), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.004), float3(b0.hi.xy, 0.004));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.006, 0.03), 0.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.5), float3(b2.hi.xy, 0.5));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b5 = overlap(b1, b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.0125, 0.1, 0.012));
        Aabb b7 = b6.moved(float3(-0.01, 0.0, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b9 = b8.moved(float3(-0.01, 0.1, 0.0));
        Aabb b10 = b9.mirrored(false, true, false);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.028));
        Aabb b12 = b11.moved(float3(-0.21, 0.0, 0.0));
        Aabb b13 = b7.join(b10);
        Aabb b14 = b13.join(b12);
        Aabb b15 = Aabb.around(float3(-0.02, 0.0, 0.0), float3(-0.19, 0.0, 0.0), 0.016);
        Aabb b16 = b5.join(b14);
        Aabb b17 = b16.join(b15);
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b19 = b18.moved(float3(0.0, 0.012, 0.0));
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.004);
        float2 corners3[5] = { float2(0.0, -0.025), float2(0.68, -0.02), float2(0.78, 0.0), float2(0.68, 0.02), float2(0.0, 0.025) };
        R v4 = sdfPolygon<R, 5>(e2.p, corners3, 1u);
        R v5 = e2.apply(v4);
        Frame f6 = rotated(f1.p, float3(0.0, 1.0, 0.0), 90.0);
        Extrusion e7 = extruded(f6.p, 0.5);
        R v8 = sdfRhombus<R>(e7.p, float2(0.006, 0.03), 1u);
        R v9 = e7.apply(v8);
        R v10 = f6.apply(v9);
        R v11 = R.opIntersect(v5, v10);
        float3 p12 = f1.p - float3(0.3, 0.0, 0.0);
        R v13 = sdfBox<R>(p12, float3(0.25, 0.004, 0.006), 0.003, 1u);
        R v14 = R.opSubtract(v11, v13);
        float3 p15 = f1.p - float3(-0.01, 0.0, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.0125, 0.1, 0.012), 0.008, 2u);
        Frame f17 = mirrorAcross(f1.p, float3(0.0, 1.0, 0.0));
        float3 p18 = f17.p - float3(-0.01, 0.1, 0.0);
        R v19 = sdfSphere<R>(p18, 0.016, 2u);
        R v20 = f17.apply(v19);
        float3 p21 = f1.p - float3(-0.21, 0.0, 0.0);
        R v22 = sdfSphere<R>(p21, 0.028, 2u);
        R v23 = R.opUnion(v16, v20);
        R v24 = R.opUnion(v23, v22);
        R v25 = sdfCylinder<R>(f1.p, float3(-0.02, 0.0, 0.0), float3(-0.19, 0.0, 0.0), 0.016, 0.006, 3u);
        R v26 = R.opUnion(v14, v24);
        R v27 = R.opUnion(v26, v25);
        R v28 = f1.apply(v27);
        return v28;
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
