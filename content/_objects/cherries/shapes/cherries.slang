// Generated from cherries.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "cherry" 2 "stem" 3 "leaf" (0 unused).
import sdf;

public struct SlimeCherries : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b1 = b0.moved(float3(-0.02, 0.012, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b3 = b2.moved(float3(0.022, 0.012, 0.01));
        Aabb b4 = b1.join(b3);
        float3 c5 = float3(-0.02, 0.022, 0.0);
        float3 c6 = float3(-0.015, 0.05, 0.0);
        float3 c7 = float3(0.0, 0.06, 0.004);
        Aabb b8 = Aabb.around(c5, c7, 0.0).join(Aabb.around(c6, c6, 0.0));
        Aabb b9 = b8.grown(float3((0.0012 * max(1.0, 0.8333))));
        float3 c10 = float3(0.022, 0.022, 0.01);
        float3 c11 = float3(0.018, 0.05, 0.008);
        float3 c12 = float3(0.0, 0.06, 0.004);
        Aabb b13 = Aabb.around(c10, c12, 0.0).join(Aabb.around(c11, c11, 0.0));
        Aabb b14 = b13.grown(float3((0.0012 * max(1.0, 0.8333))));
        Aabb b15 = b9.join(b14);
        Aabb b16 = Aabb.centered(float3(0.0), float3(float2(0.006, 0.015), 0.0));
        Aabb b17 = Aabb(float3(b16.lo.xy, -5e-04), float3(b16.hi.xy, 5e-04));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -60.0));
        Aabb b19 = b18.moved(float3(0.012, 0.064, 0.004));
        Aabb b20 = b4.join(b15);
        Aabb b21 = b20.join(b19);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.02, 0.012, 0.0);
        R v1 = sdfSphere<R>(p0, 0.012, 1u);
        float3 p2 = p0 - float3(0.0, 0.013, 0.0);
        R v3 = sdfSphere<R>(p2, 0.004, 1u);
        R v4 = R.opSmoothSubtract(v1, v3, 0.004);
        float3 p5 = p - float3(0.022, 0.012, 0.01);
        R v6 = sdfSphere<R>(p5, 0.012, 1u);
        float3 p7 = p5 - float3(0.0, 0.013, 0.0);
        R v8 = sdfSphere<R>(p7, 0.004, 1u);
        R v9 = R.opSmoothSubtract(v6, v8, 0.004);
        R v10 = R.opUnion(v4, v9);
        float3 q11 = p;
        float3 c12 = float3(-0.02, 0.022, 0.0);
        float3 c13 = float3(-0.015, 0.05, 0.0);
        float3 c14 = float3(0.0, 0.06, 0.004);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveQuadratic(h15, q11, c12, c13, c14));
        R v16 = sdfWire<R>(q11, h15, 0.0012, 0.0012 * 0.8333, 2u);
        float3 q17 = p;
        float3 c18 = float3(0.022, 0.022, 0.01);
        float3 c19 = float3(0.018, 0.05, 0.008);
        float3 c20 = float3(0.0, 0.06, 0.004);
        CurveHit h21 = CurveHit.start();
        h21 = no_diff(curveQuadratic(h21, q17, c18, c19, c20));
        R v22 = sdfWire<R>(q17, h21, 0.0012, 0.0012 * 0.8333, 2u);
        R v23 = R.opUnion(v16, v22);
        float3 p24 = p - float3(0.012, 0.064, 0.004);
        Frame f25 = rotated(p24, float3(0.0, 0.0, 1.0), -60.0);
        Extrusion e26 = extruded(f25.p, 5e-04);
        R v27 = sdfLens<R>(e26.p, 0.006, 0.015, 3u);
        R v28 = e26.apply(v27);
        R v29 = f25.apply(v28);
        R v30 = R.opUnion(v10, v23);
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
