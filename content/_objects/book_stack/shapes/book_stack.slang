// Generated from book_stack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "red" 2 "pages" 3 "green" 4 "blue" 5 "brown" (0 unused).
import sdf;

public struct SlimeBookStack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.13, 0.024, 0.09));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.126, 0.021, 0.086));
        Aabb b2 = b0.join(b1);
        Aabb b3 = b2.moved(float3(0.0, 0.024, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.12, 0.019, 0.085));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.116, 0.016, 0.081));
        Aabb b6 = b4.join(b5);
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 1.0, 0.0), 8.0));
        Aabb b8 = b7.moved(float3(0.0, 0.067, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.11, 0.017, 0.075));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.106, 0.014, 0.071));
        Aabb b11 = b9.join(b10);
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), -5.0));
        Aabb b13 = b12.moved(float3(0.01, 0.103, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.1, 0.019, 0.07));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.096, 0.016, 0.066));
        Aabb b16 = b14.join(b15);
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 1.0, 0.0), 14.0));
        Aabb b18 = b17.moved(float3(0.0, 0.139, 0.0));
        Aabb b19 = b3.join(b8);
        Aabb b20 = b19.join(b13);
        Aabb b21 = b20.join(b18);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.024, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.13, 0.024, 0.09), 0.002, 1u);
        float3 p2 = p0 - float3(0.004, 0.0, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.13, 0.021, 0.095), 0.0, 1u);
        R v4 = R.opSubtract(v1, v3);
        R v5 = sdfBox<R>(p0, float3(0.126, 0.021, 0.086), 0.0, 2u);
        R v6 = R.opUnion(v4, v5);
        float3 p7 = p - float3(0.0, 0.067, 0.0);
        Frame f8 = rotated(p7, float3(0.0, 1.0, 0.0), 8.0);
        R v9 = sdfBox<R>(f8.p, float3(0.12, 0.019, 0.085), 0.002, 3u);
        float3 p10 = f8.p - float3(0.004, 0.0, 0.0);
        R v11 = sdfBox<R>(p10, float3(0.12, 0.016, 0.09), 0.0, 3u);
        R v12 = R.opSubtract(v9, v11);
        R v13 = sdfBox<R>(f8.p, float3(0.116, 0.016, 0.081), 0.0, 2u);
        R v14 = R.opUnion(v12, v13);
        R v15 = f8.apply(v14);
        float3 p16 = p - float3(0.01, 0.103, 0.0);
        Frame f17 = rotated(p16, float3(0.0, 1.0, 0.0), -5.0);
        R v18 = sdfBox<R>(f17.p, float3(0.11, 0.017, 0.075), 0.002, 4u);
        float3 p19 = f17.p - float3(0.004, 0.0, 0.0);
        R v20 = sdfBox<R>(p19, float3(0.11, 0.014, 0.08), 0.0, 4u);
        R v21 = R.opSubtract(v18, v20);
        R v22 = sdfBox<R>(f17.p, float3(0.106, 0.014, 0.071), 0.0, 2u);
        R v23 = R.opUnion(v21, v22);
        R v24 = f17.apply(v23);
        float3 p25 = p - float3(0.0, 0.139, 0.0);
        Frame f26 = rotated(p25, float3(0.0, 1.0, 0.0), 14.0);
        R v27 = sdfBox<R>(f26.p, float3(0.1, 0.019, 0.07), 0.002, 5u);
        float3 p28 = f26.p - float3(0.004, 0.0, 0.0);
        R v29 = sdfBox<R>(p28, float3(0.1, 0.016, 0.075), 0.0, 5u);
        R v30 = R.opSubtract(v27, v29);
        R v31 = sdfBox<R>(f26.p, float3(0.096, 0.016, 0.066), 0.0, 2u);
        R v32 = R.opUnion(v30, v31);
        R v33 = f26.apply(v32);
        R v34 = R.opUnion(v6, v15);
        R v35 = R.opUnion(v34, v24);
        R v36 = R.opUnion(v35, v33);
        return v36;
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
