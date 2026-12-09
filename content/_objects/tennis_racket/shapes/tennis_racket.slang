// Generated from tennis_racket.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "frame" 2 "string" 3 "grip" (0 unused).
import sdf;

public struct SlimeTennisRacket : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.12 + 0.011, 0.011, 0.12 + 0.011));
        Aabb b1 = Aabb(min(b0.lo * float3(1.3, 1.0, 1.0), b0.hi * float3(1.3, 1.0, 1.0)), max(b0.lo * float3(1.3, 1.0, 1.0), b0.hi * float3(1.3, 1.0, 1.0)));
        Aabb b2 = b1.moved(float3(0.2, 0.0, 0.0));
        Aabb b3 = Aabb.around(float3(0.045, 0.0, 0.025), float3(-0.07, 0.0, 0.008), length(float2(0.008, 0.01)));
        Aabb b4 = Aabb.around(float3(0.045, 0.0, -0.025), float3(-0.07, 0.0, -0.008), length(float2(0.008, 0.01)));
        Aabb b5 = b2.join(b3);
        Aabb b6 = b5.join(b4);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.12, 0.002, 0.12));
        Aabb b8 = Aabb(min(b7.lo * float3(1.3, 1.0, 1.0), b7.hi * float3(1.3, 1.0, 1.0)), max(b7.lo * float3(1.3, 1.0, 1.0), b7.hi * float3(1.3, 1.0, 1.0)));
        Aabb b9 = b8.moved(float3(0.2, 0.0, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.00075, 0.0015, 0.15));
        Aabb b11 = b10.grown(float3(0.016, 0.0, 0.0) * (float3(21.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b12 = b11.moved(float3(0.2, 0.0, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.2, 0.0015, 0.00075));
        Aabb b14 = b13.grown(float3(0.0, 0.0, 0.016) * (float3(1.0, 1.0, 15.0) - 1.0) * 0.5);
        Aabb b15 = b14.moved(float3(0.2, 0.0, 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = overlap(b9, b16);
        Aabb b18 = Aabb.around(float3(-0.07, 0.0, 0.0), float3(-0.34, 0.0, 0.0), 0.016);
        Aabb b19 = b6.join(b17);
        Aabb b20 = b19.join(b18);
        Aabb b21 = b20.moved(float3(0.0, 0.012, 0.0));
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        float3 p1 = p0 - float3(0.2, 0.0, 0.0);
        Frame f2 = scaledUneven(p1, float3(1.3, 1.0, 1.0));
        R v3 = sdfTorus<R>(f2.p, 0.12, 0.011, 1u);
        R v4 = f2.apply(v3);
        R v5 = sdfBeam<R>(p0, float3(0.045, 0.0, 0.025), float3(-0.07, 0.0, 0.008), float2(0.008, 0.01), 0.006, 1u);
        R v6 = sdfBeam<R>(p0, float3(0.045, 0.0, -0.025), float3(-0.07, 0.0, -0.008), float2(0.008, 0.01), 0.006, 1u);
        R v7 = R.opUnion(v4, v5);
        R v8 = R.opUnion(v7, v6);
        float3 p9 = p0 - float3(0.2, 0.0, 0.0);
        Frame f10 = scaledUneven(p9, float3(1.3, 1.0, 1.0));
        R v11 = sdfCylinder<R>(f10.p, 0.12, 0.002, 0.0, 2u);
        R v12 = f10.apply(v11);
        float3 p13 = p0 - float3(0.2, 0.0, 0.0);
        float3 p14 = repeatCentered(p13, float3(0.016, 0.0, 0.0), float3(21.0, 1.0, 1.0));
        R v15 = sdfBox<R>(p14, float3(0.00075, 0.0015, 0.15), 0.0, 2u);
        float3 p16 = p0 - float3(0.2, 0.0, 0.0);
        float3 p17 = repeatCentered(p16, float3(0.0, 0.0, 0.016), float3(1.0, 1.0, 15.0));
        R v18 = sdfBox<R>(p17, float3(0.2, 0.0015, 0.00075), 0.0, 2u);
        R v19 = R.opUnion(v15, v18);
        R v20 = R.opIntersect(v12, v19);
        R v21 = sdfCylinder<R>(p0, float3(-0.07, 0.0, 0.0), float3(-0.34, 0.0, 0.0), 0.016, 0.006, 3u);
        R v22 = R.opUnion(v8, v20);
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
