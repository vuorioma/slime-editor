// Generated from rubber_duck.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "yellow" 2 "orange" 3 "black" (0 unused).
import sdf;

public struct SlimeRubberDuck : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.05, 0.035, 0.04));
        Aabb b1 = b0.moved(float3(0.0, 0.035, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b3 = overlap(b1, b2);
        float3 c4 = float3(-0.03, 0.035, 0.0);
        float3 c5 = float3(-0.05, 0.05, 0.0);
        float3 c6 = float3(-0.058, 0.068, 0.0);
        Aabb b7 = Aabb.around(c4, c6, 0.0).join(Aabb.around(c5, c5, 0.0));
        Aabb b8 = b7.grown(float3((0.022 * max(1.0, 0.1818))));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.027));
        Aabb b10 = b9.moved(float3(0.025, 0.075, 0.0));
        Aabb b11 = b3.join(b8);
        Aabb b12 = b11.join(b10);
        Aabb b13 = b12.grown(float3(0.02 * 0.25));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.018));
        Aabb b15 = Aabb(min(b14.lo * float3(1.0, 0.45, 0.8), b14.hi * float3(1.0, 0.45, 0.8)), max(b14.lo * float3(1.0, 0.45, 0.8), b14.hi * float3(1.0, 0.45, 0.8)));
        Aabb b16 = b15.moved(float3(0.054, 0.07, 0.0));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.0045));
        Aabb b18 = b17.moved(float3(0.042, 0.084, 0.016));
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = b13.join(b16);
        Aabb b21 = b20.join(b19);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.05, 0.035, 0.04), 1u);
        R v2 = sdfPlane<R>(p, float3(0.0, -1.0, 0.0), 0.0, 1u);
        R v3 = R.opIntersect(v1, v2);
        float3 q4 = p;
        float3 c5 = float3(-0.03, 0.035, 0.0);
        float3 c6 = float3(-0.05, 0.05, 0.0);
        float3 c7 = float3(-0.058, 0.068, 0.0);
        CurveHit h8 = CurveHit.start();
        h8 = no_diff(curveQuadratic(h8, q4, c5, c6, c7));
        R v9 = sdfWire<R>(q4, h8, 0.022, 0.022 * 0.1818, 1u);
        float3 p10 = p - float3(0.025, 0.075, 0.0);
        R v11 = sdfSphere<R>(p10, 0.027, 1u);
        R v12 = R.opSmoothUnion(v3, v9, 0.02);
        R v13 = R.opSmoothUnion(v12, v11, 0.02);
        float3 p14 = p - float3(0.054, 0.07, 0.0);
        Frame f15 = scaledUneven(p14, float3(1.0, 0.45, 0.8));
        R v16 = sdfSphere<R>(f15.p, 0.018, 2u);
        R v17 = f15.apply(v16);
        Frame f18 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p19 = f18.p - float3(0.042, 0.084, 0.016);
        R v20 = sdfSphere<R>(p19, 0.0045, 3u);
        R v21 = f18.apply(v20);
        R v22 = R.opUnion(v13, v17);
        R v23 = R.opUnion(v22, v21);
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
