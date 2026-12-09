// Generated from curtains.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "brass" 3 "fabric" 4 "tie" (0 unused).
import sdf;

public struct SlimeCurtains : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.95, 0.0, 0.0), float3(0.95, 2.3, 0.0), length(float2(0.025, 0.025)));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.05, 0.02, 0.25));
        Aabb b2 = b1.moved(float3(0.95, 0.02, 0.0));
        Aabb b3 = b0.join(b2);
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = Aabb.around(float3(-0.95, 2.25, 0.0), float3(0.95, 2.25, 0.0), 0.02);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b7 = b6.moved(float3(0.97, 2.25, 0.0));
        Aabb b8 = b7.mirrored(true, false, false);
        Aabb b9 = b5.join(b8);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.3, 1.1, 0.025));
        Aabb b11 = b10.grown(float3(abs(0.025)));
        Aabb b12 = Aabb(float3(b11.lo.x * max(0.55, 1.0), b11.lo.y, b11.lo.z * max(0.55, 1.0)), float3(b11.hi.x * max(0.55, 1.0), b11.hi.y, b11.hi.z * max(0.55, 1.0)));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.35, 1.1, 0.1));
        Aabb b14 = overlap(b12, b13);
        Aabb b15 = b14.moved(float3(0.55, 1.15, 0.05));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.17 + 0.015, 0.015, 0.17 + 0.015));
        Aabb b18 = Aabb(min(b17.lo * float3(1.0, 0.4, 1.0), b17.hi * float3(1.0, 0.4, 1.0)), max(b17.lo * float3(1.0, 0.4, 1.0), b17.hi * float3(1.0, 0.4, 1.0)));
        Aabb b19 = b18.moved(float3(0.55, 1.0, 0.06));
        Aabb b20 = b19.mirrored(true, false, false);
        Aabb b21 = b4.join(b9);
        Aabb b22 = b21.join(b16);
        Aabb b23 = b22.join(b20);
        return b23;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v1 = sdfBeam<R>(f0.p, float3(0.95, 0.0, 0.0), float3(0.95, 2.3, 0.0), float2(0.025, 0.025), 0.0, 1u);
        float3 p2 = f0.p - float3(0.95, 0.02, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.05, 0.02, 0.25), 0.006, 1u);
        R v4 = R.opUnion(v1, v3);
        R v5 = f0.apply(v4);
        R v6 = sdfCylinder<R>(p, float3(-0.95, 2.25, 0.0), float3(0.95, 2.25, 0.0), 0.02, 0.0, 2u);
        Frame f7 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p8 = f7.p - float3(0.97, 2.25, 0.0);
        R v9 = sdfSphere<R>(p8, 0.04, 2u);
        R v10 = f7.apply(v9);
        R v11 = R.opUnion(v6, v10);
        Frame f12 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p13 = f12.p - float3(0.55, 1.15, 0.05);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.3, 1.1, 0.025));
        Aabb b15 = b14.grown(float3(abs(0.025)));
        Frame f16 = tapered(p13, 0.55, 1.0, 1.1, no_diff(taperFactor(0.55, 1.0, 1.1, length(max(abs(b15.lo.xz), abs(b15.hi.xz))))));
        R v17 = sdfBox<R>(f16.p, float3(0.3, 1.1, 0.025), 0.0, 3u);
        R v18 = displaced(v17, f16.p, 0.025, 22.0);
        R v19 = f16.apply(v18);
        R v20 = sdfBox<R>(p13, float3(0.35, 1.1, 0.1), 0.0, 3u);
        R v21 = R.opIntersect(v19, v20);
        R v22 = f12.apply(v21);
        Frame f23 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p24 = f23.p - float3(0.55, 1.0, 0.06);
        Frame f25 = scaledUneven(p24, float3(1.0, 0.4, 1.0));
        R v26 = sdfTorus<R>(f25.p, 0.17, 0.015, 4u);
        R v27 = f25.apply(v26);
        R v28 = f23.apply(v27);
        R v29 = R.opUnion(v5, v11);
        R v30 = R.opUnion(v29, v22);
        R v31 = R.opUnion(v30, v28);
        return v31;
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
