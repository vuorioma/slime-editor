// Generated from rowboat.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "hull" 2 "trim" 3 "seat" 4 "oar" (0 unused).
import sdf;

public struct SlimeRowboat : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.5, 0.48, 0.65));
        Aabb b1 = b0.grown(float3(0.015));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        Aabb b4 = Aabb.centered(float3(0.0), float3(1.0 + 0.02, 0.02, 1.0 + 0.02));
        Aabb b5 = Aabb(min(b4.lo * float3(1.5, 1.0, 0.65), b4.hi * float3(1.5, 1.0, 0.65)), max(b4.lo * float3(1.5, 1.0, 0.65), b4.hi * float3(1.5, 1.0, 0.65)));
        Aabb b6 = Aabb.around(float3(-1.45, -0.04, 0.0), float3(1.45, -0.04, 0.0), length(float2(0.03, 0.03)));
        Aabb b7 = b5.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.125, 0.0175, 0.56));
        Aabb b9 = b8.moved(float3(0.45, -0.12, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.125, 0.0175, 0.59));
        Aabb b11 = b10.moved(float3(-0.4, -0.12, 0.0));
        Aabb b12 = b9.join(b11);
        Aabb b13 = b3.join(b7);
        Aabb b14 = b13.join(b12);
        Aabb b15 = b14.moved(float3(0.0, 0.48, 0.0));
        Aabb b16 = Aabb.around(float3(-1.0, 0.4, 0.3), float3(0.6, 0.4, 0.3), 0.022);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.225, 0.006, 0.07));
        Aabb b18 = b17.moved(float3(0.8, 0.4, 0.3));
        Aabb b19 = b16.join(b18);
        Aabb b20 = b19.mirrored(false, false, true);
        Aabb b21 = b15.join(b20);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.48, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(1.5, 0.48, 0.65), 1u);
        R v2 = onion(v1, 0.015);
        R v3 = sdfPlane<R>(p0, float3(0.0, 1.0, 0.0), 0.0, 1u);
        R v4 = R.opIntersect(v2, v3);
        Frame f5 = scaledUneven(p0, float3(1.5, 1.0, 0.65));
        R v6 = sdfTorus<R>(f5.p, 1.0, 0.02, 2u);
        R v7 = f5.apply(v6);
        R v8 = sdfBeam<R>(p0, float3(-1.45, -0.04, 0.0), float3(1.45, -0.04, 0.0), float2(0.03, 0.03), 0.0, 2u);
        R v9 = R.opUnion(v7, v8);
        float3 p10 = p0 - float3(0.45, -0.12, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.125, 0.0175, 0.56), 0.008, 3u);
        float3 p12 = p0 - float3(-0.4, -0.12, 0.0);
        R v13 = sdfBox<R>(p12, float3(0.125, 0.0175, 0.59), 0.008, 3u);
        R v14 = R.opUnion(v11, v13);
        R v15 = R.opUnion(v4, v9);
        R v16 = R.opUnion(v15, v14);
        Frame f17 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v18 = sdfCylinder<R>(f17.p, float3(-1.0, 0.4, 0.3), float3(0.6, 0.4, 0.3), 0.022, 0.01, 4u);
        float3 p19 = f17.p - float3(0.8, 0.4, 0.3);
        R v20 = sdfBox<R>(p19, float3(0.225, 0.006, 0.07), 0.006, 4u);
        R v21 = R.opUnion(v18, v20);
        R v22 = f17.apply(v21);
        R v23 = R.opUnion(v16, v22);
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
