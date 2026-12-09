// Generated from urn.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "bush" 3 "flowers" (0 unused).
import sdf;

public struct SlimeUrn : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.22, 0.04, 0.22));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(max(0.12, 0.07), 0.11, max(0.12, 0.07)));
        Aabb b3 = b2.moved(float3(0.0, 0.19, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.38, 0.34, 0.38));
        Aabb b5 = b4.moved(float3(0.0, 0.55, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.3 + 0.045, 0.045, 0.3 + 0.045));
        Aabb b7 = b6.moved(float3(0.0, 0.7, 0.0));
        Aabb b8 = b1.join(b3);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b9.join(b7);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.32));
        Aabb b12 = b11.moved(float3(0.0, 0.85, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.22));
        Aabb b14 = b13.moved(float3(0.12, 1.0, 0.08));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.2));
        Aabb b16 = b15.moved(float3(-0.1, 1.02, -0.1));
        Aabb b17 = b12.join(b14);
        Aabb b18 = b17.join(b16);
        Aabb b19 = b18.grown(float3(0.15 * 0.25));
        Aabb b20 = b19.grown(float3(abs(0.025)));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b22 = b21.moved(float3(0.3, 0.9, 0.0));
        Aabb b23 = b22.aroundY();
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b25 = b24.moved(float3(0.16, 1.15, 0.0));
        Aabb b26 = b25.aroundY();
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b28 = b27.moved(float3(0.0, 1.2, 0.0));
        Aabb b29 = b23.join(b26);
        Aabb b30 = b29.join(b28);
        Aabb b31 = b10.join(b20);
        Aabb b32 = b31.join(b30);
        return b32;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.22, 0.04, 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.19, 0.0);
        R v3 = sdfCone<R>(p2, 0.11, 0.12, 0.07, 1u);
        float3 p4 = p - float3(0.0, 0.55, 0.0);
        R v5 = sdfEllipsoid<R>(p4, float3(0.38, 0.34, 0.38), 1u);
        float3 p6 = p - float3(0.0, 0.95, 0.0);
        R v7 = sdfBox<R>(p6, float3(0.5, 0.25, 0.5), 0.0, 1u);
        float3 p8 = p - float3(0.0, 0.8, 0.0);
        R v9 = sdfCylinder<R>(p8, 0.27, 0.2, 0.0, 1u);
        R v10 = R.opSubtract(v5, v7);
        R v11 = R.opSubtract(v10, v9);
        float3 p12 = p - float3(0.0, 0.7, 0.0);
        R v13 = sdfTorus<R>(p12, 0.3, 0.045, 1u);
        R v14 = R.opUnion(v1, v3);
        R v15 = R.opUnion(v14, v11);
        R v16 = R.opUnion(v15, v13);
        float3 p17 = p - float3(0.0, 0.85, 0.0);
        R v18 = sdfSphere<R>(p17, 0.32, 2u);
        float3 p19 = p - float3(0.12, 1.0, 0.08);
        R v20 = sdfSphere<R>(p19, 0.22, 2u);
        float3 p21 = p - float3(-0.1, 1.02, -0.1);
        R v22 = sdfSphere<R>(p21, 0.2, 2u);
        R v23 = R.opSmoothUnion(v18, v20, 0.15);
        R v24 = R.opSmoothUnion(v23, v22, 0.15);
        R v25 = displaced(v24, p, 0.025, 18.0);
        Frame f26 = repeatedPolar(p, 9);
        float3 p27 = f26.p - float3(0.3, 0.9, 0.0);
        R v28 = sdfSphere<R>(p27, 0.05, 3u);
        R v29 = f26.apply(v28);
        Frame f30 = repeatedPolar(p, 5);
        float3 p31 = f30.p - float3(0.16, 1.15, 0.0);
        R v32 = sdfSphere<R>(p31, 0.05, 3u);
        R v33 = f30.apply(v32);
        float3 p34 = p - float3(0.0, 1.2, 0.0);
        R v35 = sdfSphere<R>(p34, 0.05, 3u);
        R v36 = R.opUnion(v29, v33);
        R v37 = R.opUnion(v36, v35);
        R v38 = R.opUnion(v16, v25);
        R v39 = R.opUnion(v38, v37);
        return v39;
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
