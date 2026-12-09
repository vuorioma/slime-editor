// Generated from box_grater.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "handle" (0 unused).
import sdf;

public struct SlimeBoxGrater : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.05, 0.1, 0.04));
        Aabb b1 = b0.grown(float3(4e-04));
        Aabb b2 = Aabb(float3(b1.lo.x * max(1.0, 0.8), b1.lo.y, b1.lo.z * max(1.0, 0.8)), float3(b1.hi.x * max(1.0, 0.8), b1.hi.y, b1.hi.z * max(1.0, 0.8)));
        Aabb b3 = b2.moved(float3(0.0, 0.1, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.037, 0.001, 0.03));
        Aabb b5 = b4.moved(float3(0.0, 0.2, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(float2(0.04, 0.025), 0.0));
        Aabb b8 = b7.grown(float3(0.003));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.01), float3(b8.hi.xy, 0.01));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b9, b10);
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 0.0));
        Aabb b13 = b12.moved(float3(0.0, 0.2, 0.0));
        Aabb b14 = b6.join(b13);
        return b14;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.05, 0.1, 0.04));
        Aabb b2 = b1.grown(float3(4e-04));
        Frame f3 = tapered(p0, 1.0, 0.8, 0.1, no_diff(taperFactor(1.0, 0.8, 0.1, length(max(abs(b2.lo.xz), abs(b2.hi.xz))))));
        R v4 = sdfBox<R>(f3.p, float3(0.05, 0.1, 0.04), 0.0, 1u);
        R v5 = onion(v4, 4e-04);
        R v6 = f3.apply(v5);
        float3 p7 = p - float3(0.0, 0.1, 0.0);
        float3 p8 = repeatCentered(p7, float3(0.016, 0.016, 0.0), float3(5.0, 10.0, 1.0));
        R v9 = sdfBox<R>(p8, float3(0.004, 0.002, 0.1), 0.0, 1u);
        float3 p10 = p - float3(0.0, 0.1, 0.0);
        float3 p11 = repeatCentered(p10, float3(0.0, 0.02, 0.018), float3(1.0, 8.0, 4.0));
        R v12 = sdfBox<R>(p11, float3(0.1, 0.004, 0.004), 0.0, 1u);
        R v13 = R.opSubtract(v6, v9);
        R v14 = R.opSubtract(v13, v12);
        float3 p15 = p - float3(0.0, 0.2, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.037, 0.001, 0.03), 0.0, 1u);
        R v17 = R.opUnion(v14, v16);
        float3 p18 = p - float3(0.0, 0.2, 0.0);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), 0.0);
        Extrusion e20 = extruded(f19.p, 0.01);
        R v21 = sdfEllipse<R>(e20.p, float2(0.04, 0.025), 2u);
        R v22 = onion(v21, 0.003);
        R v23 = e20.apply(v22);
        R v24 = sdfPlane<R>(f19.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v25 = R.opIntersect(v23, v24);
        R v26 = f19.apply(v25);
        R v27 = R.opUnion(v17, v26);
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
