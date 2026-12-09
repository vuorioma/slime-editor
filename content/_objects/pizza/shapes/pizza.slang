// Generated from pizza.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "crust" 2 "sauce" 3 "cheese" 4 "pepperoni" (0 unused).
import sdf;

public struct SlimePizza : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.16, 0.005, 0.16));
        Aabb b1 = b0.moved(float3(0.0, 0.005, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.152 + 0.012, 0.012, 0.152 + 0.012));
        Aabb b3 = b2.grown(float3(abs(0.002)));
        Aabb b4 = b3.moved(float3(0.0, 0.012, 0.0));
        Aabb b5 = b1.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.145, 0.0015, 0.145));
        Aabb b7 = b6.moved(float3(0.0, 0.011, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.14, 0.0015, 0.14));
        Aabb b9 = b8.grown(float3(abs(0.0015)));
        Aabb b10 = b9.moved(float3(0.0, 0.0135, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.017, 0.0015, 0.017));
        Aabb b12 = b11.aroundY().grown(float3(0.01, 0.0, 0.01) + float3(0.06, 0.0, 0.06) * (float3(5.0, 1.0, 5.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(0.0, 0.016, 0.0));
        Aabb b14 = b5.join(b7);
        Aabb b15 = b14.join(b10);
        Aabb b16 = b15.join(b13);
        return b16;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.005, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.16, 0.005, 0.0, 1u);
        float3 p2 = p - float3(0.0, 0.012, 0.0);
        R v3 = sdfTorus<R>(p2, 0.152, 0.012, 1u);
        R v4 = withNoise3(v3, p2, 0.002, 30.0, 1, noise3Factor(0.002, 30.0, 1));
        R v5 = R.opUnion(v1, v4);
        float3 p6 = p - float3(0.0, 0.011, 0.0);
        R v7 = sdfCylinder<R>(p6, 0.145, 0.0015, 0.0, 2u);
        float3 p8 = p - float3(0.0, 0.0135, 0.0);
        R v9 = sdfCylinder<R>(p8, 0.14, 0.0015, 0.0, 3u);
        R v10 = withNoise3(v9, p8, 0.0015, 25.0, 1, noise3Factor(0.0015, 25.0, 1));
        float3 p11 = p - float3(0.0, 0.016, 0.0);
        Frame f12 = scattered(p11, float3(0.06, 0.0, 0.06), float3(5.0, 1.0, 5.0), float3(0.01, 0.0, 0.01), 0.0, 0.0);
        R v13 = sdfCylinder<R>(f12.p, 0.017, 0.0015, 0.001, 4u);
        R v14 = f12.apply(v13);
        R v15 = R.opUnion(v5, v7);
        R v16 = R.opUnion(v15, v10);
        R v17 = R.opUnion(v16, v14);
        Frame f18 = rotated(p, float3(1.0, 0.0, 0.0), -90.0);
        Extrusion e19 = extruded(f18.p, 0.1);
        R v20 = sdfPie<R>(e19.p, 0.3, 60.0, 1u);
        R v21 = e19.apply(v20);
        R v22 = f18.apply(v21);
        R v23 = R.opSubtract(v17, v22);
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
