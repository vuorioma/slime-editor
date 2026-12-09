// Generated from ice_cream_cone.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wire" 2 "waffle" 3 "strawberry" 4 "vanilla" (0 unused).
import sdf;

public struct SlimeIceCreamCone : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03 + 0.002, 0.002, 0.03 + 0.002));
        Aabb b1 = b0.moved(float3(0.0, 0.002, 0.0));
        float3 c2 = float3(0.03, 0.002, 0.0);
        float3 c3 = float3(0.026, 0.06, 0.0);
        Aabb b4 = Aabb.around(c2, c3, 0.0);
        Aabb b5 = b4.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b6 = b5.aroundY();
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.026 + 0.002, 0.002, 0.026 + 0.002));
        Aabb b8 = b7.moved(float3(0.0, 0.06, 0.0));
        Aabb b9 = b1.join(b6);
        Aabb b10 = b9.join(b8);
        Aabb b11 = Aabb.centered(float3(0.0), float3(max(0.0, 0.035), 0.06, max(0.0, 0.035)));
        Aabb b12 = b11.moved(float3(0.0, 0.06, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.037));
        Aabb b14 = b13.grown(float3(abs(0.002)));
        Aabb b15 = b14.moved(float3(0.0, 0.13, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.032));
        Aabb b17 = b16.grown(float3(abs(0.002)));
        Aabb b18 = b17.moved(float3(0.004, 0.18, 0.0));
        Aabb b19 = b10.join(b12);
        Aabb b20 = b19.join(b15);
        Aabb b21 = b20.join(b18);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.002, 0.0);
        R v1 = sdfTorus<R>(p0, 0.03, 0.002, 1u);
        Frame f2 = repeatedPolar(p, 3);
        float3 q3 = f2.p;
        float3 c4 = float3(0.03, 0.002, 0.0);
        float3 c5 = float3(0.026, 0.06, 0.0);
        CurveHit h6 = CurveHit.start();
        h6 = no_diff(curveLine(h6, q3, c4, c5));
        R v7 = sdfWire<R>(q3, h6, 0.002, 0.002 * 1.0, 1u);
        R v8 = f2.apply(v7);
        float3 p9 = p - float3(0.0, 0.06, 0.0);
        R v10 = sdfTorus<R>(p9, 0.026, 0.002, 1u);
        R v11 = R.opUnion(v1, v8);
        R v12 = R.opUnion(v11, v10);
        float3 p13 = p - float3(0.0, 0.06, 0.0);
        R v14 = sdfCone<R>(p13, 0.06, 0.0, 0.035, 2u);
        float3 p15 = p - float3(0.0, 0.06, 0.0);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.002, 0.1, 0.002));
        Aabb b17 = b16.moved(float3(0.022, 0.0, 0.0));
        Aabb b18 = b17.aroundY();
        Frame f19 = twisted(p15, 300.0, no_diff(twistFactor(300.0, length(max(abs(b18.lo.xz), abs(b18.hi.xz))))));
        Frame f20 = repeatedPolar(f19.p, 10);
        float3 p21 = f20.p - float3(0.022, 0.0, 0.0);
        R v22 = sdfBox<R>(p21, float3(0.002, 0.1, 0.002), 0.0, 2u);
        R v23 = f20.apply(v22);
        R v24 = f19.apply(v23);
        float3 p25 = p - float3(0.0, 0.06, 0.0);
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.002, 0.1, 0.002));
        Aabb b27 = b26.moved(float3(0.022, 0.0, 0.0));
        Aabb b28 = b27.aroundY();
        Frame f29 = twisted(p25, -300.0, no_diff(twistFactor(-300.0, length(max(abs(b28.lo.xz), abs(b28.hi.xz))))));
        Frame f30 = repeatedPolar(f29.p, 10);
        float3 p31 = f30.p - float3(0.022, 0.0, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.002, 0.1, 0.002), 0.0, 2u);
        R v33 = f30.apply(v32);
        R v34 = f29.apply(v33);
        R v35 = R.opSubtract(v14, v24);
        R v36 = R.opSubtract(v35, v34);
        float3 p37 = p - float3(0.0, 0.13, 0.0);
        R v38 = sdfSphere<R>(p37, 0.037, 3u);
        R v39 = withNoise3(v38, p37, 0.002, 40.0, 2, noise3Factor(0.002, 40.0, 2));
        float3 p40 = p - float3(0.004, 0.18, 0.0);
        R v41 = sdfSphere<R>(p40, 0.032, 4u);
        R v42 = withNoise3(v41, p40, 0.002, 40.0, 2, noise3Factor(0.002, 40.0, 2));
        R v43 = R.opUnion(v12, v36);
        R v44 = R.opUnion(v43, v39);
        R v45 = R.opUnion(v44, v42);
        return v45;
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
