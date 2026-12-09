// Generated from harp.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "gold" (0 unused).
import sdf;

public struct SlimeHarp : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.2, 0.04, 0.125));
        Aabb b1 = b0.moved(float3(0.05, 0.04, 0.0));
        Aabb b2 = Aabb.around(float3(-0.1, 0.08, 0.0), float3(0.35, 1.45, 0.0), length(float2(0.07, 0.04)));
        float3 c3 = float3(0.35, 1.45, 0.0);
        float3 c4 = float3(0.0, 1.75, 0.0);
        float3 c5 = float3(-0.25, 1.55, 0.0);
        Aabb b6 = Aabb.around(c3, c5, 0.0).join(Aabb.around(c4, c4, 0.0));
        Aabb b7 = b6.grown(float3((0.04 * max(1.0, 0.875))));
        Aabb b8 = Aabb.around(float3(-0.25, 1.55, 0.0), float3(-0.2, 0.08, 0.0), 0.035);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b10 = b9.moved(float3(-0.25, 1.6, 0.0));
        Aabb b11 = b1.join(b2);
        Aabb b12 = b11.join(b7);
        Aabb b13 = b12.join(b8);
        Aabb b14 = b13.join(b10);
        Aabb b15 = Aabb.around(float3(-0.06566667, 0.16333333, 0.04), float3(-0.06566667, 1.5245138, 0.0), 0.0012);
        Aabb b16 = Aabb.around(float3(-0.037, 0.25, 0.04), float3(-0.037, 1.552625, 0.0), 0.0012);
        Aabb b17 = Aabb.around(float3(-0.008333334, 0.33666667, 0.04), float3(-0.008333334, 1.5758473, 0.0), 0.0012);
        Aabb b18 = Aabb.around(float3(0.020333333, 0.42333335, 0.04), float3(0.020333333, 1.5941806, 0.0), 0.0012);
        Aabb b19 = Aabb.around(float3(0.049, 0.51, 0.04), float3(0.049, 1.607625, 0.0), 0.0012);
        Aabb b20 = Aabb.around(float3(0.07766667, 0.5966667, 0.04), float3(0.07766667, 1.6161805, 0.0), 0.0012);
        Aabb b21 = Aabb.around(float3(0.10633333, 0.68333334, 0.04), float3(0.10633333, 1.6198472, 0.0), 0.0012);
        Aabb b22 = Aabb.around(float3(0.135, 0.77, 0.04), float3(0.135, 1.618625, 0.0), 0.0012);
        Aabb b23 = Aabb.around(float3(0.16366667, 0.8566667, 0.04), float3(0.16366667, 1.6125139, 0.0), 0.0012);
        Aabb b24 = Aabb.around(float3(0.19233334, 0.9433333, 0.04), float3(0.19233334, 1.6015139, 0.0), 0.0012);
        Aabb b25 = Aabb.around(float3(0.221, 1.03, 0.04), float3(0.221, 1.585625, 0.0), 0.0012);
        Aabb b26 = Aabb.around(float3(0.24966666, 1.1166667, 0.04), float3(0.24966666, 1.5648472, 0.0), 0.0012);
        Aabb b27 = Aabb.around(float3(0.27833334, 1.2033334, 0.04), float3(0.27833334, 1.5391805, 0.0), 0.0012);
        Aabb b28 = Aabb.around(float3(0.307, 1.29, 0.04), float3(0.307, 1.508625, 0.0), 0.0012);
        Aabb b29 = Aabb.around(float3(0.33566666, 1.3766667, 0.04), float3(0.33566666, 1.4731805, 0.0), 0.0012);
        Aabb b30 = b15.join(b16);
        Aabb b31 = b30.join(b17);
        Aabb b32 = b31.join(b18);
        Aabb b33 = b32.join(b19);
        Aabb b34 = b33.join(b20);
        Aabb b35 = b34.join(b21);
        Aabb b36 = b35.join(b22);
        Aabb b37 = b36.join(b23);
        Aabb b38 = b37.join(b24);
        Aabb b39 = b38.join(b25);
        Aabb b40 = b39.join(b26);
        Aabb b41 = b40.join(b27);
        Aabb b42 = b41.join(b28);
        Aabb b43 = b42.join(b29);
        Aabb b44 = b14.join(b43);
        return b44;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.05, 0.04, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.2, 0.04, 0.125), 0.02, 1u);
        R v2 = sdfBeam<R>(p, float3(-0.1, 0.08, 0.0), float3(0.35, 1.45, 0.0), float2(0.07, 0.04), 0.02, 1u);
        float3 q3 = p;
        float3 c4 = float3(0.35, 1.45, 0.0);
        float3 c5 = float3(0.0, 1.75, 0.0);
        float3 c6 = float3(-0.25, 1.55, 0.0);
        CurveHit h7 = CurveHit.start();
        h7 = no_diff(curveQuadratic(h7, q3, c4, c5, c6));
        R v8 = sdfWire<R>(q3, h7, 0.04, 0.04 * 0.875, 1u);
        R v9 = sdfCylinder<R>(p, float3(-0.25, 1.55, 0.0), float3(-0.2, 0.08, 0.0), 0.035, 0.01, 1u);
        float3 p10 = p - float3(-0.25, 1.6, 0.0);
        R v11 = sdfSphere<R>(p10, 0.05, 1u);
        R v12 = R.opUnion(v1, v2);
        R v13 = R.opUnion(v12, v8);
        R v14 = R.opUnion(v13, v9);
        R v15 = R.opUnion(v14, v11);
        R v16 = sdfCylinder<R>(p, float3(-0.06566667, 0.16333333, 0.04), float3(-0.06566667, 1.5245138, 0.0), 0.0012, 0.0, 2u);
        R v17 = sdfCylinder<R>(p, float3(-0.037, 0.25, 0.04), float3(-0.037, 1.552625, 0.0), 0.0012, 0.0, 2u);
        R v18 = sdfCylinder<R>(p, float3(-0.008333334, 0.33666667, 0.04), float3(-0.008333334, 1.5758473, 0.0), 0.0012, 0.0, 2u);
        R v19 = sdfCylinder<R>(p, float3(0.020333333, 0.42333335, 0.04), float3(0.020333333, 1.5941806, 0.0), 0.0012, 0.0, 2u);
        R v20 = sdfCylinder<R>(p, float3(0.049, 0.51, 0.04), float3(0.049, 1.607625, 0.0), 0.0012, 0.0, 2u);
        R v21 = sdfCylinder<R>(p, float3(0.07766667, 0.5966667, 0.04), float3(0.07766667, 1.6161805, 0.0), 0.0012, 0.0, 2u);
        R v22 = sdfCylinder<R>(p, float3(0.10633333, 0.68333334, 0.04), float3(0.10633333, 1.6198472, 0.0), 0.0012, 0.0, 2u);
        R v23 = sdfCylinder<R>(p, float3(0.135, 0.77, 0.04), float3(0.135, 1.618625, 0.0), 0.0012, 0.0, 2u);
        R v24 = sdfCylinder<R>(p, float3(0.16366667, 0.8566667, 0.04), float3(0.16366667, 1.6125139, 0.0), 0.0012, 0.0, 2u);
        R v25 = sdfCylinder<R>(p, float3(0.19233334, 0.9433333, 0.04), float3(0.19233334, 1.6015139, 0.0), 0.0012, 0.0, 2u);
        R v26 = sdfCylinder<R>(p, float3(0.221, 1.03, 0.04), float3(0.221, 1.585625, 0.0), 0.0012, 0.0, 2u);
        R v27 = sdfCylinder<R>(p, float3(0.24966666, 1.1166667, 0.04), float3(0.24966666, 1.5648472, 0.0), 0.0012, 0.0, 2u);
        R v28 = sdfCylinder<R>(p, float3(0.27833334, 1.2033334, 0.04), float3(0.27833334, 1.5391805, 0.0), 0.0012, 0.0, 2u);
        R v29 = sdfCylinder<R>(p, float3(0.307, 1.29, 0.04), float3(0.307, 1.508625, 0.0), 0.0012, 0.0, 2u);
        R v30 = sdfCylinder<R>(p, float3(0.33566666, 1.3766667, 0.04), float3(0.33566666, 1.4731805, 0.0), 0.0012, 0.0, 2u);
        R v31 = R.opUnion(v16, v17);
        R v32 = R.opUnion(v31, v18);
        R v33 = R.opUnion(v32, v19);
        R v34 = R.opUnion(v33, v20);
        R v35 = R.opUnion(v34, v21);
        R v36 = R.opUnion(v35, v22);
        R v37 = R.opUnion(v36, v23);
        R v38 = R.opUnion(v37, v24);
        R v39 = R.opUnion(v38, v25);
        R v40 = R.opUnion(v39, v26);
        R v41 = R.opUnion(v40, v27);
        R v42 = R.opUnion(v41, v28);
        R v43 = R.opUnion(v42, v29);
        R v44 = R.opUnion(v43, v30);
        R v45 = R.opUnion(v15, v44);
        return v45;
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
