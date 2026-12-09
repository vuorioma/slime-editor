// Generated from spiral_notebook.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "cover" 2 "paper" 3 "wire" 4 "band" 5 "pencil" 6 "wood" 7 "eraser" (0 unused).
import sdf;

public struct SlimeSpiralNotebook : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.105, 0.001, 0.075));
        Aabb b1 = b0.moved(float3(0.0, 0.001, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.105, 0.001, 0.075));
        Aabb b3 = b2.moved(float3(0.0, 0.013, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.1025, 0.005, 0.072));
        Aabb b6 = b5.moved(float3(0.0, 0.007, 0.002));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.007 + 4e-04, 4e-04, 0.007 + 4e-04));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 0.0));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b10 = b9.grown(float3(0.008, 0.0, 0.0) * (float3(25.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b11 = b10.moved(float3(0.0, 0.007, -0.072));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.004, 6e-04, 0.075));
        Aabb b13 = b12.moved(float3(0.09, 0.014, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.00175 * 1.15470054, 0.075, 0.00175));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(max(0.0035, 0.0), 0.009, max(0.0035, 0.0)));
        Aabb b17 = b16.moved(float3(0.0, 0.075, 0.0));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.0035, 0.006, 0.0035));
        Aabb b20 = b19.moved(float3(0.0, 0.08, 0.0));
        Aabb b21 = b20.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b22 = b15.join(b18);
        Aabb b23 = b22.join(b21);
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 1.0, 0.0), 15.0));
        Aabb b25 = b24.moved(float3(0.0, 0.018, 0.02));
        Aabb b26 = b4.join(b6);
        Aabb b27 = b26.join(b11);
        Aabb b28 = b27.join(b13);
        Aabb b29 = b28.join(b25);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.001, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.105, 0.001, 0.075), 8e-04, 1u);
        float3 p2 = p - float3(0.0, 0.013, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.105, 0.001, 0.075), 8e-04, 1u);
        R v4 = R.opUnion(v1, v3);
        float3 p5 = p - float3(0.0, 0.007, 0.002);
        R v6 = sdfBox<R>(p5, float3(0.1025, 0.005, 0.072), 0.0, 2u);
        float3 p7 = p - float3(0.0, 0.007, -0.072);
        float3 p8 = repeatCentered(p7, float3(0.008, 0.0, 0.0), float3(25.0, 1.0, 1.0));
        Frame f9 = rotated(p8, float3(0.0, 0.0, 1.0), 90.0);
        Frame f10 = rotated(f9.p, float3(1.0, 0.0, 0.0), 0.0);
        R v11 = sdfTorus<R>(f10.p, 0.007, 4e-04, 3u);
        R v12 = f10.apply(v11);
        R v13 = f9.apply(v12);
        float3 p14 = p - float3(0.09, 0.014, 0.0);
        R v15 = sdfBox<R>(p14, float3(0.004, 6e-04, 0.075), 0.0, 4u);
        float3 p16 = p - float3(0.0, 0.018, 0.02);
        Frame f17 = rotated(p16, float3(0.0, 1.0, 0.0), 15.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), 90.0);
        R v19 = sdfHexPrism<R>(f18.p, 0.00175, 0.075, 5u);
        R v20 = f18.apply(v19);
        Frame f21 = rotated(f17.p, float3(0.0, 0.0, 1.0), -90.0);
        float3 p22 = f21.p - float3(0.0, 0.075, 0.0);
        R v23 = sdfCone<R>(p22, 0.009, 0.0035, 0.0, 6u);
        R v24 = f21.apply(v23);
        Frame f25 = rotated(f17.p, float3(0.0, 0.0, 1.0), 90.0);
        float3 p26 = f25.p - float3(0.0, 0.08, 0.0);
        R v27 = sdfCylinder<R>(p26, 0.0035, 0.006, 0.0, 7u);
        R v28 = f25.apply(v27);
        R v29 = R.opUnion(v20, v24);
        R v30 = R.opUnion(v29, v28);
        R v31 = f17.apply(v30);
        R v32 = R.opUnion(v4, v6);
        R v33 = R.opUnion(v32, v13);
        R v34 = R.opUnion(v33, v15);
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
