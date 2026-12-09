// Generated from gas_cylinder.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "brass" 3 "steel" (0 unused).
import sdf;

public struct SlimeGasCylinder : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.105 + 0.005, 0.04, 0.105 + 0.005));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.45, 0.11));
        Aabb b3 = b2.moved(float3(0.0, 0.55, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 0.6, 1.0), b4.hi * float3(1.0, 0.6, 1.0)), max(b4.lo * float3(1.0, 0.6, 1.0), b4.hi * float3(1.0, 0.6, 1.0)));
        Aabb b6 = b5.moved(float3(0.0, 0.98, 0.0));
        Aabb b7 = b1.join(b3);
        Aabb b8 = b7.join(b6);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.025, 0.03, 0.025));
        Aabb b10 = b9.moved(float3(0.0, 1.07, 0.0));
        Aabb b11 = Aabb.around(float3(0.0, 1.07, 0.0), float3(0.06, 1.07, 0.0), 0.012);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.03, 0.006, 0.03));
        Aabb b13 = b12.moved(float3(0.0, 1.11, 0.0));
        Aabb b14 = b10.join(b11);
        Aabb b15 = b14.join(b13);
        Aabb b16 = Aabb.around(float3(0.05, 1.02, 0.0), float3(0.06, 1.15, 0.0), length(float2(0.006, 0.015)));
        Aabb b17 = b16.aroundY();
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.06 + 0.006, 0.006, 0.06 + 0.006));
        Aabb b19 = b18.moved(float3(0.0, 1.15, 0.0));
        Aabb b20 = b17.join(b19);
        Aabb b21 = b8.join(b15);
        Aabb b22 = b21.join(b20);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfTube<R>(p0, 0.105, 0.005, 0.04, 1u);
        float3 p2 = p - float3(0.0, 0.55, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.11, 0.45, 0.08, 1u);
        float3 p4 = p - float3(0.0, 0.98, 0.0);
        Frame f5 = scaledUneven(p4, float3(1.0, 0.6, 1.0));
        R v6 = sdfSphere<R>(f5.p, 0.11, 1u);
        R v7 = f5.apply(v6);
        R v8 = R.opUnion(v1, v3);
        R v9 = R.opUnion(v8, v7);
        float3 p10 = p - float3(0.0, 1.07, 0.0);
        R v11 = sdfCylinder<R>(p10, 0.025, 0.03, 0.006, 2u);
        R v12 = sdfCylinder<R>(p, float3(0.0, 1.07, 0.0), float3(0.06, 1.07, 0.0), 0.012, 0.0, 2u);
        float3 p13 = p - float3(0.0, 1.11, 0.0);
        R v14 = sdfCylinder<R>(p13, 0.03, 0.006, 0.004, 2u);
        R v15 = R.opUnion(v11, v12);
        R v16 = R.opUnion(v15, v14);
        Frame f17 = repeatedPolar(p, 3);
        R v18 = sdfBeam<R>(f17.p, float3(0.05, 1.02, 0.0), float3(0.06, 1.15, 0.0), float2(0.006, 0.015), 0.0, 3u);
        R v19 = f17.apply(v18);
        float3 p20 = p - float3(0.0, 1.15, 0.0);
        R v21 = sdfTorus<R>(p20, 0.06, 0.006, 3u);
        R v22 = R.opUnion(v19, v21);
        R v23 = R.opUnion(v9, v16);
        R v24 = R.opUnion(v23, v22);
        return v24;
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
