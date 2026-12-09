// Generated from cauldron.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "iron" 2 "brew" 3 "log" 4 "fire" (0 unused).
import sdf;

public struct SlimeCauldron : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.28 + 0.0125)), float3((0.28 + 0.0125), min(0.15 + 0.0125, (0.28 + 0.0125)), (0.28 + 0.0125)));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.235 + 0.0175, 0.0175, 0.235 + 0.0175));
        Aabb b2 = b1.moved(float3(0.0, 0.15, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.04 + 0.006, 0.006, 0.04 + 0.006));
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b5 = b4.moved(float3(0.26, 0.08, 0.0));
        Aabb b6 = b5.mirrored(true, false, false);
        Aabb b7 = b0.join(b2);
        Aabb b8 = b7.join(b6);
        Aabb b9 = b8.moved(float3(0.0, 0.3, 0.0));
        Aabb b10 = Aabb.around(float3(0.18, 0.12, 0.0), float3(0.22, 0.0, 0.0), 0.025);
        Aabb b11 = b10.aroundY();
        Aabb b12 = b9.join(b11);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.225, 0.005, 0.225));
        Aabb b14 = b13.moved(float3(0.0, 0.4, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.018));
        Aabb b16 = b15.aroundY().grown(float3(0.025, 0.0, 0.025) + float3(0.1, 0.0, 0.1) * (float3(4.0, 1.0, 4.0) - 1.0) * 0.5);
        Aabb b17 = b16.moved(float3(0.0, 0.41, 0.0));
        Aabb b18 = b14.join(b17);
        Aabb b19 = Aabb.around(float3(-0.18, 0.03, 0.0), float3(0.18, 0.03, 0.0), 0.03);
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b21 = Aabb.around(float3(-0.18, 0.03, 0.0), float3(0.18, 0.03, 0.0), 0.03);
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), -40.0));
        Aabb b23 = b20.join(b22);
        Aabb b24 = Aabb(float3(-0.07, -0.07, 0.0), float3(0.07, 1.7320508 * (0.07 - 0.015) + 0.015, 0.0));
        float r25 = max(abs(b24.lo.x + 0.0), abs(b24.hi.x + 0.0));
        Aabb b26 = Aabb(float3(-r25, b24.lo.y, -r25), float3(r25, b24.hi.y, r25));
        Aabb b27 = Aabb(min(b26.lo * float3(1.0, 1.6, 1.0), b26.hi * float3(1.0, 1.6, 1.0)), max(b26.lo * float3(1.0, 1.6, 1.0), b26.hi * float3(1.0, 1.6, 1.0)));
        Aabb b28 = b27.moved(float3(0.0, 0.06, 0.0));
        Aabb b29 = b12.join(b18);
        Aabb b30 = b29.join(b23);
        Aabb b31 = b30.join(b28);
        return b31;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.3, 0.0);
        R v1 = sdfBowl<R>(p0, 0.28, 0.15, 0.0125, 1u);
        float3 p2 = p0 - float3(0.0, 0.15, 0.0);
        R v3 = sdfTorus<R>(p2, 0.235, 0.0175, 1u);
        Frame f4 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.26, 0.08, 0.0);
        Frame f6 = rotated(p5, float3(0.0, 0.0, 1.0), 90.0);
        R v7 = sdfTorus<R>(f6.p, 0.04, 0.006, 1u);
        R v8 = f6.apply(v7);
        R v9 = f4.apply(v8);
        R v10 = R.opUnion(v1, v3);
        R v11 = R.opUnion(v10, v9);
        Frame f12 = repeatedPolar(p, 3);
        R v13 = sdfCylinder<R>(f12.p, float3(0.18, 0.12, 0.0), float3(0.22, 0.0, 0.0), 0.025, 0.01, 1u);
        R v14 = f12.apply(v13);
        R v15 = R.opUnion(v11, v14);
        float3 p16 = p - float3(0.0, 0.4, 0.0);
        R v17 = sdfCylinder<R>(p16, 0.225, 0.005, 0.0, 2u);
        float3 p18 = p - float3(0.0, 0.41, 0.0);
        Frame f19 = scattered(p18, float3(0.1, 0.0, 0.1), float3(4.0, 1.0, 4.0), float3(0.025, 0.0, 0.025), 0.0, 0.0);
        R v20 = sdfSphere<R>(f19.p, 0.018, 2u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v17, v21);
        Frame f23 = rotated(p, float3(0.0, 1.0, 0.0), 30.0);
        R v24 = sdfCylinder<R>(f23.p, float3(-0.18, 0.03, 0.0), float3(0.18, 0.03, 0.0), 0.03, 0.01, 3u);
        R v25 = f23.apply(v24);
        Frame f26 = rotated(p, float3(0.0, 1.0, 0.0), -40.0);
        R v27 = sdfCylinder<R>(f26.p, float3(-0.18, 0.03, 0.0), float3(0.18, 0.03, 0.0), 0.03, 0.01, 3u);
        R v28 = f26.apply(v27);
        R v29 = R.opUnion(v25, v28);
        float3 p30 = p - float3(0.0, 0.06, 0.0);
        Frame f31 = scaledUneven(p30, float3(1.0, 1.6, 1.0));
        Frame f32 = revolved(f31.p, 0.0);
        R v33 = sdfEgg<R>(f32.p, 0.07, 0.015, 4u);
        R v34 = f32.apply(v33);
        R v35 = f31.apply(v34);
        R v36 = R.opUnion(v15, v22);
        R v37 = R.opUnion(v36, v29);
        R v38 = R.opUnion(v37, v35);
        return v38;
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
