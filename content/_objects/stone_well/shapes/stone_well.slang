// Generated from stone_well.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "water" 3 "wood" 4 "roof" 5 "rope" (0 unused).
import sdf;

public struct SlimeStoneWell : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.68 + 0.11, 0.4, 0.68 + 0.11));
        Aabb b1 = b0.grown(float3(abs(0.02)));
        Aabb b2 = b1.moved(float3(0.0, 0.4, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.58, 0.01, 0.58));
        Aabb b4 = b3.moved(float3(0.0, 0.3, 0.0));
        Aabb b5 = Aabb.around(float3(0.7, 0.4, 0.0), float3(0.7, 2.05, 0.0), length(float2(0.06, 0.06)));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = Aabb.around(float3(-0.7, 1.6, 0.0), float3(0.72, 1.6, 0.0), 0.06);
        float3 c8 = float3(0.72, 1.6, 0.0);
        float3 c9 = float3(0.85, 1.6, 0.0);
        float3 c10 = float3(0.85, 1.45, 0.0);
        float3 c11 = float3(0.95, 1.45, 0.0);
        Aabb b12 = Aabb.around(c8, c9, 0.0).join(Aabb.around(c9, c10, 0.0)).join(Aabb.around(c10, c11, 0.0));
        Aabb b13 = b12.grown(float3((0.02 * max(1.0, 1.0))));
        Aabb b14 = b6.join(b7);
        Aabb b15 = b14.join(b13);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.9, 0.025, 0.425));
        Aabb b17 = b16.moved(float3(0.0, 0.0, 0.36));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 35.0));
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = b19.moved(float3(0.0, 2.25, 0.0));
        Aabb b21 = Aabb.around(float3(-0.3, 1.6, 0.0), float3(0.3, 1.6, 0.0), 0.065);
        Aabb b22 = Aabb.around(float3(0.1, 1.55, 0.0), float3(0.1, 1.0, 0.0), 0.008);
        Aabb b23 = b21.join(b22);
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.1 + 0.01, 0.1, 0.1 + 0.01));
        Aabb b25 = Aabb(float3(b24.lo.x * max(0.8, 1.0), b24.lo.y, b24.lo.z * max(0.8, 1.0)), float3(b24.hi.x * max(0.8, 1.0), b24.hi.y, b24.hi.z * max(0.8, 1.0)));
        Aabb b26 = b25.moved(float3(0.1, 0.9, 0.0));
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.1 + 0.004, 0.004, 0.1 + 0.004));
        Aabb b28 = b27.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b29 = b28.moved(float3(0.1, 1.0, 0.0));
        Aabb b30 = b2.join(b4);
        Aabb b31 = b30.join(b15);
        Aabb b32 = b31.join(b20);
        Aabb b33 = b32.join(b23);
        Aabb b34 = b33.join(b26);
        Aabb b35 = b34.join(b29);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.4, 0.0);
        R v1 = sdfTube<R>(p0, 0.68, 0.11, 0.4, 1u);
        R v2 = withNoise3(v1, p0, 0.02, 6.0, 2, noise3Factor(0.02, 6.0, 2));
        float3 p3 = p - float3(0.0, 0.3, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.58, 0.01, 0.0, 2u);
        Frame f5 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v6 = sdfBeam<R>(f5.p, float3(0.7, 0.4, 0.0), float3(0.7, 2.05, 0.0), float2(0.06, 0.06), 0.0, 3u);
        R v7 = f5.apply(v6);
        R v8 = sdfCylinder<R>(p, float3(-0.7, 1.6, 0.0), float3(0.72, 1.6, 0.0), 0.06, 0.0, 3u);
        float3 q9 = p;
        float3 c10 = float3(0.72, 1.6, 0.0);
        float3 c11 = float3(0.85, 1.6, 0.0);
        float3 c12 = float3(0.85, 1.45, 0.0);
        float3 c13 = float3(0.95, 1.45, 0.0);
        CurveHit h14 = CurveHit.start();
        h14 = no_diff(curveLine(h14, q9, c10, c11));
        h14 = no_diff(curveLine(h14, q9, c11, c12));
        h14 = no_diff(curveLine(h14, q9, c12, c13));
        R v15 = sdfWire<R>(q9, h14, 0.02, 0.02 * 1.0, 3u);
        R v16 = R.opUnion(v7, v8);
        R v17 = R.opUnion(v16, v15);
        float3 p18 = p - float3(0.0, 2.25, 0.0);
        Frame f19 = mirrorAcross(p18, float3(0.0, 0.0, 1.0));
        Frame f20 = rotated(f19.p, float3(1.0, 0.0, 0.0), 35.0);
        float3 p21 = f20.p - float3(0.0, 0.0, 0.36);
        R v22 = sdfBox<R>(p21, float3(0.9, 0.025, 0.425), 0.01, 4u);
        R v23 = f20.apply(v22);
        R v24 = f19.apply(v23);
        R v25 = sdfCylinder<R>(p, float3(-0.3, 1.6, 0.0), float3(0.3, 1.6, 0.0), 0.065, 0.0, 5u);
        R v26 = sdfCylinder<R>(p, float3(0.1, 1.55, 0.0), float3(0.1, 1.0, 0.0), 0.008, 0.0, 5u);
        R v27 = R.opUnion(v25, v26);
        float3 p28 = p - float3(0.1, 0.9, 0.0);
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.1 + 0.01, 0.1, 0.1 + 0.01));
        Frame f30 = tapered(p28, 0.8, 1.0, 0.1, no_diff(taperFactor(0.8, 1.0, 0.1, length(max(abs(b29.lo.xz), abs(b29.hi.xz))))));
        R v31 = sdfTube<R>(f30.p, 0.1, 0.01, 0.1, 3u);
        R v32 = f30.apply(v31);
        float3 p33 = p - float3(0.1, 1.0, 0.0);
        Frame f34 = rotated(p33, float3(1.0, 0.0, 0.0), 90.0);
        R v35 = sdfCappedTorus<R>(f34.p, 0.1, 0.004, 90.0, 5u);
        R v36 = f34.apply(v35);
        R v37 = R.opUnion(v2, v4);
        R v38 = R.opUnion(v37, v17);
        R v39 = R.opUnion(v38, v24);
        R v40 = R.opUnion(v39, v27);
        R v41 = R.opUnion(v40, v32);
        R v42 = R.opUnion(v41, v36);
        return v42;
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
