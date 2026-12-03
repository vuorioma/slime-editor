// Generated from music_stand.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "black" 2 "paper" 3 "ink" (0 unused).
import sdf;

public struct SealMusicStand : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.3, 0.0), float3(0.3, 0.0, 0.0), 0.006);
        Aabb b1 = b0.aroundY();
        Aabb b2 = Aabb.around(float3(0.0, 0.3, 0.0), float3(0.0, 1.05, 0.0), 0.01);
        Aabb b3 = Aabb.around(float3(0.0, 0.25, 0.0), float3(0.0, 0.6, 0.0), 0.014);
        Aabb b4 = Aabb.around(float3(-0.24, -0.12, 0.0), float3(0.24, -0.12, 0.0), 0.005);
        Aabb b5 = b4.join(Aabb.around(float3(0.24, -0.12, 0.0), float3(0.24, 0.12, 0.0), 0.005));
        Aabb b6 = b5.join(Aabb.around(float3(0.24, 0.12, 0.0), float3(-0.24, 0.12, 0.0), 0.005));
        Aabb b7 = b6.join(Aabb.around(float3(-0.24, 0.12, 0.0), float3(-0.24, -0.12, 0.0), 0.005));
        Aabb b8 = Aabb.around(float3(0.0, -0.12, 0.0), float3(0.0, 0.12, 0.0), 0.003);
        Aabb b9 = b8.grown(float3(0.06, 0.0, 0.0) * (float3(9.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.24, 0.004, 0.025));
        Aabb b11 = b10.moved(float3(0.0, -0.13, 0.025));
        Aabb b12 = b7.join(b9);
        Aabb b13 = b12.join(b11);
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b15 = b14.moved(float3(0.0, 1.12, 0.0));
        Aabb b16 = b1.join(b2);
        Aabb b17 = b16.join(b3);
        Aabb b18 = b17.join(b15);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.105, 0.14, 0.001));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), -4.0));
        Aabb b21 = b20.moved(float3(0.11, 0.0, 0.007));
        Aabb b22 = b21.mirrored(true, false, false);
        Aabb b23 = b22.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b24 = b23.moved(float3(0.0, 1.12, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.085, 0.006, 5e-04));
        Aabb b26 = b25.grown(float3(0.0, 0.045, 0.0) * (float3(1.0, 5.0, 1.0) - 1.0) * 0.5);
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 1.0, 0.0), -4.0));
        Aabb b28 = b27.moved(float3(0.11, 0.0, 0.0085));
        Aabb b29 = b28.mirrored(true, false, false);
        Aabb b30 = b29.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b31 = b30.moved(float3(0.0, 1.12, 0.0));
        Aabb b32 = b18.join(b24);
        Aabb b33 = b32.join(b31);
        return b33;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = repeatedPolar(p, 3);
        R v1 = sdfCapsule<R>(f0.p, float3(0.0, 0.3, 0.0), float3(0.3, 0.0, 0.0), 0.006, 1u);
        R v2 = f0.apply(v1);
        R v3 = sdfCylinder<R>(p, float3(0.0, 0.3, 0.0), float3(0.0, 1.05, 0.0), 0.01, 0.0, 1u);
        R v4 = sdfCylinder<R>(p, float3(0.0, 0.25, 0.0), float3(0.0, 0.6, 0.0), 0.014, 0.0, 1u);
        float3 p5 = p - float3(0.0, 1.12, 0.0);
        Frame f6 = rotated(p5, float3(1.0, 0.0, 0.0), -20.0);
        R v7 = sdfCapsule<R>(f6.p, float3(-0.24, -0.12, 0.0), float3(0.24, -0.12, 0.0), 0.005, 1u);
        R v8 = sdfCapsule<R>(f6.p, float3(0.24, -0.12, 0.0), float3(0.24, 0.12, 0.0), 0.005, 1u);
        R v9 = sdfCapsule<R>(f6.p, float3(0.24, 0.12, 0.0), float3(-0.24, 0.12, 0.0), 0.005, 1u);
        R v10 = sdfCapsule<R>(f6.p, float3(-0.24, 0.12, 0.0), float3(-0.24, -0.12, 0.0), 0.005, 1u);
        R v11 = R.opUnion(v7, v8);
        R v12 = R.opUnion(v11, v9);
        R v13 = R.opUnion(v12, v10);
        float3 p14 = repeatCentered(f6.p, float3(0.06, 0.0, 0.0), float3(9.0, 1.0, 1.0));
        R v15 = sdfCylinder<R>(p14, float3(0.0, -0.12, 0.0), float3(0.0, 0.12, 0.0), 0.003, 0.0, 1u);
        float3 p16 = f6.p - float3(0.0, -0.13, 0.025);
        R v17 = sdfBox<R>(p16, float3(0.24, 0.004, 0.025), 0.003, 1u);
        R v18 = R.opUnion(v13, v15);
        R v19 = R.opUnion(v18, v17);
        R v20 = f6.apply(v19);
        R v21 = R.opUnion(v2, v3);
        R v22 = R.opUnion(v21, v4);
        R v23 = R.opUnion(v22, v20);
        float3 p24 = p - float3(0.0, 1.12, 0.0);
        Frame f25 = rotated(p24, float3(1.0, 0.0, 0.0), -20.0);
        Frame f26 = mirrorAcross(f25.p, float3(1.0, 0.0, 0.0));
        float3 p27 = f26.p - float3(0.11, 0.0, 0.007);
        Frame f28 = rotated(p27, float3(0.0, 1.0, 0.0), -4.0);
        R v29 = sdfBox<R>(f28.p, float3(0.105, 0.14, 0.001), 0.0, 2u);
        R v30 = f28.apply(v29);
        R v31 = f26.apply(v30);
        R v32 = f25.apply(v31);
        float3 p33 = p - float3(0.0, 1.12, 0.0);
        Frame f34 = rotated(p33, float3(1.0, 0.0, 0.0), -20.0);
        Frame f35 = mirrorAcross(f34.p, float3(1.0, 0.0, 0.0));
        float3 p36 = f35.p - float3(0.11, 0.0, 0.0085);
        Frame f37 = rotated(p36, float3(0.0, 1.0, 0.0), -4.0);
        float3 p38 = repeatCentered(f37.p, float3(0.0, 0.045, 0.0), float3(1.0, 5.0, 1.0));
        R v39 = sdfBox<R>(p38, float3(0.085, 0.006, 5e-04), 0.0, 3u);
        R v40 = f37.apply(v39);
        R v41 = f35.apply(v40);
        R v42 = f34.apply(v41);
        R v43 = R.opUnion(v23, v32);
        R v44 = R.opUnion(v43, v42);
        return v44;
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
