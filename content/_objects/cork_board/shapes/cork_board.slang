// Generated from cork_board.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wall" 2 "frame" 3 "cork" 4 "paper" 5 "yellow" 6 "photo" 7 "pin" (0 unused).
import sdf;

public struct SlimeCorkBoard : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.6, 0.9, 0.05));
        Aabb b1 = b0.moved(float3(0.0, 0.9, -0.05));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.45, 0.3, 0.01));
        Aabb b3 = b2.moved(float3(0.0, 1.3, 0.01));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.43, 0.28, 0.005));
        Aabb b5 = b4.moved(float3(0.0, 1.3, 0.005));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.075, 0.1, 5e-04));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 0.0, 1.0), 4.0));
        Aabb b8 = b7.moved(float3(-0.25, 1.42, 0.012));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.105, 0.075, 5e-04));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 0.0, 1.0), -3.0));
        Aabb b11 = b10.moved(float3(0.0, 1.2, 0.012));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.06, 0.06, 5e-04));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b14 = b13.moved(float3(0.28, 1.4, 0.012));
        Aabb b15 = b8.join(b11);
        Aabb b16 = b15.join(b14);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.05, 0.05, 5e-04));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), 8.0));
        Aabb b19 = b18.moved(float3(0.25, 1.18, 0.012));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.07, 0.05, 5e-04));
        Aabb b21 = b20.turned(rotationAbout(float3(0.0, 0.0, 1.0), -5.0));
        Aabb b22 = b21.moved(float3(-0.22, 1.15, 0.013));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b24 = b23.moved(float3(-0.25, 1.5, 0.02));
        Aabb b25 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b26 = b25.moved(float3(0.0, 1.26, 0.02));
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b28 = b27.moved(float3(0.28, 1.44, 0.02));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b30 = b29.moved(float3(0.25, 1.215, 0.02));
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b32 = b31.moved(float3(-0.22, 1.19, 0.02));
        Aabb b33 = b24.join(b26);
        Aabb b34 = b33.join(b28);
        Aabb b35 = b34.join(b30);
        Aabb b36 = b35.join(b32);
        Aabb b37 = b1.join(b3);
        Aabb b38 = b37.join(b5);
        Aabb b39 = b38.join(b16);
        Aabb b40 = b39.join(b19);
        Aabb b41 = b40.join(b22);
        Aabb b42 = b41.join(b36);
        return b42;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.9, -0.05);
        R v1 = sdfBox<R>(p0, float3(0.6, 0.9, 0.05), 0.0, 1u);
        float3 p2 = p - float3(0.0, 1.3, 0.01);
        R v3 = sdfBox<R>(p2, float3(0.45, 0.3, 0.01), 0.004, 2u);
        R v4 = sdfBox<R>(p2, float3(0.42, 0.27, 0.05), 0.0, 2u);
        R v5 = R.opSubtract(v3, v4);
        float3 p6 = p - float3(0.0, 1.3, 0.005);
        R v7 = sdfBox<R>(p6, float3(0.43, 0.28, 0.005), 0.0, 3u);
        float3 p8 = p - float3(-0.25, 1.42, 0.012);
        Frame f9 = rotated(p8, float3(0.0, 0.0, 1.0), 4.0);
        R v10 = sdfBox<R>(f9.p, float3(0.075, 0.1, 5e-04), 0.0, 4u);
        R v11 = f9.apply(v10);
        float3 p12 = p - float3(0.0, 1.2, 0.012);
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), -3.0);
        R v14 = sdfBox<R>(f13.p, float3(0.105, 0.075, 5e-04), 0.0, 4u);
        R v15 = f13.apply(v14);
        float3 p16 = p - float3(0.28, 1.4, 0.012);
        Frame f17 = rotated(p16, float3(0.0, 0.0, 1.0), -6.0);
        R v18 = sdfBox<R>(f17.p, float3(0.06, 0.06, 5e-04), 0.0, 4u);
        R v19 = f17.apply(v18);
        R v20 = R.opUnion(v11, v15);
        R v21 = R.opUnion(v20, v19);
        float3 p22 = p - float3(0.25, 1.18, 0.012);
        Frame f23 = rotated(p22, float3(0.0, 0.0, 1.0), 8.0);
        R v24 = sdfBox<R>(f23.p, float3(0.05, 0.05, 5e-04), 0.0, 5u);
        R v25 = f23.apply(v24);
        float3 p26 = p - float3(-0.22, 1.15, 0.013);
        Frame f27 = rotated(p26, float3(0.0, 0.0, 1.0), -5.0);
        R v28 = sdfBox<R>(f27.p, float3(0.07, 0.05, 5e-04), 0.0, 6u);
        R v29 = f27.apply(v28);
        float3 p30 = p - float3(-0.25, 1.5, 0.02);
        R v31 = sdfSphere<R>(p30, 0.008, 7u);
        float3 p32 = p - float3(0.0, 1.26, 0.02);
        R v33 = sdfSphere<R>(p32, 0.008, 7u);
        float3 p34 = p - float3(0.28, 1.44, 0.02);
        R v35 = sdfSphere<R>(p34, 0.008, 7u);
        float3 p36 = p - float3(0.25, 1.215, 0.02);
        R v37 = sdfSphere<R>(p36, 0.008, 7u);
        float3 p38 = p - float3(-0.22, 1.19, 0.02);
        R v39 = sdfSphere<R>(p38, 0.008, 7u);
        R v40 = R.opUnion(v31, v33);
        R v41 = R.opUnion(v40, v35);
        R v42 = R.opUnion(v41, v37);
        R v43 = R.opUnion(v42, v39);
        R v44 = R.opUnion(v1, v5);
        R v45 = R.opUnion(v44, v7);
        R v46 = R.opUnion(v45, v21);
        R v47 = R.opUnion(v46, v25);
        R v48 = R.opUnion(v47, v29);
        R v49 = R.opUnion(v48, v43);
        return v49;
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
