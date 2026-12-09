// Generated from kennel.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "roof" 3 "sign" 4 "steel" (0 unused).
import sdf;

public struct SlimeKennel : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.5, 0.28, 0.4));
        Aabb b1 = b0.moved(float3(0.0, 0.3, 0.0));
        Aabb b2 = Aabb(min(min(float3(float2(-0.5, 0.0), 0.0), float3(float2(0.5, 0.0), 0.0)), float3(float2(0.0, 0.24), 0.0)), max(max(float3(float2(-0.5, 0.0), 0.0), float3(float2(0.5, 0.0), 0.0)), float3(float2(0.0, 0.24), 0.0)));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.4), float3(b2.hi.xy, 0.4));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b5 = b4.moved(float3(0.0, 0.58, 0.0));
        Aabb b6 = b1.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.32, 0.02, 0.46));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), -25.6));
        Aabb b9 = b8.moved(float3(0.25, 0.72, 0.0));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.13, 0.035, 0.006));
        Aabb b12 = b11.moved(float3(0.0, 0.66, 0.42));
        Aabb b13 = Aabb(float3(-(0.1 + 0.004)), float3((0.1 + 0.004), min(-0.04 + 0.004, (0.1 + 0.004)), (0.1 + 0.004)));
        Aabb b14 = b13.moved(float3(0.35, 0.0, 0.65));
        Aabb b15 = b6.join(b10);
        Aabb b16 = b15.join(b12);
        Aabb b17 = b16.join(b14);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.3, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.5, 0.28, 0.4), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.58, 0.0);
        Frame f3 = rotated(p2, float3(0.0, 1.0, 0.0), 0.0);
        Extrusion e4 = extruded(f3.p, 0.4);
        R v5 = sdfTriangle<R>(e4.p, float2(-0.5, 0.0), float2(0.5, 0.0), float2(0.0, 0.24), 1u);
        R v6 = e4.apply(v5);
        R v7 = f3.apply(v6);
        R v8 = R.opUnion(v1, v7);
        float3 p9 = p - float3(0.0, 0.0, 0.4);
        float3 p10 = p9 - float3(0.0, 0.2, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.16, 0.2, 0.05), 0.0, 1u);
        float3 p12 = p9 - float3(0.0, 0.4, 0.0);
        R v13 = sdfCylinder<R>(p12, float3(0.0, 0.0, -0.05), float3(0.0, 0.0, 0.05), 0.16, 0.0, 1u);
        R v14 = R.opUnion(v11, v13);
        float3 p15 = p - float3(0.0, 0.3, 0.4);
        float3 p16 = repeatCentered(p15, float3(0.0, 0.08, 0.0), float3(1.0, 7.0, 1.0));
        R v17 = sdfBox<R>(p16, float3(0.55, 0.003, 0.01), 0.0, 1u);
        R v18 = R.opSubtract(v8, v14);
        R v19 = R.opSubtract(v18, v17);
        Frame f20 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p21 = f20.p - float3(0.25, 0.72, 0.0);
        Frame f22 = rotated(p21, float3(0.0, 0.0, 1.0), -25.6);
        R v23 = sdfBox<R>(f22.p, float3(0.32, 0.02, 0.46), 0.01, 2u);
        R v24 = f22.apply(v23);
        R v25 = f20.apply(v24);
        float3 p26 = p - float3(0.0, 0.66, 0.42);
        R v27 = sdfBox<R>(p26, float3(0.13, 0.035, 0.006), 0.004, 3u);
        float3 p28 = p - float3(0.35, 0.0, 0.65);
        R v29 = sdfBowl<R>(p28, 0.1, -0.04, 0.004, 4u);
        R v30 = R.opUnion(v19, v25);
        R v31 = R.opUnion(v30, v27);
        R v32 = R.opUnion(v31, v29);
        return v32;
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
