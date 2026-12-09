// Generated from warning_sign.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "concrete" 2 "metal" 3 "black" 4 "yellow" (0 unused).
import sdf;

public struct SlimeWarningSign : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.12, 0.05, 0.12));
        Aabb b1 = b0.moved(float3(0.0, 0.05, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.03, 1.0, 0.03));
        Aabb b3 = b2.moved(float3(0.0, 1.05, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.04, 0.125, 0.01));
        Aabb b5 = b4.moved(float3(0.0, 1.95, -0.03));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(float2(0.4, 0.4), 0.0));
        Aabb b8 = Aabb(float3(b7.lo.xy, -0.006), float3(b7.hi.xy, 0.006));
        Aabb b9 = Aabb.centered(float3(0.0), float3(float2(0.35, 0.35), 0.0));
        Aabb b10 = Aabb(float3(b9.lo.xy, -0.006), float3(b9.hi.xy, 0.006));
        Aabb b11 = b10.moved(float3(0.0, 0.0, 0.004));
        Aabb b12 = Aabb.centered(float3(0.0), float3(float2(max(0.0175, 0.03), 0.1), 0.0));
        Aabb b13 = Aabb(float3(b12.lo.xy, -0.004), float3(b12.hi.xy, 0.004));
        Aabb b14 = b13.moved(float3(0.0, 0.045, 0.008));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.03, 0.004, 0.03));
        Aabb b16 = b15.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b17 = b16.moved(float3(0.0, -0.11, 0.008));
        Aabb b18 = b14.join(b17);
        Aabb b19 = b8.join(b11);
        Aabb b20 = b19.join(b18);
        Aabb b21 = b20.moved(float3(0.0, 1.95, 0.0));
        Aabb b22 = b1.join(b6);
        Aabb b23 = b22.join(b21);
        return b23;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.12, 0.05, 0.01, 1u);
        float3 p2 = p - float3(0.0, 1.05, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.03, 1.0, 0.0, 2u);
        float3 p4 = p - float3(0.0, 1.95, -0.03);
        R v5 = sdfBox<R>(p4, float3(0.04, 0.125, 0.01), 0.0, 2u);
        R v6 = R.opUnion(v3, v5);
        float3 p7 = p - float3(0.0, 1.95, 0.0);
        Extrusion e8 = extruded(p7, 0.006);
        R v9 = sdfRhombus<R>(e8.p, float2(0.4, 0.4), 3u);
        R v10 = e8.apply(v9);
        float3 p11 = p7 - float3(0.0, 0.0, 0.004);
        Extrusion e12 = extruded(p11, 0.006);
        R v13 = sdfRhombus<R>(e12.p, float2(0.35, 0.35), 4u);
        R v14 = e12.apply(v13);
        float3 p15 = p7 - float3(0.0, 0.045, 0.008);
        Extrusion e16 = extruded(p15, 0.004);
        R v17 = sdfIsoscelesTrapezoid<R>(e16.p, 0.0175, 0.03, 0.1, 3u);
        R v18 = e16.apply(v17);
        float3 p19 = p7 - float3(0.0, -0.11, 0.008);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 90.0);
        R v21 = sdfCylinder<R>(f20.p, 0.03, 0.004, 0.0, 3u);
        R v22 = f20.apply(v21);
        R v23 = R.opUnion(v18, v22);
        R v24 = R.opUnion(v10, v14);
        R v25 = R.opUnion(v24, v23);
        R v26 = R.opUnion(v1, v6);
        R v27 = R.opUnion(v26, v25);
        return v27;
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
