// Generated from spellbook.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "leather" 2 "page" 3 "rune" 4 "brass" 5 "ribbon" (0 unused).
import sdf;

public struct SlimeSpellbook : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.105, 0.004, 0.15));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 2.0));
        Aabb b2 = b1.moved(float3(0.105, 0.004, 0.0));
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.095, 0.03, 0.14));
        Aabb b5 = Aabb.around(float3(0.0, 0.0, -0.2), float3(0.0, 0.0, 0.2), 0.28);
        Aabb b6 = b5.moved(float3(-0.12, -0.24, 0.0));
        Aabb b7 = overlap(b4, b6);
        Aabb b8 = b7.moved(float3(0.1, 0.012, 0.0));
        Aabb b9 = b8.mirrored(true, false, false);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.015, 0.001, 0.004));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 30.0));
        Aabb b12 = b11.grown(float3(0.05, 0.0, 0.06) * (float3(3.0, 1.0, 4.0) - 1.0) * 0.5);
        Aabb b13 = b12.moved(float3(0.1, 0.044, 0.0));
        Aabb b14 = b13.mirrored(true, false, false);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.0125, 0.006, 0.0125));
        Aabb b16 = b15.moved(float3(0.2, 0.008, 0.14));
        Aabb b17 = b16.mirrored(true, false, false);
        Aabb b18 = b17.mirrored(false, false, true);
        float3 c19 = float3(0.0, 0.04, -0.05);
        float3 c20 = float3(0.0, 0.03, 0.12);
        float3 c21 = float3(0.02, 0.006, 0.2);
        Aabb b22 = Aabb.around(c19, c20, 0.0).join(Aabb.around(c20, c21, 0.0));
        Aabb b23 = b22.grown(float3((0.004 * max(1.0, 1.0))));
        Aabb b24 = b3.join(b9);
        Aabb b25 = b24.join(b14);
        Aabb b26 = b25.join(b18);
        Aabb b27 = b26.join(b23);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.105, 0.004, 0.0);
        Frame f2 = rotated(p1, float3(0.0, 0.0, 1.0), 2.0);
        R v3 = sdfBox<R>(f2.p, float3(0.105, 0.004, 0.15), 0.003, 1u);
        R v4 = f2.apply(v3);
        R v5 = f0.apply(v4);
        Frame f6 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p7 = f6.p - float3(0.1, 0.012, 0.0);
        R v8 = sdfBox<R>(p7, float3(0.095, 0.03, 0.14), 0.004, 2u);
        float3 p9 = p7 - float3(-0.12, -0.24, 0.0);
        R v10 = sdfCylinder<R>(p9, float3(0.0, 0.0, -0.2), float3(0.0, 0.0, 0.2), 0.28, 0.0, 2u);
        R v11 = R.opIntersect(v8, v10);
        R v12 = f6.apply(v11);
        Frame f13 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p14 = f13.p - float3(0.1, 0.044, 0.0);
        float3 p15 = repeatCentered(p14, float3(0.05, 0.0, 0.06), float3(3.0, 1.0, 4.0));
        Frame f16 = rotated(p15, float3(0.0, 1.0, 0.0), 30.0);
        R v17 = sdfBox<R>(f16.p, float3(0.015, 0.001, 0.004), 0.0, 3u);
        R v18 = f16.apply(v17);
        R v19 = f13.apply(v18);
        Frame f20 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f21 = mirrorAcross(f20.p, float3(0.0, 0.0, 1.0));
        float3 p22 = f21.p - float3(0.2, 0.008, 0.14);
        R v23 = sdfBox<R>(p22, float3(0.0125, 0.006, 0.0125), 0.003, 4u);
        R v24 = f21.apply(v23);
        R v25 = f20.apply(v24);
        float3 q26 = p;
        float3 c27 = float3(0.0, 0.04, -0.05);
        float3 c28 = float3(0.0, 0.03, 0.12);
        float3 c29 = float3(0.02, 0.006, 0.2);
        CurveHit h30 = CurveHit.start();
        h30 = no_diff(curveLine(h30, q26, c27, c28));
        h30 = no_diff(curveLine(h30, q26, c28, c29));
        R v31 = sdfWire<R>(q26, h30, 0.004, 0.004 * 1.0, 5u);
        R v32 = R.opUnion(v5, v12);
        R v33 = R.opUnion(v32, v19);
        R v34 = R.opUnion(v33, v25);
        R v35 = R.opUnion(v34, v31);
        return v35;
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
