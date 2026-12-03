// Generated from umbrella.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "canopy" 2 "metal" 3 "handle" (0 unused).
import sdf;

public struct SealUmbrella : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.62 + 0.003)), float3((0.62 + 0.003), min(-0.4 + 0.003, (0.62 + 0.003)), (0.62 + 0.003)));
        Aabb b1 = b0.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b2 = b1.moved(float3(0.0, 0.38, 0.0));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.007, 0.4, 0.007));
        Aabb b4 = b3.moved(float3(0.0, 0.6, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(max(0.009, 0.002), 0.03, max(0.009, 0.002)));
        Aabb b6 = b5.moved(float3(0.0, 1.03, 0.0));
        Aabb b7 = Aabb(min(min(float3(0.02, 0.985, 0.0), float3(0.3, 0.97, 0.0)), float3(0.47, 0.79, 0.0)), max(max(float3(0.02, 0.985, 0.0), float3(0.3, 0.97, 0.0)), float3(0.47, 0.79, 0.0))).grown(float3(max(0.003, 0.003)));
        Aabb b8 = b7.aroundY();
        Aabb b9 = Aabb.around(float3(0.008, 0.65, 0.0), float3(0.28, 0.92, 0.0), 0.002);
        Aabb b10 = b9.aroundY();
        Aabb b11 = b4.join(b6);
        Aabb b12 = b11.join(b8);
        Aabb b13 = b12.join(b10);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.012, 0.0725, 0.012));
        Aabb b15 = b14.moved(float3(0.0, 0.1275, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.04 + 0.011, 0.011, 0.04 + 0.011));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.04, 0.055, 0.0));
        Aabb b19 = b15.join(b18);
        Aabb b20 = b2.join(b13);
        Aabb b21 = b20.join(b19);
        return b21;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.38, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 180.0);
        R v2 = sdfBowl<R>(f1.p, 0.62, -0.4, 0.003, 1u);
        R v3 = f1.apply(v2);
        Frame f4 = rotated(p, float3(0.0, 1.0, 0.0), 22.5);
        Frame f5 = repeatedPolar(f4.p, 8);
        float3 p6 = f5.p - float3(0.47, 0.78, 0.0);
        Frame f7 = scaledUneven(p6, float3(1.0, 0.5, 1.0));
        R v8 = sdfSphere<R>(f7.p, 0.1, 1u);
        R v9 = f7.apply(v8);
        R v10 = f5.apply(v9);
        R v11 = f4.apply(v10);
        R v12 = R.opSubtract(v3, v11);
        float3 p13 = p - float3(0.0, 0.6, 0.0);
        R v14 = sdfCylinder<R>(p13, 0.007, 0.4, 0.0, 2u);
        float3 p15 = p - float3(0.0, 1.03, 0.0);
        R v16 = sdfCone<R>(p15, 0.03, 0.009, 0.002, 2u);
        Frame f17 = repeatedPolar(p, 8);
        R v18 = sdfCurve<R>(f17.p, float3(0.02, 0.985, 0.0), float3(0.3, 0.97, 0.0), float3(0.47, 0.79, 0.0), 0.003, 0.003, 2u);
        R v19 = f17.apply(v18);
        Frame f20 = repeatedPolar(p, 8);
        R v21 = sdfCylinder<R>(f20.p, float3(0.008, 0.65, 0.0), float3(0.28, 0.92, 0.0), 0.002, 0.0, 2u);
        R v22 = f20.apply(v21);
        R v23 = R.opUnion(v14, v16);
        R v24 = R.opUnion(v23, v19);
        R v25 = R.opUnion(v24, v22);
        float3 p26 = p - float3(0.0, 0.1275, 0.0);
        R v27 = sdfCylinder<R>(p26, 0.012, 0.0725, 0.004, 3u);
        float3 p28 = p - float3(0.04, 0.055, 0.0);
        Frame f29 = rotated(p28, float3(1.0, 0.0, 0.0), 90.0);
        R v30 = sdfCappedTorus<R>(f29.p, 0.04, 0.011, 100.0, 3u);
        R v31 = f29.apply(v30);
        R v32 = R.opUnion(v27, v31);
        R v33 = R.opUnion(v12, v25);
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
