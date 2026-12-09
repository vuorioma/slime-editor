// Generated from upright_piano.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "case" 2 "ivory" 3 "ebony" 4 "brass" (0 unused).
import sdf;

public struct SlimeUprightPiano : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.75, 0.625, 0.2));
        Aabb b1 = b0.moved(float3(0.0, 0.625, -0.1));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.76, 0.015, 0.21));
        Aabb b3 = b2.moved(float3(0.0, 1.26, -0.1));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.75, 0.035, 0.125));
        Aabb b5 = b4.moved(float3(0.0, 0.69, 0.17));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.03, 0.33, 0.03));
        Aabb b7 = b6.moved(float3(0.72, 0.33, 0.25));
        Aabb b8 = b7.mirrored(true, false, false);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.35, 0.125, 0.01));
        Aabb b10 = b9.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b11 = b10.moved(float3(0.0, 0.95, 0.13));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.4, 0.125, 0.01));
        Aabb b13 = b12.moved(float3(0.0, 0.48, 0.2));
        Aabb b14 = b1.join(b3);
        Aabb b15 = b14.join(b5);
        Aabb b16 = b15.join(b8);
        Aabb b17 = b16.join(b11);
        Aabb b18 = b17.join(b13);
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.01175, 0.01, 0.075));
        Aabb b20 = b19.grown(float3(0.0255, 0.0, 0.0) * (float3(52.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b21 = b20.moved(float3(0.0, 0.735, 0.2));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.007, 0.01, 0.045));
        Aabb b23 = b22.moved(float3(-0.0765, 0.0, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.007, 0.01, 0.045));
        Aabb b25 = b24.moved(float3(-0.051, 0.0, 0.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.007, 0.01, 0.045));
        Aabb b27 = b26.moved(float3(0.0, 0.0, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.007, 0.01, 0.045));
        Aabb b29 = b28.moved(float3(0.0255, 0.0, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.007, 0.01, 0.045));
        Aabb b31 = b30.moved(float3(0.051, 0.0, 0.0));
        Aabb b32 = b23.join(b25);
        Aabb b33 = b32.join(b27);
        Aabb b34 = b33.join(b29);
        Aabb b35 = b34.join(b31);
        Aabb b36 = b35.grown(float3(0.1785, 0.0, 0.0) * (float3(7.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b37 = b36.moved(float3(0.0, 0.75, 0.17));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.015, 0.0075, 0.04));
        Aabb b39 = b38.grown(float3(0.07, 0.0, 0.0) * (float3(3.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b40 = b39.moved(float3(0.0, 0.06, 0.18));
        Aabb b41 = Aabb.centered(float3(0.0), float3(0.4, 0.025, 0.175));
        Aabb b42 = b41.moved(float3(0.0, 0.48, 0.65));
        Aabb b43 = Aabb.centered(float3(0.0), float3(0.025, 0.23, 0.025));
        Aabb b44 = b43.moved(float3(0.36, 0.23, 0.8));
        Aabb b45 = b44.mirrored(true, false, false);
        Aabb b46 = b45.mirrored(false, false, true);
        Aabb b47 = b42.join(b46);
        Aabb b48 = b18.join(b21);
        Aabb b49 = b48.join(b37);
        Aabb b50 = b49.join(b40);
        Aabb b51 = b50.join(b47);
        return b51;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.625, -0.1);
        R v1 = sdfBox<R>(p0, float3(0.75, 0.625, 0.2), 0.01, 1u);
        float3 p2 = p - float3(0.0, 1.26, -0.1);
        R v3 = sdfBox<R>(p2, float3(0.76, 0.015, 0.21), 0.008, 1u);
        float3 p4 = p - float3(0.0, 0.69, 0.17);
        R v5 = sdfBox<R>(p4, float3(0.75, 0.035, 0.125), 0.006, 1u);
        Frame f6 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p7 = f6.p - float3(0.72, 0.33, 0.25);
        R v8 = sdfBox<R>(p7, float3(0.03, 0.33, 0.03), 0.01, 1u);
        R v9 = f6.apply(v8);
        float3 p10 = p - float3(0.0, 0.95, 0.13);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), -12.0);
        R v12 = sdfBox<R>(f11.p, float3(0.35, 0.125, 0.01), 0.004, 1u);
        R v13 = f11.apply(v12);
        float3 p14 = p - float3(0.0, 0.48, 0.2);
        R v15 = sdfBox<R>(p14, float3(0.4, 0.125, 0.01), 0.0, 1u);
        R v16 = R.opUnion(v1, v3);
        R v17 = R.opUnion(v16, v5);
        R v18 = R.opUnion(v17, v9);
        R v19 = R.opUnion(v18, v13);
        R v20 = R.opUnion(v19, v15);
        float3 p21 = p - float3(0.0, 0.735, 0.2);
        float3 p22 = repeatCentered(p21, float3(0.0255, 0.0, 0.0), float3(52.0, 1.0, 1.0));
        R v23 = sdfBox<R>(p22, float3(0.01175, 0.01, 0.075), 0.002, 2u);
        float3 p24 = p - float3(0.0, 0.75, 0.17);
        float3 p25 = repeatCentered(p24, float3(0.1785, 0.0, 0.0), float3(7.0, 1.0, 1.0));
        float3 p26 = p25 - float3(-0.0765, 0.0, 0.0);
        R v27 = sdfBox<R>(p26, float3(0.007, 0.01, 0.045), 0.002, 3u);
        float3 p28 = p25 - float3(-0.051, 0.0, 0.0);
        R v29 = sdfBox<R>(p28, float3(0.007, 0.01, 0.045), 0.002, 3u);
        float3 p30 = p25 - float3(0.0, 0.0, 0.0);
        R v31 = sdfBox<R>(p30, float3(0.007, 0.01, 0.045), 0.002, 3u);
        float3 p32 = p25 - float3(0.0255, 0.0, 0.0);
        R v33 = sdfBox<R>(p32, float3(0.007, 0.01, 0.045), 0.002, 3u);
        float3 p34 = p25 - float3(0.051, 0.0, 0.0);
        R v35 = sdfBox<R>(p34, float3(0.007, 0.01, 0.045), 0.002, 3u);
        R v36 = R.opUnion(v27, v29);
        R v37 = R.opUnion(v36, v31);
        R v38 = R.opUnion(v37, v33);
        R v39 = R.opUnion(v38, v35);
        float3 p40 = p - float3(0.0, 0.06, 0.18);
        float3 p41 = repeatCentered(p40, float3(0.07, 0.0, 0.0), float3(3.0, 1.0, 1.0));
        R v42 = sdfBox<R>(p41, float3(0.015, 0.0075, 0.04), 0.005, 4u);
        float3 p43 = p - float3(0.0, 0.48, 0.65);
        R v44 = sdfBox<R>(p43, float3(0.4, 0.025, 0.175), 0.01, 1u);
        Frame f45 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f46 = mirrorAcross(f45.p, float3(0.0, 0.0, 1.0));
        float3 p47 = f46.p - float3(0.36, 0.23, 0.8);
        R v48 = sdfBox<R>(p47, float3(0.025, 0.23, 0.025), 0.006, 1u);
        R v49 = f46.apply(v48);
        R v50 = f45.apply(v49);
        R v51 = R.opUnion(v44, v50);
        R v52 = R.opUnion(v20, v23);
        R v53 = R.opUnion(v52, v39);
        R v54 = R.opUnion(v53, v42);
        R v55 = R.opUnion(v54, v51);
        return v55;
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
