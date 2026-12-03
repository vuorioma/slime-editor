// Generated from goldfish.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "gravel" 2 "weed" 3 "fish" 4 "eye" (0 unused).
import sdf;

public struct SealGoldfish : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09));
        Aabb b1 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b2 = overlap(b0, b1);
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.25, 1.0), b2.hi * float3(1.0, 0.25, 1.0)), max(b2.lo * float3(1.0, 0.25, 1.0), b2.hi * float3(1.0, 0.25, 1.0)));
        Aabb b4 = b3.grown(float3(abs(0.003)));
        Aabb b5 = Aabb(min(min(float3(-0.04, 0.02, 0.0), float3(-0.08, 0.1, 0.02)), float3(-0.03, 0.16, 0.0)), max(max(float3(-0.04, 0.02, 0.0), float3(-0.08, 0.1, 0.02)), float3(-0.03, 0.16, 0.0))).grown(float3(max(0.006, 0.002)));
        Aabb b6 = Aabb(min(min(float3(-0.03, 0.02, 0.01), float3(0.0, 0.08, 0.04)), float3(-0.06, 0.13, 0.05)), max(max(float3(-0.03, 0.02, 0.01), float3(0.0, 0.08, 0.04)), float3(-0.06, 0.13, 0.05))).grown(float3(max(0.005, 0.002)));
        Aabb b7 = b5.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b9 = Aabb(min(b8.lo * float3(1.4, 1.0, 0.6), b8.hi * float3(1.4, 1.0, 0.6)), max(b8.lo * float3(1.4, 1.0, 0.6), b8.hi * float3(1.4, 1.0, 0.6)));
        Aabb b10 = Aabb.centered(float3(0.0), float3(float2(0.035), 0.0));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b12 = Aabb(float3(b11.lo.xy, -0.002), float3(b11.hi.xy, 0.002));
        Aabb b13 = b12.moved(float3(-0.025, 0.0, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(float2(0.022), 0.0));
        Aabb b15 = Aabb(float3(b14.lo.xy, -0.0015), float3(b14.hi.xy, 0.0015));
        Aabb b16 = b15.moved(float3(0.0, 0.012, 0.0));
        Aabb b17 = b9.join(b13);
        Aabb b18 = b17.join(b16);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b20 = b19.moved(float3(0.025, 0.006, 0.012));
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b18.join(b21);
        Aabb b23 = b22.moved(float3(0.03, 0.12, 0.0));
        Aabb b24 = b4.join(b7);
        Aabb b25 = b24.join(b23);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = scaledUneven(p, float3(1.0, 0.25, 1.0));
        R v1 = sdfSphere<R>(f0.p, 0.09, 1u);
        R v2 = sdfPlane<R>(f0.p, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v3 = R.opIntersect(v1, v2);
        R v4 = f0.apply(v3);
        R v5 = withNoise3(v4, p, 0.003, 50.0, 1, noise3Factor(0.003, 50.0, 1));
        R v6 = sdfCurve<R>(p, float3(-0.04, 0.02, 0.0), float3(-0.08, 0.1, 0.02), float3(-0.03, 0.16, 0.0), 0.006, 0.002, 2u);
        R v7 = sdfCurve<R>(p, float3(-0.03, 0.02, 0.01), float3(0.0, 0.08, 0.04), float3(-0.06, 0.13, 0.05), 0.005, 0.002, 2u);
        R v8 = R.opUnion(v6, v7);
        float3 p9 = p - float3(0.03, 0.12, 0.0);
        Frame f10 = scaledUneven(p9, float3(1.4, 1.0, 0.6));
        R v11 = sdfSphere<R>(f10.p, 0.025, 3u);
        R v12 = f10.apply(v11);
        float3 p13 = p9 - float3(-0.025, 0.0, 0.0);
        Extrusion e14 = extruded(p13, 0.002);
        Frame f15 = rotatedZ(e14.p, 90.0);
        R v16 = sdfPie<R>(f15.p, 0.035, 70.0, 3u);
        R v17 = f15.apply(v16);
        R v18 = e14.apply(v17);
        float3 p19 = p9 - float3(0.0, 0.012, 0.0);
        Extrusion e20 = extruded(p19, 0.0015);
        R v21 = sdfPie<R>(e20.p, 0.022, 50.0, 3u);
        R v22 = e20.apply(v21);
        R v23 = R.opUnion(v12, v18);
        R v24 = R.opUnion(v23, v22);
        Frame f25 = mirrorAcross(p9, float3(0.0, 0.0, 1.0));
        float3 p26 = f25.p - float3(0.025, 0.006, 0.012);
        R v27 = sdfSphere<R>(p26, 0.004, 4u);
        R v28 = f25.apply(v27);
        R v29 = R.opUnion(v24, v28);
        R v30 = R.opUnion(v5, v8);
        R v31 = R.opUnion(v30, v29);
        return v31;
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
