// Generated from door.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "frame" 2 "paint" 3 "brass" (0 unused).
import sdf;

public struct SlimeDoor : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.6, 1.15, 0.08));
        Aabb b1 = b0.moved(float3(0.0, 1.15, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.65, 0.04, 0.2));
        Aabb b3 = b2.moved(float3(0.0, 0.04, 0.12));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.49, 1.09, 0.025));
        Aabb b6 = b5.moved(float3(0.0, 1.1, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.14, 0.36, 0.01));
        Aabb b8 = b7.grown(float3(0.44, 0.92, 0.0) * (float3(2.0, 2.0, 1.0) - 1.0) * 0.5);
        Aabb b9 = b8.moved(float3(0.0, 1.1, 0.02));
        Aabb b10 = b6.join(b9);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b12 = b11.moved(float3(0.38, 1.05, 0.045));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.035, 0.005, 0.035));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.moved(float3(0.38, 1.05, 0.03));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.15, 0.02, 0.006));
        Aabb b17 = b16.moved(float3(0.0, 0.95, 0.03));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.05 + 0.006, 0.006, 0.05 + 0.006));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b20 = b19.moved(float3(0.0, 1.62, 0.03));
        Aabb b21 = b12.join(b15);
        Aabb b22 = b21.join(b17);
        Aabb b23 = b22.join(b20);
        Aabb b24 = b4.join(b10);
        Aabb b25 = b24.join(b23);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.15, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.6, 1.15, 0.08), 0.0, 1u);
        float3 p2 = p - float3(0.0, 1.1, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.5, 1.1, 0.15), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        float3 p5 = p - float3(0.0, 0.04, 0.12);
        R v6 = sdfBox<R>(p5, float3(0.65, 0.04, 0.2), 0.01, 1u);
        R v7 = R.opUnion(v4, v6);
        float3 p8 = p - float3(0.0, 1.1, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.49, 1.09, 0.025), 0.004, 2u);
        float3 p10 = p - float3(0.0, 1.1, 0.03);
        float3 p11 = repeatCentered(p10, float3(0.44, 0.92, 0.0), float3(2.0, 2.0, 1.0));
        R v12 = sdfBox<R>(p11, float3(0.17, 0.39, 0.01), 0.01, 2u);
        R v13 = R.opSubtract(v9, v12);
        float3 p14 = p - float3(0.0, 1.1, 0.02);
        float3 p15 = repeatCentered(p14, float3(0.44, 0.92, 0.0), float3(2.0, 2.0, 1.0));
        R v16 = sdfBox<R>(p15, float3(0.14, 0.36, 0.01), 0.01, 2u);
        R v17 = R.opUnion(v13, v16);
        float3 p18 = p - float3(0.38, 1.05, 0.045);
        R v19 = sdfSphere<R>(p18, 0.03, 3u);
        float3 p20 = p - float3(0.38, 1.05, 0.03);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), 90.0);
        R v22 = sdfCylinder<R>(f21.p, 0.035, 0.005, 0.0, 3u);
        R v23 = f21.apply(v22);
        float3 p24 = p - float3(0.0, 0.95, 0.03);
        R v25 = sdfBox<R>(p24, float3(0.15, 0.02, 0.006), 0.004, 3u);
        float3 p26 = p - float3(0.0, 1.62, 0.03);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfTorus<R>(f27.p, 0.05, 0.006, 3u);
        R v29 = f27.apply(v28);
        R v30 = R.opUnion(v19, v23);
        R v31 = R.opUnion(v30, v25);
        R v32 = R.opUnion(v31, v29);
        R v33 = R.opUnion(v7, v17);
        R v34 = R.opUnion(v33, v32);
        return v34;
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
