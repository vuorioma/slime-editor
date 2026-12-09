// Generated from kick_scooter.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "deck" 2 "grip" 3 "wheel" 4 "steel" (0 unused).
import sdf;

public struct SlimeKickScooter : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.275, 0.015, 0.06));
        Aabb b1 = b0.moved(float3(-0.02, 0.1, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.5, 1.0), b2.hi * float3(1.0, 0.5, 1.0)), max(b2.lo * float3(1.0, 0.5, 1.0), b2.hi * float3(1.0, 0.5, 1.0)));
        Aabb b4 = b3.moved(float3(-0.35, 0.13, 0.0));
        Aabb b5 = b1.join(b4);
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.24, 0.0015, 0.05));
        Aabb b7 = b6.moved(float3(-0.02, 0.116, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.06, 0.015, 0.06));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b10 = b9.moved(float3(0.33, 0.06, 0.0));
        Aabb b11 = b10.mirrored(true, false, false);
        Aabb b12 = Aabb.around(float3(0.25, 0.1, 0.0), float3(0.33, 0.12, 0.0), length(float2(0.025, 0.015)));
        Aabb b13 = Aabb.around(float3(0.33, 0.06, 0.0), float3(0.3, 0.85, 0.0), 0.018);
        Aabb b14 = Aabb.around(float3(0.33, 0.06, 0.025), float3(0.33, 0.2, 0.025), length(float2(0.0075, 0.005)));
        Aabb b15 = b14.mirrored(false, false, true);
        Aabb b16 = Aabb.around(float3(0.3, 0.85, -0.22), float3(0.3, 0.85, 0.22), 0.014);
        Aabb b17 = b12.join(b13);
        Aabb b18 = b17.join(b15);
        Aabb b19 = b18.join(b16);
        Aabb b20 = Aabb.around(float3(0.3, 0.85, 0.12), float3(0.3, 0.85, 0.24), 0.02);
        Aabb b21 = b20.mirrored(false, false, true);
        Aabb b22 = b5.join(b7);
        Aabb b23 = b22.join(b11);
        Aabb b24 = b23.join(b19);
        Aabb b25 = b24.join(b21);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.02, 0.1, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.275, 0.015, 0.06), 0.012, 1u);
        float3 p2 = p - float3(-0.35, 0.13, 0.0);
        Frame f3 = scaledUneven(p2, float3(1.0, 0.5, 1.0));
        R v4 = sdfSphere<R>(f3.p, 0.06, 1u);
        R v5 = f3.apply(v4);
        R v6 = R.opUnion(v1, v5);
        float3 p7 = p - float3(-0.02, 0.116, 0.0);
        R v8 = sdfBox<R>(p7, float3(0.24, 0.0015, 0.05), 0.001, 2u);
        Frame f9 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p10 = f9.p - float3(0.33, 0.06, 0.0);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        R v12 = sdfCylinder<R>(f11.p, 0.06, 0.015, 0.012, 3u);
        R v13 = f11.apply(v12);
        R v14 = f9.apply(v13);
        R v15 = sdfBeam<R>(p, float3(0.25, 0.1, 0.0), float3(0.33, 0.12, 0.0), float2(0.025, 0.015), 0.0, 4u);
        R v16 = sdfCylinder<R>(p, float3(0.33, 0.06, 0.0), float3(0.3, 0.85, 0.0), 0.018, 0.004, 4u);
        Frame f17 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v18 = sdfBeam<R>(f17.p, float3(0.33, 0.06, 0.025), float3(0.33, 0.2, 0.025), float2(0.0075, 0.005), 0.0, 4u);
        R v19 = f17.apply(v18);
        R v20 = sdfCylinder<R>(p, float3(0.3, 0.85, -0.22), float3(0.3, 0.85, 0.22), 0.014, 0.0, 4u);
        R v21 = R.opUnion(v15, v16);
        R v22 = R.opUnion(v21, v19);
        R v23 = R.opUnion(v22, v20);
        Frame f24 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v25 = sdfCylinder<R>(f24.p, float3(0.3, 0.85, 0.12), float3(0.3, 0.85, 0.24), 0.02, 0.008, 2u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v6, v8);
        R v28 = R.opUnion(v27, v14);
        R v29 = R.opUnion(v28, v23);
        R v30 = R.opUnion(v29, v26);
        return v30;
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
