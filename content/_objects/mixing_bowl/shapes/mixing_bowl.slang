// Generated from mixing_bowl.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glaze" 2 "batter" 3 "wood" (0 unused).
import sdf;

public struct SlimeMixingBowl : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.135 + 0.003)), float3((0.135 + 0.003), min(0.0 + 0.003, (0.135 + 0.003)), (0.135 + 0.003)));
        Aabb b1 = b0.moved(float3(0.0, 0.135, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.137 + 0.0035, 0.0035, 0.137 + 0.0035));
        Aabb b3 = b2.moved(float3(0.0, 0.135, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.06, 0.006, 0.06));
        Aabb b5 = b1.join(b3);
        Aabb b6 = b5.join(b4);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.13));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.2, 0.01, 0.2));
        Aabb b9 = b8.moved(float3(0.0, 0.07, 0.0));
        Aabb b10 = overlap(b7, b9);
        Aabb b11 = b10.moved(float3(0.0, 0.06, 0.0));
        Aabb b12 = Aabb.around(float3(0.03, 0.085, 0.0), float3(0.2, 0.22, 0.0), 0.007);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b14 = Aabb(min(b13.lo * float3(1.0, 0.4, 1.0), b13.hi * float3(1.0, 0.4, 1.0)), max(b13.lo * float3(1.0, 0.4, 1.0), b13.hi * float3(1.0, 0.4, 1.0)));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), -50.0));
        Aabb b16 = b15.moved(float3(0.02, 0.075, 0.0));
        Aabb b17 = b12.join(b16);
        Aabb b18 = b6.join(b11);
        Aabb b19 = b18.join(b17);
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.135, 0.0);
        R v1 = sdfBowl<R>(p0, 0.135, 0.0, 0.003, 1u);
        float3 p2 = p - float3(0.0, 0.135, 0.0);
        R v3 = sdfTorus<R>(p2, 0.137, 0.0035, 1u);
        R v4 = sdfCylinder<R>(p, 0.06, 0.006, 0.003, 1u);
        R v5 = R.opUnion(v1, v3);
        R v6 = R.opUnion(v5, v4);
        float3 p7 = p - float3(0.0, 0.06, 0.0);
        R v8 = sdfSphere<R>(p7, 0.13, 2u);
        float3 p9 = p7 - float3(0.0, 0.07, 0.0);
        R v10 = sdfBox<R>(p9, float3(0.2, 0.01, 0.2), 0.0, 2u);
        R v11 = R.opIntersect(v8, v10);
        R v12 = sdfCylinder<R>(p, float3(0.03, 0.085, 0.0), float3(0.2, 0.22, 0.0), 0.007, 0.002, 3u);
        float3 p13 = p - float3(0.02, 0.075, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), -50.0);
        Frame f15 = scaledUneven(f14.p, float3(1.0, 0.4, 1.0));
        R v16 = sdfSphere<R>(f15.p, 0.025, 3u);
        R v17 = f15.apply(v16);
        R v18 = f14.apply(v17);
        R v19 = R.opUnion(v12, v18);
        R v20 = R.opUnion(v6, v11);
        R v21 = R.opUnion(v20, v19);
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
