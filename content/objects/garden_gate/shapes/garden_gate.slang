// Generated from garden_gate.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "iron" (0 unused).
import sdf;

public struct SealGardenGate : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15, 0.7, 0.15));
        Aabb b1 = b0.moved(float3(0.8, 0.7, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.18, 0.03, 0.18));
        Aabb b3 = b2.moved(float3(0.8, 1.43, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.12));
        Aabb b5 = b4.moved(float3(0.8, 1.56, 0.0));
        Aabb b6 = b1.join(b3);
        Aabb b7 = b6.join(b5);
        Aabb b8 = b7.mirrored(true, false, false);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.02, 0.65, 0.02));
        Aabb b10 = b9.moved(float3(0.62, 0.7, 0.0));
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.62, 0.02, 0.02));
        Aabb b13 = b12.moved(float3(0.0, 0.1, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.62, 0.015, 0.015));
        Aabb b15 = b14.moved(float3(0.0, 0.5, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(float2(1.6 + 0.02), 0.0));
        Aabb b17 = Aabb(float3(b16.lo.xy, -0.02), float3(b16.hi.xy, 0.02));
        Aabb b18 = b17.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.62, 1.5, 0.5));
        Aabb b20 = overlap(b18, b19);
        Aabb b21 = b20.moved(float3(0.0, 0.15, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.009, 0.65, 0.009));
        Aabb b23 = b22.grown(float3(0.11, 0.0, 0.0) * (float3(11.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b24 = b23.moved(float3(0.0, 0.8, 0.0));
        Aabb b25 = Aabb.centered(float3(0.0), float3(max(0.02, 0.0), 0.04, max(0.02, 0.0)));
        Aabb b26 = b25.grown(float3(0.11, 0.0, 0.0) * (float3(11.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b27 = b26.moved(float3(0.0, 1.55, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.07 + 0.006, 0.006, 0.07 + 0.006));
        Aabb b29 = b28.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b30 = b29.grown(float3(0.22, 0.0, 0.0) * (float3(5.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b31 = b30.moved(float3(0.0, 0.3, 0.0));
        Aabb b32 = b11.join(b13);
        Aabb b33 = b32.join(b15);
        Aabb b34 = b33.join(b21);
        Aabb b35 = b34.join(b24);
        Aabb b36 = b35.join(b27);
        Aabb b37 = b36.join(b31);
        Aabb b38 = b8.join(b37);
        return b38;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.8, 0.7, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.15, 0.7, 0.15), 0.02, 1u);
        float3 p3 = f0.p - float3(0.8, 1.43, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.18, 0.03, 0.18), 0.01, 1u);
        float3 p5 = f0.p - float3(0.8, 1.56, 0.0);
        R v6 = sdfSphere<R>(p5, 0.12, 1u);
        R v7 = R.opUnion(v2, v4);
        R v8 = R.opUnion(v7, v6);
        R v9 = f0.apply(v8);
        Frame f10 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p11 = f10.p - float3(0.62, 0.7, 0.0);
        R v12 = sdfBox<R>(p11, float3(0.02, 0.65, 0.02), 0.0, 2u);
        R v13 = f10.apply(v12);
        float3 p14 = p - float3(0.0, 0.1, 0.0);
        R v15 = sdfBox<R>(p14, float3(0.62, 0.02, 0.02), 0.0, 2u);
        float3 p16 = p - float3(0.0, 0.5, 0.0);
        R v17 = sdfBox<R>(p16, float3(0.62, 0.015, 0.015), 0.0, 2u);
        float3 p18 = p - float3(0.0, 0.15, 0.0);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e20 = extruded(f19.p, 0.02);
        R v21 = sdfArc<R>(e20.p, 1.6, 46.0, 0.02, 2u);
        R v22 = e20.apply(v21);
        R v23 = f19.apply(v22);
        R v24 = sdfBox<R>(p18, float3(0.62, 1.5, 0.5), 0.0, 2u);
        R v25 = R.opIntersect(v23, v24);
        float3 p26 = p - float3(0.0, 0.8, 0.0);
        float3 p27 = repeatCentered(p26, float3(0.11, 0.0, 0.0), float3(11.0, 1.0, 1.0));
        R v28 = sdfBox<R>(p27, float3(0.009, 0.65, 0.009), 0.0, 2u);
        float3 p29 = p - float3(0.0, 1.55, 0.0);
        float3 p30 = repeatCentered(p29, float3(0.11, 0.0, 0.0), float3(11.0, 1.0, 1.0));
        R v31 = sdfCone<R>(p30, 0.04, 0.02, 0.0, 2u);
        float3 p32 = p - float3(0.0, 0.3, 0.0);
        float3 p33 = repeatCentered(p32, float3(0.22, 0.0, 0.0), float3(5.0, 1.0, 1.0));
        Frame f34 = rotated(p33, float3(1.0, 0.0, 0.0), 90.0);
        R v35 = sdfTorus<R>(f34.p, 0.07, 0.006, 2u);
        R v36 = f34.apply(v35);
        R v37 = R.opUnion(v13, v15);
        R v38 = R.opUnion(v37, v17);
        R v39 = R.opUnion(v38, v25);
        R v40 = R.opUnion(v39, v28);
        R v41 = R.opUnion(v40, v31);
        R v42 = R.opUnion(v41, v36);
        R v43 = R.opUnion(v9, v42);
        return v43;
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
