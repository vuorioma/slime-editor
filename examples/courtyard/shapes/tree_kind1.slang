// Generated from tree.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "bark" 2 "leaves" (0 unused).
import sdf;

public struct SealTree_kind1 : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(max(0.34, 0.2), 1.7, max(0.34, 0.2)));
        Aabb b1 = b0.moved(float3(0.0, 1.7, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(max(0.55, 0.3), 0.25, max(0.55, 0.3)));
        Aabb b3 = b2.moved(float3(0.0, 0.25, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(max(0.17, 0.07), 1.3, max(0.17, 0.07)));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 0.0, 1.0), -38.0));
        Aabb b6 = b5.moved(float3(0.8, 4.3, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(max(0.16, 0.07), 1.2, max(0.16, 0.07)));
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 34.0));
        Aabb b9 = b8.moved(float3(-0.67, 4.2, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(max(0.1, 0.04), 0.8, max(0.1, 0.04)));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), -50.0));
        Aabb b12 = b11.moved(float3(0.0, 2.91, -0.61));
        Aabb b13 = b1.join(b3);
        Aabb b14 = b13.join(b6);
        Aabb b15 = b14.join(b9);
        Aabb b16 = b15.join(b12);
        Aabb b17 = Aabb.centered(float3(0.0), float3(1.3));
        Aabb b18 = b17.moved(float3(1.9, 5.9, 0.2));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.9));
        Aabb b20 = b19.moved(float3(2.6, 5.4, -0.6));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.85));
        Aabb b22 = b21.moved(float3(1.3, 6.6, -0.3));
        Aabb b23 = b18.join(b20);
        Aabb b24 = b23.join(b22);
        Aabb b25 = b24.grown(float3(0.35 * 0.25));
        Aabb b26 = Aabb.centered(float3(0.0), float3(1.2));
        Aabb b27 = b26.moved(float3(-1.6, 5.8, 0.1));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.9));
        Aabb b29 = b28.moved(float3(-2.3, 5.3, 0.7));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.8));
        Aabb b31 = b30.moved(float3(-1.0, 6.5, 0.5));
        Aabb b32 = b27.join(b29);
        Aabb b33 = b32.join(b31);
        Aabb b34 = b33.grown(float3(0.35 * 0.25));
        Aabb b35 = b25.join(b34);
        Aabb b36 = Aabb.centered(float3(0.0), float3(0.8));
        Aabb b37 = b36.moved(float3(0.1, 3.8, -1.6));
        Aabb b38 = Aabb.centered(float3(0.0), float3(0.6));
        Aabb b39 = b38.moved(float3(0.5, 4.1, -2.1));
        Aabb b40 = b37.join(b39);
        Aabb b41 = b40.grown(float3(0.3 * 0.25));
        Aabb b42 = Aabb.centered(float3(0.0), float3(1.0));
        Aabb b43 = b42.moved(float3(0.2, 6.8, 0.0));
        Aabb b44 = b41.join(b43);
        Aabb b45 = b35.join(b44);
        Aabb b46 = Aabb.centered(float3(0.0), float3(0.8));
        Aabb b47 = b46.moved(float3(1.05, 0.15, 0.4));
        Aabb b48 = Aabb.centered(float3(0.0), float3(0.68));
        Aabb b49 = b48.moved(float3(-0.8, 0.1, -0.85));
        Aabb b50 = b47.join(b49);
        Aabb b51 = b50.grown(float3(0.25 * 0.25));
        Aabb b52 = b45.join(b51);
        Aabb b53 = b52.grown(float3(abs(0.08)));
        Aabb b54 = b16.join(b53);
        return b54;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 1.7, 0.0);
        R v1 = sdfCone<R>(p0, 1.7, 0.34, 0.2, 1u);
        float3 p2 = p - float3(0.0, 0.25, 0.0);
        R v3 = sdfCone<R>(p2, 0.25, 0.55, 0.3, 1u);
        float3 p4 = p - float3(0.8, 4.3, 0.0);
        Frame f5 = rotated(p4, float3(0.0, 0.0, 1.0), -38.0);
        R v6 = sdfCone<R>(f5.p, 1.3, 0.17, 0.07, 1u);
        R v7 = f5.apply(v6);
        float3 p8 = p - float3(-0.67, 4.2, 0.0);
        Frame f9 = rotated(p8, float3(0.0, 0.0, 1.0), 34.0);
        R v10 = sdfCone<R>(f9.p, 1.2, 0.16, 0.07, 1u);
        R v11 = f9.apply(v10);
        float3 p12 = p - float3(0.0, 2.91, -0.61);
        Frame f13 = rotated(p12, float3(1.0, 0.0, 0.0), -50.0);
        R v14 = sdfCone<R>(f13.p, 0.8, 0.1, 0.04, 1u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v1, v3);
        R v17 = R.opUnion(v16, v7);
        R v18 = R.opUnion(v17, v11);
        R v19 = R.opUnion(v18, v15);
        float3 p20 = p - float3(1.9, 5.9, 0.2);
        R v21 = sdfSphere<R>(p20, 1.3, 2u);
        float3 p22 = p - float3(2.6, 5.4, -0.6);
        R v23 = sdfSphere<R>(p22, 0.9, 2u);
        float3 p24 = p - float3(1.3, 6.6, -0.3);
        R v25 = sdfSphere<R>(p24, 0.85, 2u);
        R v26 = R.opSmoothUnion(v21, v23, 0.35);
        R v27 = R.opSmoothUnion(v26, v25, 0.35);
        float3 p28 = p - float3(-1.6, 5.8, 0.1);
        R v29 = sdfSphere<R>(p28, 1.2, 2u);
        float3 p30 = p - float3(-2.3, 5.3, 0.7);
        R v31 = sdfSphere<R>(p30, 0.9, 2u);
        float3 p32 = p - float3(-1.0, 6.5, 0.5);
        R v33 = sdfSphere<R>(p32, 0.8, 2u);
        R v34 = R.opSmoothUnion(v29, v31, 0.35);
        R v35 = R.opSmoothUnion(v34, v33, 0.35);
        R v36 = R.opUnion(v27, v35);
        float3 p37 = p - float3(0.1, 3.8, -1.6);
        R v38 = sdfSphere<R>(p37, 0.8, 2u);
        float3 p39 = p - float3(0.5, 4.1, -2.1);
        R v40 = sdfSphere<R>(p39, 0.6, 2u);
        R v41 = R.opSmoothUnion(v38, v40, 0.3);
        float3 p42 = p - float3(0.2, 6.8, 0.0);
        R v43 = sdfSphere<R>(p42, 1.0, 2u);
        R v44 = R.opUnion(v41, v43);
        R v45 = R.opUnion(v36, v44);
        float3 p46 = p - float3(1.05, 0.15, 0.4);
        R v47 = sdfSphere<R>(p46, 0.8, 2u);
        float3 p48 = p - float3(-0.8, 0.1, -0.85);
        R v49 = sdfSphere<R>(p48, 0.68, 2u);
        R v50 = R.opSmoothUnion(v47, v49, 0.25);
        R v51 = R.opUnion(v45, v50);
        R v52 = displaced(v51, p, 0.08, 6.0);
        R v53 = R.opUnion(v19, v52);
        return v53;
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
