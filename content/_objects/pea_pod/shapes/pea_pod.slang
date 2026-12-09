// Generated from pea_pod.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "pod" 2 "pea" (0 unused).
import sdf;

public struct SlimePeaPod : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.015, 0.05), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.02), float3(b0.hi.xy, 0.02));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.6, 0.55), b2.hi * float3(1.0, 0.6, 0.55)), max(b2.lo * float3(1.0, 0.6, 0.55), b2.hi * float3(1.0, 0.6, 0.55)));
        Aabb b4 = b3.grown(float3(0.00075));
        Aabb b5 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b6 = overlap(b4, b5);
        float3 c7 = float3(0.05, 0.0, 0.0);
        float3 c8 = float3(0.06, 0.004, 0.0);
        float3 c9 = float3(0.065, 0.012, 0.0);
        Aabb b10 = Aabb.around(c7, c9, 0.0).join(Aabb.around(c8, c8, 0.0));
        Aabb b11 = b10.grown(float3((0.0015 * max(1.0, 0.6667))));
        Aabb b12 = b6.join(b11);
        Aabb b13 = b12.moved(float3(0.0, 0.012, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.0058));
        Aabb b15 = b14.grown(float3(0.013, 0.0, 0.0) * (float3(6.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b16 = b15.moved(float3(-0.002, 0.012, 0.0));
        Aabb b17 = b13.join(b16);
        return b17;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.6, 0.55));
        Frame f2 = rotated(f1.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e3 = extruded(f2.p, 0.02);
        R v4 = sdfLens<R>(e3.p, 0.015, 0.05, 1u);
        R v5 = e3.apply(v4);
        R v6 = f2.apply(v5);
        R v7 = f1.apply(v6);
        R v8 = onion(v7, 0.00075);
        R v9 = sdfPlane<R>(p0, float3(0.0, -1.0, 0.0), -0.004, 1u);
        R v10 = R.opIntersect(v8, v9);
        float3 q11 = p0;
        float3 c12 = float3(0.05, 0.0, 0.0);
        float3 c13 = float3(0.06, 0.004, 0.0);
        float3 c14 = float3(0.065, 0.012, 0.0);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveQuadratic(h15, q11, c12, c13, c14));
        R v16 = sdfWire<R>(q11, h15, 0.0015, 0.0015 * 0.6667, 1u);
        R v17 = R.opUnion(v10, v16);
        float3 p18 = p - float3(-0.002, 0.012, 0.0);
        float3 p19 = repeatCentered(p18, float3(0.013, 0.0, 0.0), float3(6.0, 1.0, 1.0));
        R v20 = sdfSphere<R>(p19, 0.0058, 2u);
        R v21 = R.opUnion(v17, v20);
        return v21;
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
