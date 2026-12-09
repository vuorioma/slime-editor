// Generated from seashell.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "band" 2 "shell" 3 "lip" (0 unused).
import sdf;

public struct SlimeSeashell : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.025 + 0.014, 0.05, 0.025 + 0.014));
        Aabb b1 = Aabb(float3(b0.lo.x * max(1.0, 0.1), b0.lo.y, b0.lo.z * max(1.0, 0.1)), float3(b0.hi.x * max(1.0, 0.1), b0.hi.y, b0.hi.z * max(1.0, 0.1)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b3 = b2.moved(float3(0.0, -0.045, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = b4.grown(float3(0.006 * 0.25));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.028 + 0.004, 0.004, 0.028 + 0.004));
        Aabb b7 = Aabb(min(b6.lo * float3(1.0, 1.0, 0.5), b6.hi * float3(1.0, 1.0, 0.5)), max(b6.lo * float3(1.0, 1.0, 0.5), b6.hi * float3(1.0, 1.0, 0.5)));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = b8.moved(float3(0.0, -0.05, 0.0));
        Aabb b10 = b5.join(b9);
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 0.0, 1.0), -100.0));
        Aabb b12 = b11.moved(float3(0.0, 0.035, 0.0));
        return b12;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.035, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -100.0);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.025 + 0.014, 0.05, 0.025 + 0.014));
        Frame f3 = tapered(f1.p, 1.0, 0.1, 0.05, no_diff(taperFactor(1.0, 0.1, 0.05, length(max(abs(b2.lo.xz), abs(b2.hi.xz))))));
        R v4 = sdfHelix<R>(f3.p, 0.025, 0.02, 0.05, 0.014, 2u);
        R v5 = f3.apply(v4);
        float3 p6 = f1.p - float3(0.0, -0.045, 0.0);
        R v7 = sdfSphere<R>(p6, 0.03, 2u);
        R v8 = R.opSmoothUnion(v5, v7, 0.006);
        float3 p9 = repeatCentered(f1.p, float3(0.0, 0.018, 0.0), float3(1.0, 5.0, 1.0));
        float v10 = sdfBox<float>(p9, float3(0.1, 0.002, 0.1), 0.0, 0u);
        R v11 = v10 < 0.0 ? v8.withSlot(1u) : v8;
        float3 p12 = f1.p - float3(0.0, -0.05, 0.0);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), 90.0);
        Frame f14 = scaledUneven(f13.p, float3(1.0, 1.0, 0.5));
        R v15 = sdfTorus<R>(f14.p, 0.028, 0.004, 3u);
        R v16 = f14.apply(v15);
        R v17 = f13.apply(v16);
        R v18 = R.opUnion(v11, v17);
        R v19 = f1.apply(v18);
        return v19;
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
