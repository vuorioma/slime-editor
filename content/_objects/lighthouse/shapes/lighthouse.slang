// Generated from lighthouse.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "rock" 2 "white" 3 "red" 4 "dark" 5 "glass" 6 "lamp" (0 unused).
import sdf;

public struct SlimeLighthouse : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(2.6));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.4, 1.0), b0.hi * float3(1.0, 0.4, 1.0)), max(b0.lo * float3(1.0, 0.4, 1.0), b0.hi * float3(1.0, 0.4, 1.0)));
        Aabb b2 = b1.grown(float3(abs(0.15)));
        Aabb b3 = b2.moved(float3(0.0, 0.5, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(1.4, 5.0, 1.4));
        Aabb b5 = Aabb(float3(b4.lo.x * max(1.0, 0.62), b4.lo.y, b4.lo.z * max(1.0, 0.62)), float3(b4.hi.x * max(1.0, 0.62), b4.hi.y, b4.hi.z * max(1.0, 0.62)));
        Aabb b6 = b5.moved(float3(0.0, 6.0, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.125, 0.25, 0.1));
        Aabb b8 = b7.grown(float3(0.0, 2.4, 0.0) * (float3(1.0, 3.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 4.0, 1.27));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1.25, 0.1, 1.25));
        Aabb b11 = b10.moved(float3(0.0, 11.1, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(1.2 + 0.025, 0.025, 1.2 + 0.025));
        Aabb b13 = b12.moved(float3(0.0, 0.5, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.025, 0.25, 0.025));
        Aabb b15 = b14.moved(float3(1.2, 0.25, 0.0));
        Aabb b16 = b15.aroundY();
        Aabb b17 = b13.join(b16);
        Aabb b18 = b17.moved(float3(0.0, 11.2, 0.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(max(0.85, 0.1), 0.45, max(0.85, 0.1)));
        Aabb b20 = b19.moved(float3(0.0, 12.8, 0.0));
        Aabb b21 = Aabb.around(float3(0.0, 13.2, 0.0), float3(0.0, 14.0, 0.0), 0.03);
        Aabb b22 = b9.join(b11);
        Aabb b23 = b22.join(b18);
        Aabb b24 = b23.join(b20);
        Aabb b25 = b24.join(b21);
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.75 + 0.02, 0.65, 0.75 + 0.02));
        Aabb b27 = b26.moved(float3(0.0, 11.85, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.38));
        Aabb b29 = b28.moved(float3(0.0, 11.85, 0.0));
        Aabb b30 = b3.join(b6);
        Aabb b31 = b30.join(b25);
        Aabb b32 = b31.join(b27);
        Aabb b33 = b32.join(b29);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.5, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.4, 1.0));
        R v2 = sdfSphere<R>(f1.p, 2.6, 1u);
        R v3 = f1.apply(v2);
        R v4 = withNoise3(v3, p0, 0.15, 1.5, 3, noise3Factor(0.15, 1.5, 3));
        float3 p5 = p - float3(0.0, 6.0, 0.0);
        Aabb b6 = Aabb.centered(float3(0.0), float3(1.4, 5.0, 1.4));
        Frame f7 = tapered(p5, 1.0, 0.62, 5.0, no_diff(taperFactor(1.0, 0.62, 5.0, length(max(abs(b6.lo.xz), abs(b6.hi.xz))))));
        R v8 = sdfCylinder<R>(f7.p, 1.4, 5.0, 0.0, 3u);
        R v9 = f7.apply(v8);
        float3 p10 = p - float3(0.0, 3.0, 0.0);
        float3 p11 = repeatCentered(p10, float3(0.0, 2.8, 0.0), float3(1.0, 3.0, 1.0));
        float v12 = sdfBox<float>(p11, float3(2.5, 0.7, 2.5), 0.0, 0u);
        R v13 = v12 < 0.0 ? v9.withSlot(2u) : v9;
        float3 p14 = p - float3(0.0, 4.0, 1.27);
        float3 p15 = repeatCentered(p14, float3(0.0, 2.4, 0.0), float3(1.0, 3.0, 1.0));
        R v16 = sdfBox<R>(p15, float3(0.125, 0.25, 0.1), 0.04, 4u);
        float3 p17 = p - float3(0.0, 11.1, 0.0);
        R v18 = sdfCylinder<R>(p17, 1.25, 0.1, 0.04, 4u);
        float3 p19 = p - float3(0.0, 11.2, 0.0);
        float3 p20 = p19 - float3(0.0, 0.5, 0.0);
        R v21 = sdfTorus<R>(p20, 1.2, 0.025, 4u);
        Frame f22 = repeatedPolar(p19, 24);
        float3 p23 = f22.p - float3(1.2, 0.25, 0.0);
        R v24 = sdfCylinder<R>(p23, 0.025, 0.25, 0.0, 4u);
        R v25 = f22.apply(v24);
        R v26 = R.opUnion(v21, v25);
        float3 p27 = p - float3(0.0, 12.8, 0.0);
        R v28 = sdfCone<R>(p27, 0.45, 0.85, 0.1, 4u);
        R v29 = sdfCylinder<R>(p, float3(0.0, 13.2, 0.0), float3(0.0, 14.0, 0.0), 0.03, 0.0, 4u);
        R v30 = R.opUnion(v16, v18);
        R v31 = R.opUnion(v30, v26);
        R v32 = R.opUnion(v31, v28);
        R v33 = R.opUnion(v32, v29);
        float3 p34 = p - float3(0.0, 11.85, 0.0);
        R v35 = sdfTube<R>(p34, 0.75, 0.02, 0.65, 5u);
        float3 p36 = p - float3(0.0, 11.85, 0.0);
        R v37 = sdfSphere<R>(p36, 0.38, 6u);
        R v38 = R.opUnion(v4, v13);
        R v39 = R.opUnion(v38, v33);
        R v40 = R.opUnion(v39, v35);
        R v41 = R.opUnion(v40, v37);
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
