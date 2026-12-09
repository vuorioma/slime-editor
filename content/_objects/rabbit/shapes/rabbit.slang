// Generated from rabbit.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fur" 2 "pink" 3 "eye" 4 "tail" (0 unused).
import sdf;

public struct SlimeRabbit : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.075));
        Aabb b1 = Aabb(min(b0.lo * float3(1.3, 1.0, 1.0), b0.hi * float3(1.3, 1.0, 1.0)), max(b0.lo * float3(1.3, 1.0, 1.0), b0.hi * float3(1.3, 1.0, 1.0)));
        Aabb b2 = b1.moved(float3(0.0, 0.08, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.045));
        Aabb b4 = Aabb(min(b3.lo * float3(1.3, 1.0, 0.6), b3.hi * float3(1.3, 1.0, 0.6)), max(b3.lo * float3(1.3, 1.0, 0.6), b3.hi * float3(1.3, 1.0, 0.6)));
        Aabb b5 = b4.moved(float3(-0.04, 0.05, 0.045));
        Aabb b6 = b5.mirrored(false, false, true);
        Aabb b7 = Aabb.around(float3(0.07, 0.06, 0.03), float3(0.1, 0.01, 0.035), 0.014);
        Aabb b8 = b7.mirrored(false, false, true);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.045));
        Aabb b10 = Aabb(min(b9.lo * float3(1.1, 1.0, 1.0), b9.hi * float3(1.1, 1.0, 1.0)), max(b9.lo * float3(1.1, 1.0, 1.0), b9.hi * float3(1.1, 1.0, 1.0)));
        Aabb b11 = b10.moved(float3(0.1, 0.15, 0.0));
        Aabb b12 = b2.join(b6);
        Aabb b13 = b12.join(b8);
        Aabb b14 = b13.join(b11);
        Aabb b15 = b14.grown(float3(0.025 * 0.25));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.03, max(0.065, 0.03), 0.03));
        Aabb b17 = Aabb(min(b16.lo * float3(0.6, 1.0, 0.3), b16.hi * float3(0.6, 1.0, 0.3)), max(b16.lo * float3(0.6, 1.0, 0.3), b16.hi * float3(0.6, 1.0, 0.3)));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), 10.0));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), -10.0));
        Aabb b20 = b19.moved(float3(0.085, 0.24, 0.02));
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b15.join(b21);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b24 = b23.moved(float3(0.148, 0.15, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.03, max(0.055, 0.03), 0.03));
        Aabb b26 = Aabb(min(b25.lo * float3(0.4, 0.8, 0.2), b25.hi * float3(0.4, 0.8, 0.2)), max(b25.lo * float3(0.4, 0.8, 0.2), b25.hi * float3(0.4, 0.8, 0.2)));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 10.0));
        Aabb b28 = b27.turned(rotationAbout(float3(1.0, 0.0, 0.0), -10.0));
        Aabb b29 = b28.moved(float3(0.09, 0.24, 0.03));
        Aabb b30 = b29.mirrored(false, false, true);
        Aabb b31 = b24.join(b30);
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.007));
        Aabb b33 = b32.moved(float3(0.125, 0.165, 0.03));
        Aabb b34 = b33.mirrored(false, false, true);
        Aabb b35 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b36 = b35.moved(float3(-0.1, 0.09, 0.0));
        Aabb b37 = b22.join(b31);
        Aabb b38 = b37.join(b34);
        Aabb b39 = b38.join(b36);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.08, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.3, 1.0, 1.0));
        R v2 = sdfSphere<R>(f1.p, 0.075, 1u);
        R v3 = f1.apply(v2);
        Frame f4 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p5 = f4.p - float3(-0.04, 0.05, 0.045);
        Frame f6 = scaledUneven(p5, float3(1.3, 1.0, 0.6));
        R v7 = sdfSphere<R>(f6.p, 0.045, 1u);
        R v8 = f6.apply(v7);
        R v9 = f4.apply(v8);
        Frame f10 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v11 = sdfCapsule<R>(f10.p, float3(0.07, 0.06, 0.03), float3(0.1, 0.01, 0.035), 0.014, 1u);
        R v12 = f10.apply(v11);
        float3 p13 = p - float3(0.1, 0.15, 0.0);
        Frame f14 = scaledUneven(p13, float3(1.1, 1.0, 1.0));
        R v15 = sdfSphere<R>(f14.p, 0.045, 1u);
        R v16 = f14.apply(v15);
        R v17 = R.opSmoothUnion(v3, v9, 0.025);
        R v18 = R.opSmoothUnion(v17, v12, 0.025);
        R v19 = R.opSmoothUnion(v18, v16, 0.025);
        Frame f20 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p21 = f20.p - float3(0.085, 0.24, 0.02);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), -10.0);
        Frame f23 = rotated(f22.p, float3(0.0, 0.0, 1.0), 10.0);
        Frame f24 = scaledUneven(f23.p, float3(0.6, 1.0, 0.3));
        R v25 = sdfCapsule<R>(f24.p, 0.03, max(0.065 - 0.03, 0.0), 1u);
        R v26 = f24.apply(v25);
        R v27 = f23.apply(v26);
        R v28 = f22.apply(v27);
        R v29 = f20.apply(v28);
        R v30 = R.opUnion(v19, v29);
        float3 p31 = p - float3(0.148, 0.15, 0.0);
        R v32 = sdfSphere<R>(p31, 0.008, 2u);
        Frame f33 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p34 = f33.p - float3(0.09, 0.24, 0.03);
        Frame f35 = rotated(p34, float3(1.0, 0.0, 0.0), -10.0);
        Frame f36 = rotated(f35.p, float3(0.0, 0.0, 1.0), 10.0);
        Frame f37 = scaledUneven(f36.p, float3(0.4, 0.8, 0.2));
        R v38 = sdfCapsule<R>(f37.p, 0.03, max(0.055 - 0.03, 0.0), 2u);
        R v39 = f37.apply(v38);
        R v40 = f36.apply(v39);
        R v41 = f35.apply(v40);
        R v42 = f33.apply(v41);
        R v43 = R.opUnion(v32, v42);
        Frame f44 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p45 = f44.p - float3(0.125, 0.165, 0.03);
        R v46 = sdfSphere<R>(p45, 0.007, 3u);
        R v47 = f44.apply(v46);
        float3 p48 = p - float3(-0.1, 0.09, 0.0);
        R v49 = sdfSphere<R>(p48, 0.022, 4u);
        R v50 = R.opUnion(v30, v43);
        R v51 = R.opUnion(v50, v47);
        R v52 = R.opUnion(v51, v49);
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
