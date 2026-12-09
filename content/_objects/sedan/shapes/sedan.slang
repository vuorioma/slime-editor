// Generated from sedan.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glass" 2 "paint" 3 "trim" 4 "headlight" 5 "taillight" 6 "tire" 7 "rim" (0 unused).
import sdf;

public struct SlimeSedan : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(2.25, 0.3, 0.9));
        Aabb b1 = b0.moved(float3(0.0, 0.62, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(1.2, 0.25, 0.8));
        Aabb b3 = Aabb(float3(b2.lo.x * max(1.0, 0.82), b2.lo.y, b2.lo.z * max(1.0, 0.82)), float3(b2.hi.x * max(1.0, 0.82), b2.hi.y, b2.hi.z * max(1.0, 0.82)));
        Aabb b4 = b3.moved(float3(-0.15, 1.12, 0.0));
        Aabb b5 = b1.join(b4);
        Aabb b6 = b5.grown(float3(0.25 * 0.25));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.04, 0.09, 0.85));
        Aabb b8 = b7.moved(float3(2.24, 0.45, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.04, 0.09, 0.85));
        Aabb b10 = b9.moved(float3(-2.24, 0.45, 0.0));
        Aabb b11 = b8.join(b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.03, 0.06, 0.15));
        Aabb b13 = b12.moved(float3(2.23, 0.72, 0.65));
        Aabb b14 = b13.mirrored(false, false, true);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.03, 0.05, 0.125));
        Aabb b16 = b15.moved(float3(-2.23, 0.75, 0.7));
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.25 + 0.08, 0.08, 0.25 + 0.08));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.22, 0.08, 0.22));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.09, 0.01, 0.02));
        Aabb b21 = b20.moved(float3(0.12, 0.0, 0.0));
        Aabb b22 = b21.aroundY();
        Aabb b23 = b22.moved(float3(0.0, 0.08, 0.0));
        Aabb b24 = b19.join(b23);
        Aabb b25 = b18.join(b24);
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b27 = b26.moved(float3(1.4, 0.33, 0.78));
        Aabb b28 = b27.mirrored(true, false, false);
        Aabb b29 = b28.mirrored(false, false, true);
        Aabb b30 = b6.join(b11);
        Aabb b31 = b30.join(b14);
        Aabb b32 = b31.join(b17);
        Aabb b33 = b32.join(b29);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.62, 0.0);
        R v1 = sdfBox<R>(p0, float3(2.25, 0.3, 0.9), 0.2, 2u);
        float3 p2 = p - float3(-0.15, 1.12, 0.0);
        Aabb b3 = Aabb.centered(float3(0.0), float3(1.2, 0.25, 0.8));
        Frame f4 = tapered(p2, 1.0, 0.82, 0.25, no_diff(taperFactor(1.0, 0.82, 0.25, length(max(abs(b3.lo.xz), abs(b3.hi.xz))))));
        R v5 = sdfBox<R>(f4.p, float3(1.2, 0.25, 0.8), 0.25, 2u);
        R v6 = f4.apply(v5);
        R v7 = R.opSmoothUnion(v1, v6, 0.25);
        Frame f8 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f9 = mirrorAcross(f8.p, float3(0.0, 0.0, 1.0));
        float3 p10 = f9.p - float3(1.4, 0.33, 0.95);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        R v12 = sdfCylinder<R>(f11.p, 0.45, 0.2, 0.0, 2u);
        R v13 = f11.apply(v12);
        R v14 = f9.apply(v13);
        R v15 = f8.apply(v14);
        R v16 = R.opSubtract(v7, v15);
        float3 p17 = p - float3(-0.1, 1.18, 0.0);
        float v18 = sdfBox<float>(p17, float3(1.15, 0.16, 0.95), 0.0, 0u);
        R v19 = v18 < 0.0 ? v16.withSlot(1u) : v16;
        float3 p20 = p - float3(2.24, 0.45, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.04, 0.09, 0.85), 0.04, 3u);
        float3 p22 = p - float3(-2.24, 0.45, 0.0);
        R v23 = sdfBox<R>(p22, float3(0.04, 0.09, 0.85), 0.04, 3u);
        R v24 = R.opUnion(v21, v23);
        Frame f25 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p26 = f25.p - float3(2.23, 0.72, 0.65);
        R v27 = sdfBox<R>(p26, float3(0.03, 0.06, 0.15), 0.03, 4u);
        R v28 = f25.apply(v27);
        Frame f29 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p30 = f29.p - float3(-2.23, 0.75, 0.7);
        R v31 = sdfBox<R>(p30, float3(0.03, 0.05, 0.125), 0.03, 5u);
        R v32 = f29.apply(v31);
        Frame f33 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f34 = mirrorAcross(f33.p, float3(0.0, 0.0, 1.0));
        float3 p35 = f34.p - float3(1.4, 0.33, 0.78);
        Frame f36 = rotated(p35, float3(1.0, 0.0, 0.0), 90.0);
        R v37 = sdfTorus<R>(f36.p, 0.25, 0.08, 6u);
        R v38 = sdfCylinder<R>(f36.p, 0.22, 0.08, 0.02, 7u);
        float3 p39 = f36.p - float3(0.0, 0.08, 0.0);
        Frame f40 = repeatedPolar(p39, 5);
        float3 p41 = f40.p - float3(0.12, 0.0, 0.0);
        R v42 = sdfBox<R>(p41, float3(0.09, 0.01, 0.02), 0.01, 7u);
        R v43 = f40.apply(v42);
        R v44 = R.opUnion(v38, v43);
        R v45 = R.opUnion(v37, v44);
        R v46 = f36.apply(v45);
        R v47 = f34.apply(v46);
        R v48 = f33.apply(v47);
        R v49 = R.opUnion(v19, v24);
        R v50 = R.opUnion(v49, v28);
        R v51 = R.opUnion(v50, v32);
        R v52 = R.opUnion(v51, v48);
        return v52;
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
