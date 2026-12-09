// Generated from snare_drum.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "shell" 2 "head" 3 "chrome" 4 "wood" (0 unused).
import sdf;

public struct SlimeSnareDrum : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.17 + 0.003, 0.065, 0.17 + 0.003));
        Aabb b1 = b0.moved(float3(0.0, 0.08, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.168, 0.001, 0.168));
        Aabb b3 = b2.moved(float3(0.0, 0.146, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.168, 0.001, 0.168));
        Aabb b5 = b4.moved(float3(0.0, 0.014, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.175 + 0.006, 0.006, 0.175 + 0.006));
        Aabb b8 = b7.moved(float3(0.0, 0.15, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.175 + 0.006, 0.006, 0.175 + 0.006));
        Aabb b10 = b9.moved(float3(0.0, 0.01, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.003, 0.065, 0.003));
        Aabb b12 = b11.moved(float3(0.0, 0.08, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.006, 0.015, 0.008));
        Aabb b14 = b13.moved(float3(0.0, 0.08, 0.0));
        Aabb b15 = b12.join(b14);
        Aabb b16 = b15.moved(float3(0.181, 0.0, 0.0));
        Aabb b17 = b16.aroundY();
        Aabb b18 = b8.join(b10);
        Aabb b19 = b18.join(b17);
        Aabb b20 = Aabb.around(float3(-0.2, 0.158, 0.02), float3(0.2, 0.158, 0.02), 0.007);
        Aabb b21 = b20.turned(rotationAbout(float3(0.0, 1.0, 0.0), 15.0));
        Aabb b22 = Aabb.around(float3(-0.2, 0.165, -0.03), float3(0.2, 0.165, -0.03), 0.007);
        Aabb b23 = b22.turned(rotationAbout(float3(0.0, 1.0, 0.0), -20.0));
        Aabb b24 = b21.join(b23);
        Aabb b25 = b1.join(b6);
        Aabb b26 = b25.join(b19);
        Aabb b27 = b26.join(b24);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.08, 0.0);
        R v1 = sdfTube<R>(p0, 0.17, 0.003, 0.065, 1u);
        float3 p2 = p - float3(0.0, 0.146, 0.0);
        R v3 = sdfCylinder<R>(p2, 0.168, 0.001, 0.0, 2u);
        float3 p4 = p - float3(0.0, 0.014, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.168, 0.001, 0.0, 2u);
        R v6 = R.opUnion(v3, v5);
        float3 p7 = p - float3(0.0, 0.15, 0.0);
        R v8 = sdfTorus<R>(p7, 0.175, 0.006, 3u);
        float3 p9 = p - float3(0.0, 0.01, 0.0);
        R v10 = sdfTorus<R>(p9, 0.175, 0.006, 3u);
        Frame f11 = repeatedPolar(p, 10);
        float3 p12 = f11.p - float3(0.181, 0.0, 0.0);
        float3 p13 = p12 - float3(0.0, 0.08, 0.0);
        R v14 = sdfCylinder<R>(p13, 0.003, 0.065, 0.0, 3u);
        float3 p15 = p12 - float3(0.0, 0.08, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.006, 0.015, 0.008), 0.004, 3u);
        R v17 = R.opUnion(v14, v16);
        R v18 = f11.apply(v17);
        R v19 = R.opUnion(v8, v10);
        R v20 = R.opUnion(v19, v18);
        Frame f21 = rotated(p, float3(0.0, 1.0, 0.0), 15.0);
        R v22 = sdfCylinder<R>(f21.p, float3(-0.2, 0.158, 0.02), float3(0.2, 0.158, 0.02), 0.007, 0.003, 4u);
        R v23 = f21.apply(v22);
        Frame f24 = rotated(p, float3(0.0, 1.0, 0.0), -20.0);
        R v25 = sdfCylinder<R>(f24.p, float3(-0.2, 0.165, -0.03), float3(0.2, 0.165, -0.03), 0.007, 0.003, 4u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v23, v26);
        R v28 = R.opUnion(v1, v6);
        R v29 = R.opUnion(v28, v20);
        R v30 = R.opUnion(v29, v27);
        return v30;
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
