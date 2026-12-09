// Generated from turtle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "scute" 2 "shell" 3 "rim" 4 "skin" 5 "eye" (0 unused).
import sdf;

public struct SlimeTurtle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.65, 0.85), b0.hi * float3(1.0, 0.65, 0.85)), max(b0.lo * float3(1.0, 0.65, 0.85), b0.hi * float3(1.0, 0.65, 0.85)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        Aabb b4 = b3.moved(float3(0.0, 0.04, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.148 + 0.008, 0.008, 0.148 + 0.008));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 1.0, 0.85), b5.hi * float3(1.0, 1.0, 0.85)), max(b5.lo * float3(1.0, 1.0, 0.85), b5.hi * float3(1.0, 1.0, 0.85)));
        Aabb b7 = b6.moved(float3(0.0, 0.045, 0.0));
        Aabb b8 = Aabb.around(float3(0.09, 0.05, 0.08), float3(0.1, 0.0, 0.1), 0.025);
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = b9.mirrored(false, false, true);
        Aabb b11 = Aabb.around(float3(0.12, 0.06, 0.0), float3(0.17, 0.08, 0.0), 0.025);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b13 = Aabb(min(b12.lo * float3(1.3, 1.0, 1.0), b12.hi * float3(1.3, 1.0, 1.0)), max(b12.lo * float3(1.3, 1.0, 1.0), b12.hi * float3(1.3, 1.0, 1.0)));
        Aabb b14 = b13.moved(float3(0.19, 0.085, 0.0));
        Aabb b15 = Aabb.around(float3(-0.14, 0.04, 0.0), float3(-0.19, 0.03, 0.0), max(0.015, 0.0));
        Aabb b16 = b10.join(b11);
        Aabb b17 = b16.join(b14);
        Aabb b18 = b17.join(b15);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b20 = b19.moved(float3(0.21, 0.095, 0.02));
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b4.join(b7);
        Aabb b23 = b22.join(b18);
        Aabb b24 = b23.join(b21);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.65, 0.85));
        R v2 = sdfSphere<R>(f1.p, 0.15, 2u);
        R v3 = f1.apply(v2);
        R v4 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v5 = R.opIntersect(v3, v4);
        float3 p6 = p - float3(0.0, 0.11, 0.0);
        float3 p7 = repeatCentered(p6, float3(0.07, 0.0, 0.07), float3(3.0, 1.0, 3.0));
        Frame f8 = rotated(p7, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e9 = extruded(f8.p, 0.1);
        float v10 = sdfRegularPolygon<float>(e9.p, 0.03, uint(6), 0u);
        float v11 = onion(v10, 0.003);
        float v12 = e9.apply(v11);
        float v13 = f8.apply(v12);
        R v14 = v13 < 0.0 ? v5.withSlot(1u) : v5;
        float3 p15 = p - float3(0.0, 0.045, 0.0);
        Frame f16 = scaledUneven(p15, float3(1.0, 1.0, 0.85));
        R v17 = sdfTorus<R>(f16.p, 0.148, 0.008, 3u);
        R v18 = f16.apply(v17);
        Frame f19 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f20 = mirrorAcross(f19.p, float3(0.0, 0.0, 1.0));
        R v21 = sdfCapsule<R>(f20.p, float3(0.09, 0.05, 0.08), float3(0.1, 0.0, 0.1), 0.025, 4u);
        R v22 = f20.apply(v21);
        R v23 = f19.apply(v22);
        R v24 = sdfCapsule<R>(p, float3(0.12, 0.06, 0.0), float3(0.17, 0.08, 0.0), 0.025, 4u);
        float3 p25 = p - float3(0.19, 0.085, 0.0);
        Frame f26 = scaledUneven(p25, float3(1.3, 1.0, 1.0));
        R v27 = sdfSphere<R>(f26.p, 0.03, 4u);
        R v28 = f26.apply(v27);
        R v29 = sdfCone<R>(p, float3(-0.14, 0.04, 0.0), float3(-0.19, 0.03, 0.0), 0.015, 0.0, 4u);
        R v30 = R.opUnion(v23, v24);
        R v31 = R.opUnion(v30, v28);
        R v32 = R.opUnion(v31, v29);
        Frame f33 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p34 = f33.p - float3(0.21, 0.095, 0.02);
        R v35 = sdfSphere<R>(p34, 0.006, 5u);
        R v36 = f33.apply(v35);
        R v37 = R.opUnion(v14, v18);
        R v38 = R.opUnion(v37, v32);
        R v39 = R.opUnion(v38, v36);
        return v39;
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
