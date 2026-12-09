// Generated from coconut.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "husk" 2 "eye" 3 "flesh" (0 unused).
import sdf;

public struct SlimeCoconut : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.95, 1.05), b0.hi * float3(1.0, 0.95, 1.05)), max(b0.lo * float3(1.0, 0.95, 1.05), b0.hi * float3(1.0, 0.95, 1.05)));
        Aabb b2 = b1.grown(float3(abs(0.002)));
        Aabb b3 = b2.moved(float3(0.0, 0.058, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.006));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 0.3, 1.0), b4.hi * float3(1.0, 0.3, 1.0)), max(b4.lo * float3(1.0, 0.3, 1.0), b4.hi * float3(1.0, 0.3, 1.0)));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b7 = b6.moved(float3(0.01, 0.0, 0.0));
        Aabb b8 = b7.aroundY();
        Aabb b9 = b8.moved(float3(0.054, 0.07, 0.0));
        Aabb b10 = Aabb(float3(-(0.056 + 0.003)), float3((0.056 + 0.003), min(0.0 + 0.003, (0.056 + 0.003)), (0.056 + 0.003)));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b12 = b11.moved(float3(0.0, 0.056, 0.0));
        Aabb b13 = Aabb(float3(-(0.047 + 0.006)), float3((0.047 + 0.006), min(0.0 + 0.006, (0.047 + 0.006)), (0.047 + 0.006)));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b15 = b14.moved(float3(0.0, 0.056, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.048 + 0.007, 0.001, 0.048 + 0.007));
        Aabb b17 = b16.moved(float3(0.0, 0.056, 0.0));
        Aabb b18 = b15.join(b17);
        Aabb b19 = b12.join(b18);
        Aabb b20 = b19.moved(float3(0.14, 0.0, 0.0));
        Aabb b21 = b3.join(b9);
        Aabb b22 = b21.join(b20);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.058, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.95, 1.05));
        R v2 = sdfSphere<R>(f1.p, 0.06, 1u);
        R v3 = f1.apply(v2);
        R v4 = withNoise3(v3, p0, 0.002, 45.0, 2, noise3Factor(0.002, 45.0, 2));
        float3 p5 = p - float3(0.054, 0.07, 0.0);
        Frame f6 = repeatedPolar(p5, 3);
        float3 p7 = f6.p - float3(0.01, 0.0, 0.0);
        Frame f8 = rotated(p7, float3(0.0, 0.0, 1.0), 90.0);
        Frame f9 = scaledUneven(f8.p, float3(1.0, 0.3, 1.0));
        R v10 = sdfSphere<R>(f9.p, 0.006, 2u);
        R v11 = f9.apply(v10);
        R v12 = f8.apply(v11);
        R v13 = f6.apply(v12);
        float3 p14 = p - float3(0.14, 0.0, 0.0);
        float3 p15 = p14 - float3(0.0, 0.056, 0.0);
        Frame f16 = rotated(p15, float3(1.0, 0.0, 0.0), 180.0);
        R v17 = sdfBowl<R>(f16.p, 0.056, 0.0, 0.003, 1u);
        R v18 = f16.apply(v17);
        float3 p19 = p14 - float3(0.0, 0.056, 0.0);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 180.0);
        R v21 = sdfBowl<R>(f20.p, 0.047, 0.0, 0.006, 3u);
        R v22 = f20.apply(v21);
        float3 p23 = p14 - float3(0.0, 0.056, 0.0);
        R v24 = sdfTube<R>(p23, 0.048, 0.007, 0.001, 3u);
        R v25 = R.opUnion(v22, v24);
        R v26 = R.opUnion(v18, v25);
        R v27 = R.opUnion(v4, v13);
        R v28 = R.opUnion(v27, v26);
        return v28;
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
