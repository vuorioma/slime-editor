// Generated from window.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wall" 2 "stone" 3 "paint" 4 "glass" 5 "box" 6 "flower" (0 unused).
import sdf;

public struct SlimeWindow : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.9, 1.3, 0.15));
        Aabb b1 = b0.moved(float3(0.0, 1.3, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.6, 0.03, 0.2));
        Aabb b3 = b2.moved(float3(0.0, 0.88, 0.05));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.6, 0.1, 0.17));
        Aabb b5 = b4.moved(float3(0.0, 2.45, 0.02));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.5, 0.75, 0.04));
        Aabb b8 = b7.moved(float3(0.0, 1.65, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.45, 0.025, 0.03));
        Aabb b10 = b9.moved(float3(0.0, 1.65, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.145, 0.17, 0.015));
        Aabb b12 = b11.grown(float3(0.293, 0.343, 0.0) * (float3(3.0, 4.0, 1.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(0.0, 1.65, 0.02));
        Aabb b14 = b8.join(b10);
        Aabb b15 = b14.join(b13);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.44, 0.69, 0.004));
        Aabb b17 = b16.moved(float3(0.0, 1.65, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.45, 0.07, 0.09));
        Aabb b19 = b18.moved(float3(0.0, 0.98, 0.2));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b21 = b20.aroundY().grown(float3(0.02, 0.02, 0.01) + float3(0.1, 0.0, 0.07) * (float3(8.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b22 = b21.moved(float3(0.0, 1.08, 0.2));
        Aabb b23 = b1.join(b6);
        Aabb b24 = b23.join(b15);
        Aabb b25 = b24.join(b17);
        Aabb b26 = b25.join(b19);
        Aabb b27 = b26.join(b22);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.3, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.9, 1.3, 0.15), 0.0, 1u);
        float3 p2 = p - float3(0.0, 1.65, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.5, 0.75, 0.2), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(0.0, 0.88, 0.05);
        R v6 = sdfBox<R>(p5, float3(0.6, 0.03, 0.2), 0.01, 2u);
        float3 p7 = p - float3(0.0, 2.45, 0.02);
        R v8 = sdfBox<R>(p7, float3(0.6, 0.1, 0.17), 0.01, 2u);
        R v9 = R.opUnion(v6, v8);
        float3 p10 = p - float3(0.0, 1.65, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.5, 0.75, 0.04), 0.0, 3u);
        float3 p12 = p - float3(0.0, 1.65, 0.0);
        R v13 = sdfBox<R>(p12, float3(0.44, 0.69, 0.1), 0.0, 3u);
        R v14 = R.opSubtract(v11, v13);
        float3 p15 = p - float3(0.0, 1.65, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.45, 0.025, 0.03), 0.0, 3u);
        float3 p17 = p - float3(0.0, 1.65, 0.02);
        float3 p18 = repeatCentered(p17, float3(0.293, 0.343, 0.0), float3(3.0, 4.0, 1.0));
        R v19 = sdfBoxFrame<R>(p18, float3(0.145, 0.17, 0.015), 0.007, 3u);
        R v20 = R.opUnion(v14, v16);
        R v21 = R.opUnion(v20, v19);
        float3 p22 = p - float3(0.0, 1.65, 0.0);
        R v23 = sdfBox<R>(p22, float3(0.44, 0.69, 0.004), 0.0, 4u);
        float3 p24 = p - float3(0.0, 0.98, 0.2);
        R v25 = sdfBox<R>(p24, float3(0.45, 0.07, 0.09), 0.01, 5u);
        float3 p26 = p - float3(0.0, 1.08, 0.2);
        Frame f27 = scattered(p26, float3(0.1, 0.0, 0.07), float3(8.0, 1.0, 2.0), float3(0.02, 0.02, 0.01), 0.0, 0.0);
        R v28 = sdfSphere<R>(f27.p, 0.03, 6u);
        R v29 = f27.apply(v28);
        R v30 = R.opUnion(v4, v9);
        R v31 = R.opUnion(v30, v21);
        R v32 = R.opUnion(v31, v23);
        R v33 = R.opUnion(v32, v25);
        R v34 = R.opUnion(v33, v29);
        return v34;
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
