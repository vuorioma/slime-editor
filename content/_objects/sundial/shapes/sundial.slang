// Generated from sundial.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "bronze" (0 unused).
import sdf;

public struct SlimeSundial : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.2, 0.05, 0.2));
        Aabb b1 = b0.moved(float3(0.0, 0.05, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.16, 0.03, 0.16));
        Aabb b3 = b2.moved(float3(0.0, 0.13, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.1 * 1.15470054, 0.37, 0.1));
        Aabb b5 = Aabb(float3(b4.lo.x * max(1.0, 0.8), b4.lo.y, b4.lo.z * max(1.0, 0.8)), float3(b4.hi.x * max(1.0, 0.8), b4.hi.y, b4.hi.z * max(1.0, 0.8)));
        Aabb b6 = b5.moved(float3(0.0, 0.53, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.19, 0.02, 0.19));
        Aabb b8 = b7.moved(float3(0.0, 0.92, 0.0));
        Aabb b9 = b1.join(b3);
        Aabb b10 = b9.join(b6);
        Aabb b11 = b10.join(b8);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.17, 0.005, 0.17));
        Aabb b13 = b12.moved(float3(0.0, 0.945, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.15 + 0.003, 0.003, 0.15 + 0.003));
        Aabb b15 = b14.moved(float3(0.0, 0.952, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.015, 0.003, 0.003));
        Aabb b17 = b16.moved(float3(0.13, 0.0, 0.0));
        Aabb b18 = b17.aroundY();
        Aabb b19 = b18.moved(float3(0.0, 0.952, 0.0));
        Aabb b20 = Aabb(min(min(float3(float2(-0.14, 0.0), 0.0), float3(float2(0.12, 0.0), 0.0)), float3(float2(-0.12, 0.12), 0.0)), max(max(float3(float2(-0.14, 0.0), 0.0), float3(float2(0.12, 0.0), 0.0)), float3(float2(-0.12, 0.12), 0.0)));
        Aabb b21 = Aabb(float3(b20.lo.xy, -0.004), float3(b20.hi.xy, 0.004));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        Aabb b23 = b22.moved(float3(0.0, 0.95, 0.0));
        Aabb b24 = b13.join(b15);
        Aabb b25 = b24.join(b19);
        Aabb b26 = b25.join(b23);
        Aabb b27 = b11.join(b26);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.05, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.2, 0.05, 0.2), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.13, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.16, 0.03, 0.16), 0.01, 1u);
        float3 p4 = p - float3(0.0, 0.53, 0.0);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.1 * 1.15470054, 0.37, 0.1));
        Frame f6 = tapered(p4, 1.0, 0.8, 0.37, no_diff(taperFactor(1.0, 0.8, 0.37, length(max(abs(b5.lo.xz), abs(b5.hi.xz))))));
        R v7 = sdfHexPrism<R>(f6.p, 0.1, 0.37, 1u);
        R v8 = f6.apply(v7);
        float3 p9 = p - float3(0.0, 0.92, 0.0);
        R v10 = sdfCylinder<R>(p9, 0.19, 0.02, 0.008, 1u);
        R v11 = R.opUnion(v1, v3);
        R v12 = R.opUnion(v11, v8);
        R v13 = R.opUnion(v12, v10);
        float3 p14 = p - float3(0.0, 0.945, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.17, 0.005, 0.003, 2u);
        float3 p16 = p - float3(0.0, 0.952, 0.0);
        R v17 = sdfTorus<R>(p16, 0.15, 0.003, 2u);
        float3 p18 = p - float3(0.0, 0.952, 0.0);
        Frame f19 = repeatedPolar(p18, 12);
        float3 p20 = f19.p - float3(0.13, 0.0, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.015, 0.003, 0.003), 0.0, 2u);
        R v22 = f19.apply(v21);
        float3 p23 = p - float3(0.0, 0.95, 0.0);
        Frame f24 = rotated(p23, float3(0.0, 1.0, 0.0), -90.0);
        Extrusion e25 = extruded(f24.p, 0.004);
        R v26 = sdfTriangle<R>(e25.p, float2(-0.14, 0.0), float2(0.12, 0.0), float2(-0.12, 0.12), 2u);
        R v27 = e25.apply(v26);
        R v28 = f24.apply(v27);
        R v29 = R.opUnion(v15, v17);
        R v30 = R.opUnion(v29, v22);
        R v31 = R.opUnion(v30, v28);
        R v32 = R.opUnion(v13, v31);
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
