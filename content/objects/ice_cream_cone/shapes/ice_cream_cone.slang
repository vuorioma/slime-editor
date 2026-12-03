// Generated from ice_cream_cone.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wire" 2 "waffle" 3 "strawberry" 4 "vanilla" (0 unused).
import sdf;

public struct SealIceCreamCone : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03 + 0.002, 0.002, 0.03 + 0.002));
        Aabb b1 = b0.moved(float3(0.0, 0.002, 0.0));
        Aabb b2 = Aabb.around(float3(0.03, 0.002, 0.0), float3(0.026, 0.06, 0.0), 0.002);
        Aabb b3 = b2.aroundY();
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.026 + 0.002, 0.002, 0.026 + 0.002));
        Aabb b5 = b4.moved(float3(0.0, 0.06, 0.0));
        Aabb b6 = b1.join(b3);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.centered(float3(0.0), float3(max(0.0, 0.035), 0.06, max(0.0, 0.035)));
        Aabb b9 = b8.moved(float3(0.0, 0.06, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.037));
        Aabb b11 = b10.grown(float3(abs(0.002)));
        Aabb b12 = b11.moved(float3(0.0, 0.13, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.032));
        Aabb b14 = b13.grown(float3(abs(0.002)));
        Aabb b15 = b14.moved(float3(0.004, 0.18, 0.0));
        Aabb b16 = b7.join(b9);
        Aabb b17 = b16.join(b12);
        Aabb b18 = b17.join(b15);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.002, 0.0);
        R v1 = sdfTorus<R>(p0, 0.03, 0.002, 1u);
        Frame f2 = repeatedPolar(p, 3);
        R v3 = sdfCapsule<R>(f2.p, float3(0.03, 0.002, 0.0), float3(0.026, 0.06, 0.0), 0.002, 1u);
        R v4 = f2.apply(v3);
        float3 p5 = p - float3(0.0, 0.06, 0.0);
        R v6 = sdfTorus<R>(p5, 0.026, 0.002, 1u);
        R v7 = R.opUnion(v1, v4);
        R v8 = R.opUnion(v7, v6);
        float3 p9 = p - float3(0.0, 0.06, 0.0);
        R v10 = sdfCone<R>(p9, 0.06, 0.0, 0.035, 2u);
        float3 p11 = p - float3(0.0, 0.06, 0.0);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.002, 0.1, 0.002));
        Aabb b13 = b12.moved(float3(0.022, 0.0, 0.0));
        Aabb b14 = b13.aroundY();
        Frame f15 = twisted(p11, 300.0, no_diff(twistFactor(300.0, length(max(abs(b14.lo.xz), abs(b14.hi.xz))))));
        Frame f16 = repeatedPolar(f15.p, 10);
        float3 p17 = f16.p - float3(0.022, 0.0, 0.0);
        R v18 = sdfBox<R>(p17, float3(0.002, 0.1, 0.002), 0.0, 2u);
        R v19 = f16.apply(v18);
        R v20 = f15.apply(v19);
        float3 p21 = p - float3(0.0, 0.06, 0.0);
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.002, 0.1, 0.002));
        Aabb b23 = b22.moved(float3(0.022, 0.0, 0.0));
        Aabb b24 = b23.aroundY();
        Frame f25 = twisted(p21, -300.0, no_diff(twistFactor(-300.0, length(max(abs(b24.lo.xz), abs(b24.hi.xz))))));
        Frame f26 = repeatedPolar(f25.p, 10);
        float3 p27 = f26.p - float3(0.022, 0.0, 0.0);
        R v28 = sdfBox<R>(p27, float3(0.002, 0.1, 0.002), 0.0, 2u);
        R v29 = f26.apply(v28);
        R v30 = f25.apply(v29);
        R v31 = R.opSubtract(v10, v20);
        R v32 = R.opSubtract(v31, v30);
        float3 p33 = p - float3(0.0, 0.13, 0.0);
        R v34 = sdfSphere<R>(p33, 0.037, 3u);
        R v35 = withNoise3(v34, p33, 0.002, 40.0, 2, noise3Factor(0.002, 40.0, 2));
        float3 p36 = p - float3(0.004, 0.18, 0.0);
        R v37 = sdfSphere<R>(p36, 0.032, 4u);
        R v38 = withNoise3(v37, p36, 0.002, 40.0, 2, noise3Factor(0.002, 40.0, 2));
        R v39 = R.opUnion(v8, v32);
        R v40 = R.opUnion(v39, v35);
        R v41 = R.opUnion(v40, v38);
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
