// Generated from hair_dryer.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "plastic" 2 "grille" 3 "nozzle" 4 "switch" 5 "cord" (0 unused).
import sdf;

public struct SlimeHairDryer : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.045, 0.08, 0.045));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b3 = b2.moved(float3(-0.01, 0.0, 0.0));
        Aabb b4 = Aabb.around(float3(-0.01, -0.01, 0.02), float3(-0.02, -0.02, 0.15), 0.022);
        Aabb b5 = b3.join(b4);
        Aabb b6 = b5.grown(float3(0.02 * 0.25));
        Aabb b7 = b1.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.038, 0.002, 0.038));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b10 = b9.moved(float3(-0.081, 0.0, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(max(0.035, 0.03), 0.025, max(0.035, 0.03)));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 0.45, 1.0), b12.hi * float3(1.0, 0.45, 1.0)), max(b12.lo * float3(1.0, 0.45, 1.0), b12.hi * float3(1.0, 0.45, 1.0)));
        Aabb b14 = b13.moved(float3(0.1, 0.0, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.004, 0.006, 0.0075));
        Aabb b16 = b15.moved(float3(-0.005, 0.0, 0.09));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.004, 0.006, 0.005));
        Aabb b18 = b17.moved(float3(-0.008, -0.004, 0.12));
        Aabb b19 = b16.join(b18);
        Aabb b20 = b7.join(b10);
        Aabb b21 = b20.join(b14);
        Aabb b22 = b21.join(b19);
        Aabb b23 = b22.moved(float3(0.0, 0.045, 0.0));
        float3 c24 = float3(-0.02, 0.025, 0.195);
        float3 c25 = float3(-0.05, 0.004, 0.3);
        float3 c26 = float3(-0.2, 0.004, 0.32);
        Aabb b27 = Aabb.around(c24, c26, 0.0).join(Aabb.around(c25, c25, 0.0));
        Aabb b28 = b27.grown(float3((0.003 * max(1.0, 1.0))));
        Aabb b29 = b23.join(b28);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.045, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        R v2 = sdfCylinder<R>(f1.p, 0.045, 0.08, 0.02, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p0 - float3(-0.01, 0.0, 0.0);
        R v5 = sdfSphere<R>(p4, 0.035, 1u);
        R v6 = sdfCapsule<R>(p0, float3(-0.01, -0.01, 0.02), float3(-0.02, -0.02, 0.15), 0.022, 1u);
        R v7 = R.opSmoothUnion(v5, v6, 0.02);
        R v8 = R.opUnion(v3, v7);
        float3 p9 = p0 - float3(-0.081, 0.0, 0.0);
        Frame f10 = rotated(p9, float3(0.0, 0.0, 1.0), 90.0);
        R v11 = sdfCylinder<R>(f10.p, 0.038, 0.002, 0.0, 2u);
        R v12 = f10.apply(v11);
        float3 p13 = p0 - float3(0.1, 0.0, 0.0);
        Frame f14 = scaledUneven(p13, float3(1.0, 0.45, 1.0));
        Frame f15 = rotated(f14.p, float3(0.0, 0.0, 1.0), 90.0);
        R v16 = sdfCone<R>(f15.p, 0.025, 0.035, 0.03, 3u);
        R v17 = f15.apply(v16);
        R v18 = f14.apply(v17);
        float3 p19 = p0 - float3(-0.005, 0.0, 0.09);
        R v20 = sdfBox<R>(p19, float3(0.004, 0.006, 0.0075), 0.002, 4u);
        float3 p21 = p0 - float3(-0.008, -0.004, 0.12);
        R v22 = sdfBox<R>(p21, float3(0.004, 0.006, 0.005), 0.002, 4u);
        R v23 = R.opUnion(v20, v22);
        R v24 = R.opUnion(v8, v12);
        R v25 = R.opUnion(v24, v18);
        R v26 = R.opUnion(v25, v23);
        float3 q27 = p;
        float3 c28 = float3(-0.02, 0.025, 0.195);
        float3 c29 = float3(-0.05, 0.004, 0.3);
        float3 c30 = float3(-0.2, 0.004, 0.32);
        CurveHit h31 = CurveHit.start();
        h31 = no_diff(curveQuadratic(h31, q27, c28, c29, c30));
        R v32 = sdfWire<R>(q27, h31, 0.003, 0.003 * 1.0, 5u);
        R v33 = R.opUnion(v26, v32);
        return v33;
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
