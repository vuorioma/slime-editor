// Generated from goldfish.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "gravel" 2 "weed" 3 "fish" 4 "eye" (0 unused).
import sdf;

public struct SlimeGoldfish : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09));
        Aabb b1 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b2 = overlap(b0, b1);
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.25, 1.0), b2.hi * float3(1.0, 0.25, 1.0)), max(b2.lo * float3(1.0, 0.25, 1.0), b2.hi * float3(1.0, 0.25, 1.0)));
        Aabb b4 = b3.grown(float3(abs(0.003)));
        float3 c5 = float3(-0.04, 0.02, 0.0);
        float3 c6 = float3(-0.08, 0.1, 0.02);
        float3 c7 = float3(-0.03, 0.16, 0.0);
        Aabb b8 = Aabb.around(c5, c7, 0.0).join(Aabb.around(c6, c6, 0.0));
        Aabb b9 = b8.grown(float3((0.006 * max(1.0, 0.3333))));
        float3 c10 = float3(-0.03, 0.02, 0.01);
        float3 c11 = float3(0.0, 0.08, 0.04);
        float3 c12 = float3(-0.06, 0.13, 0.05);
        Aabb b13 = Aabb.around(c10, c12, 0.0).join(Aabb.around(c11, c11, 0.0));
        Aabb b14 = b13.grown(float3((0.005 * max(1.0, 0.4))));
        Aabb b15 = b9.join(b14);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b17 = Aabb(min(b16.lo * float3(1.4, 1.0, 0.6), b16.hi * float3(1.4, 1.0, 0.6)), max(b16.lo * float3(1.4, 1.0, 0.6), b16.hi * float3(1.4, 1.0, 0.6)));
        Aabb b18 = Aabb.centered(float3(0.0), float3(float2(0.035), 0.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b20 = Aabb(float3(b19.lo.xy, -0.002), float3(b19.hi.xy, 0.002));
        Aabb b21 = b20.moved(float3(-0.025, 0.0, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(float2(0.022), 0.0));
        Aabb b23 = Aabb(float3(b22.lo.xy, -0.0015), float3(b22.hi.xy, 0.0015));
        Aabb b24 = b23.moved(float3(0.0, 0.012, 0.0));
        Aabb b25 = b17.join(b21);
        Aabb b26 = b25.join(b24);
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.004));
        Aabb b28 = b27.moved(float3(0.025, 0.006, 0.012));
        Aabb b29 = b28.mirrored(false, false, true);
        Aabb b30 = b26.join(b29);
        Aabb b31 = b30.moved(float3(0.03, 0.12, 0.0));
        Aabb b32 = b4.join(b15);
        Aabb b33 = b32.join(b31);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = scaledUneven(p, float3(1.0, 0.25, 1.0));
        R v1 = sdfSphere<R>(f0.p, 0.09, 1u);
        R v2 = sdfPlane<R>(f0.p, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v3 = R.opIntersect(v1, v2);
        R v4 = f0.apply(v3);
        R v5 = withNoise3(v4, p, 0.003, 50.0, 1, noise3Factor(0.003, 50.0, 1));
        float3 q6 = p;
        float3 c7 = float3(-0.04, 0.02, 0.0);
        float3 c8 = float3(-0.08, 0.1, 0.02);
        float3 c9 = float3(-0.03, 0.16, 0.0);
        CurveHit h10 = CurveHit.start();
        h10 = no_diff(curveQuadratic(h10, q6, c7, c8, c9));
        R v11 = sdfWire<R>(q6, h10, 0.006, 0.006 * 0.3333, 2u);
        float3 q12 = p;
        float3 c13 = float3(-0.03, 0.02, 0.01);
        float3 c14 = float3(0.0, 0.08, 0.04);
        float3 c15 = float3(-0.06, 0.13, 0.05);
        CurveHit h16 = CurveHit.start();
        h16 = no_diff(curveQuadratic(h16, q12, c13, c14, c15));
        R v17 = sdfWire<R>(q12, h16, 0.005, 0.005 * 0.4, 2u);
        R v18 = R.opUnion(v11, v17);
        float3 p19 = p - float3(0.03, 0.12, 0.0);
        Frame f20 = scaledUneven(p19, float3(1.4, 1.0, 0.6));
        R v21 = sdfSphere<R>(f20.p, 0.025, 3u);
        R v22 = f20.apply(v21);
        float3 p23 = p19 - float3(-0.025, 0.0, 0.0);
        Extrusion e24 = extruded(p23, 0.002);
        Frame f25 = rotatedZ(e24.p, 90.0);
        R v26 = sdfPie<R>(f25.p, 0.035, 70.0, 3u);
        R v27 = f25.apply(v26);
        R v28 = e24.apply(v27);
        float3 p29 = p19 - float3(0.0, 0.012, 0.0);
        Extrusion e30 = extruded(p29, 0.0015);
        R v31 = sdfPie<R>(e30.p, 0.022, 50.0, 3u);
        R v32 = e30.apply(v31);
        R v33 = R.opUnion(v22, v28);
        R v34 = R.opUnion(v33, v32);
        Frame f35 = mirrorAcross(p19, float3(0.0, 0.0, 1.0));
        float3 p36 = f35.p - float3(0.025, 0.006, 0.012);
        R v37 = sdfSphere<R>(p36, 0.004, 4u);
        R v38 = f35.apply(v37);
        R v39 = R.opUnion(v34, v38);
        R v40 = R.opUnion(v5, v18);
        R v41 = R.opUnion(v40, v39);
        return v41;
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
