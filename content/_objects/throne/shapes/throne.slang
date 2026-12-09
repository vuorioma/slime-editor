// Generated from throne.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "gold" 3 "velvet" 4 "gem" (0 unused).
import sdf;

public struct SlimeThrone : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.75, 0.06, 0.6));
        Aabb b1 = b0.moved(float3(0.0, 0.06, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.6, 0.05, 0.5));
        Aabb b3 = b2.moved(float3(0.0, 0.17, -0.05));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.4, 0.16, 0.35));
        Aabb b6 = b5.moved(float3(0.0, 0.38, -0.05));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.05, 0.2, 0.3));
        Aabb b8 = b7.moved(float3(0.42, 0.6, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b10 = b9.moved(float3(0.42, 0.82, 0.28));
        Aabb b11 = b8.join(b10);
        Aabb b12 = b11.mirrored(true, false, false);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.45, 0.65, 0.05));
        Aabb b14 = b13.moved(float3(0.0, 1.15, -0.36));
        Aabb b15 = Aabb.centered(float3(0.0), float3(float2(0.45), 0.0));
        Aabb b16 = Aabb(float3(b15.lo.xy, -0.05), float3(b15.hi.xy, 0.05));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.0, 1.86, -0.36));
        Aabb b19 = Aabb.centered(float3(0.0), float3(max(0.04, 0.0), 0.1, max(0.04, 0.0)));
        Aabb b20 = b19.moved(float3(0.46, 1.85, -0.36));
        Aabb b21 = b20.mirrored(true, false, false);
        Aabb b22 = b6.join(b12);
        Aabb b23 = b22.join(b14);
        Aabb b24 = b23.join(b18);
        Aabb b25 = b24.join(b21);
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.35, 0.04, 0.3));
        Aabb b27 = b26.moved(float3(0.0, 0.57, 0.0));
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.35, 0.45, 0.02));
        Aabb b29 = b28.moved(float3(0.0, 1.1, -0.3));
        Aabb b30 = b27.join(b29);
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b32 = b31.moved(float3(0.0, 1.72, -0.3));
        Aabb b33 = b4.join(b25);
        Aabb b34 = b33.join(b30);
        Aabb b35 = b34.join(b32);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.06, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.75, 0.06, 0.6), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.17, -0.05);
        R v3 = sdfBox<R>(p2, float3(0.6, 0.05, 0.5), 0.01, 1u);
        R v4 = R.opUnion(v1, v3);
        float3 p5 = p - float3(0.0, 0.38, -0.05);
        R v6 = sdfBox<R>(p5, float3(0.4, 0.16, 0.35), 0.02, 2u);
        Frame f7 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p8 = f7.p - float3(0.42, 0.6, 0.0);
        R v9 = sdfBox<R>(p8, float3(0.05, 0.2, 0.3), 0.02, 2u);
        float3 p10 = f7.p - float3(0.42, 0.82, 0.28);
        R v11 = sdfSphere<R>(p10, 0.06, 2u);
        R v12 = R.opUnion(v9, v11);
        R v13 = f7.apply(v12);
        float3 p14 = p - float3(0.0, 1.15, -0.36);
        R v15 = sdfBox<R>(p14, float3(0.45, 0.65, 0.05), 0.03, 2u);
        float3 p16 = p - float3(0.0, 1.86, -0.36);
        Frame f17 = rotated(p16, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e18 = extruded(f17.p, 0.05);
        R v19 = sdfPie<R>(e18.p, 0.45, 70.0, 2u);
        R v20 = e18.apply(v19);
        R v21 = f17.apply(v20);
        Frame f22 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p23 = f22.p - float3(0.46, 1.85, -0.36);
        R v24 = sdfCone<R>(p23, 0.1, 0.04, 0.0, 2u);
        R v25 = f22.apply(v24);
        R v26 = R.opUnion(v6, v13);
        R v27 = R.opUnion(v26, v15);
        R v28 = R.opUnion(v27, v21);
        R v29 = R.opUnion(v28, v25);
        float3 p30 = p - float3(0.0, 0.57, 0.0);
        R v31 = sdfBox<R>(p30, float3(0.35, 0.04, 0.3), 0.035, 3u);
        float3 p32 = p - float3(0.0, 1.1, -0.3);
        R v33 = sdfBox<R>(p32, float3(0.35, 0.45, 0.02), 0.02, 3u);
        R v34 = R.opUnion(v31, v33);
        float3 p35 = p - float3(0.0, 1.72, -0.3);
        R v36 = sdfOctahedron<R>(p35, 0.06, 4u);
        R v37 = R.opUnion(v4, v29);
        R v38 = R.opUnion(v37, v34);
        R v39 = R.opUnion(v38, v36);
        return v39;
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
