// Generated from hot_air_balloon.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wicker" 2 "leather" 3 "steel" 4 "flame" 5 "yellow" 6 "red" (0 unused).
import sdf;

public struct SlimeHotAirBalloon : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.65, 0.55, 0.65));
        Aabb b1 = b0.moved(float3(0.0, 0.55, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.5 + 0.06, 0.06, 0.5 + 0.06));
        Aabb b3 = Aabb(min(b2.lo * float3(1.3, 1.0, 1.3), b2.hi * float3(1.3, 1.0, 1.3)), max(b2.lo * float3(1.3, 1.0, 1.3), b2.hi * float3(1.3, 1.0, 1.3)));
        Aabb b4 = b3.moved(float3(0.0, 1.1, 0.0));
        Aabb b5 = Aabb.around(float3(0.6, 1.1, 0.6), float3(0.35, 2.7, 0.35), 0.02);
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = b6.mirrored(false, false, true);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.35, 0.15, 0.35));
        Aabb b9 = b8.moved(float3(0.0, 2.7, 0.0));
        Aabb b10 = Aabb.around(float3(0.4, 2.85, 0.0), float3(1.9, 5.1, 0.0), 0.012);
        Aabb b11 = b10.aroundY();
        Aabb b12 = b7.join(b9);
        Aabb b13 = b12.join(b11);
        Aabb b14 = Aabb(float3(-0.16, -0.16, 0.0), float3(0.16, 1.7320508 * (0.16 - 0.04) + 0.04, 0.0));
        float r15 = max(abs(b14.lo.x + 0.0), abs(b14.hi.x + 0.0));
        Aabb b16 = Aabb(float3(-r15, b14.lo.y, -r15), float3(r15, b14.hi.y, r15));
        Aabb b17 = Aabb(min(b16.lo * float3(1.0, 2.2, 1.0), b16.hi * float3(1.0, 2.2, 1.0)), max(b16.lo * float3(1.0, 2.2, 1.0), b16.hi * float3(1.0, 2.2, 1.0)));
        Aabb b18 = b17.moved(float3(0.0, 3.1, 0.0));
        Aabb b19 = Aabb(float3(-7.5, -7.5, 0.0), float3(7.5, 1.7320508 * (7.5 - 2.0) + 2.0, 0.0));
        float r20 = max(abs(b19.lo.x + 0.0), abs(b19.hi.x + 0.0));
        Aabb b21 = Aabb(float3(-r20, b19.lo.y, -r20), float3(r20, b19.hi.y, r20));
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b23 = b22.moved(float3(0.0, 10.0, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(max(1.9, 4.0), 1.0, max(1.9, 4.0)));
        Aabb b25 = b23.join(b24);
        Aabb b26 = b25.grown(float3(1.0 * 0.25));
        Aabb b27 = b26.moved(float3(0.0, 5.1, 0.0));
        Aabb b28 = b1.join(b4);
        Aabb b29 = b28.join(b13);
        Aabb b30 = b29.join(b18);
        Aabb b31 = b30.join(b27);
        return b31;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.55, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.65, 0.55, 0.65), 0.08, 1u);
        float3 p2 = p - float3(0.0, 1.1, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.3, 1.0, 1.3));
        R v4 = sdfTorus<R>(f3.p, 0.5, 0.06, 2u);
        R v5 = f3.apply(v4);
        Frame f6 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f7 = mirrorAcross(f6.p, float3(0.0, 0.0, 1.0));
        R v8 = sdfCylinder<R>(f7.p, float3(0.6, 1.1, 0.6), float3(0.35, 2.7, 0.35), 0.02, 0.0, 3u);
        R v9 = f7.apply(v8);
        R v10 = f6.apply(v9);
        float3 p11 = p - float3(0.0, 2.7, 0.0);
        R v12 = sdfCylinder<R>(p11, 0.35, 0.15, 0.05, 3u);
        Frame f13 = repeatedPolar(p, 8);
        R v14 = sdfCylinder<R>(f13.p, float3(0.4, 2.85, 0.0), float3(1.9, 5.1, 0.0), 0.012, 0.0, 3u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v10, v12);
        R v17 = R.opUnion(v16, v15);
        float3 p18 = p - float3(0.0, 3.1, 0.0);
        Frame f19 = scaledUneven(p18, float3(1.0, 2.2, 1.0));
        Frame f20 = revolved(f19.p, 0.0);
        R v21 = sdfEgg<R>(f20.p, 0.16, 0.04, 4u);
        R v22 = f20.apply(v21);
        R v23 = f19.apply(v22);
        float3 p24 = p - float3(0.0, 5.1, 0.0);
        float3 p25 = p24 - float3(0.0, 10.0, 0.0);
        Frame f26 = rotated(p25, float3(1.0, 0.0, 0.0), 180.0);
        Frame f27 = revolved(f26.p, 0.0);
        R v28 = sdfEgg<R>(f27.p, 7.5, 2.0, 6u);
        R v29 = f27.apply(v28);
        R v30 = f26.apply(v29);
        R v31 = sdfCone<R>(p24, 1.0, 1.9, 4.0, 6u);
        R v32 = R.opSmoothUnion(v30, v31, 1.0);
        Frame f33 = repeatedPolar(p, 12);
        Frame f34 = rotated(f33.p, float3(0.0, 1.0, 0.0), 15.0);
        float3 p35 = f34.p - float3(5.0, 13.0, 0.0);
        float v36 = sdfBox<float>(p35, float3(6.0, 10.0, 0.45), 0.0, 0u);
        float v37 = f34.apply(v36);
        float v38 = f33.apply(v37);
        R v39 = v38 < 0.0 ? v32.withSlot(5u) : v32;
        R v40 = R.opUnion(v1, v5);
        R v41 = R.opUnion(v40, v17);
        R v42 = R.opUnion(v41, v23);
        R v43 = R.opUnion(v42, v39);
        return v43;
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
