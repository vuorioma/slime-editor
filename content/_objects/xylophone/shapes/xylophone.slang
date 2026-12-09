// Generated from xylophone.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "frame" 2 "red" 3 "orange" 4 "yellow" 5 "green" 6 "teal" 7 "blue" 8 "violet" (0 unused).
import sdf;

public struct SlimeXylophone : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(-0.23, 0.015, 0.08), float3(0.23, 0.015, 0.05), length(float2(0.0125, 0.015)));
        Aabb b1 = b0.mirrored(false, false, true);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.12));
        Aabb b3 = b2.moved(float3(-0.2, 0.04, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.1115));
        Aabb b5 = b4.moved(float3(-0.142, 0.04, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.103));
        Aabb b7 = b6.moved(float3(-0.084, 0.04, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.0945));
        Aabb b9 = b8.moved(float3(-0.026, 0.04, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.086));
        Aabb b11 = b10.moved(float3(0.032, 0.04, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.0775));
        Aabb b13 = b12.moved(float3(0.09, 0.04, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.069));
        Aabb b15 = b14.moved(float3(0.148, 0.04, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.0225, 0.006, 0.0605));
        Aabb b17 = b16.moved(float3(0.206, 0.04, 0.0));
        Aabb b18 = Aabb.around(float3(-0.15, 0.055, -0.02), float3(0.12, 0.05, -0.03), 0.005);
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b20 = Aabb.around(float3(-0.1, 0.055, 0.03), float3(0.18, 0.05, 0.05), 0.005);
        Aabb b21 = b20.turned(rotationAbout(float3(0.0, 1.0, 0.0), -10.0));
        Aabb b22 = b19.join(b21);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b24 = b23.moved(float3(-0.15, 0.058, -0.02));
        Aabb b25 = b24.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b27 = b26.moved(float3(-0.1, 0.058, 0.03));
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 1.0, 0.0), -10.0));
        Aabb b29 = b25.join(b28);
        Aabb b30 = b1.join(b3);
        Aabb b31 = b30.join(b5);
        Aabb b32 = b31.join(b7);
        Aabb b33 = b32.join(b9);
        Aabb b34 = b33.join(b11);
        Aabb b35 = b34.join(b13);
        Aabb b36 = b35.join(b15);
        Aabb b37 = b36.join(b17);
        Aabb b38 = b37.join(b22);
        Aabb b39 = b38.join(b29);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v1 = sdfBeam<R>(f0.p, float3(-0.23, 0.015, 0.08), float3(0.23, 0.015, 0.05), float2(0.0125, 0.015), 0.005, 1u);
        R v2 = f0.apply(v1);
        float3 p3 = p - float3(-0.2, 0.04, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.0225, 0.006, 0.12), 0.004, 2u);
        float3 p5 = p - float3(-0.142, 0.04, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.0225, 0.006, 0.1115), 0.004, 3u);
        float3 p7 = p - float3(-0.084, 0.04, 0.0);
        R v8 = sdfBox<R>(p7, float3(0.0225, 0.006, 0.103), 0.004, 4u);
        float3 p9 = p - float3(-0.026, 0.04, 0.0);
        R v10 = sdfBox<R>(p9, float3(0.0225, 0.006, 0.0945), 0.004, 5u);
        float3 p11 = p - float3(0.032, 0.04, 0.0);
        R v12 = sdfBox<R>(p11, float3(0.0225, 0.006, 0.086), 0.004, 6u);
        float3 p13 = p - float3(0.09, 0.04, 0.0);
        R v14 = sdfBox<R>(p13, float3(0.0225, 0.006, 0.0775), 0.004, 7u);
        float3 p15 = p - float3(0.148, 0.04, 0.0);
        R v16 = sdfBox<R>(p15, float3(0.0225, 0.006, 0.069), 0.004, 8u);
        float3 p17 = p - float3(0.206, 0.04, 0.0);
        R v18 = sdfBox<R>(p17, float3(0.0225, 0.006, 0.0605), 0.004, 2u);
        Frame f19 = rotated(p, float3(0.0, 1.0, 0.0), 20.0);
        R v20 = sdfCylinder<R>(f19.p, float3(-0.15, 0.055, -0.02), float3(0.12, 0.05, -0.03), 0.005, 0.0, 1u);
        R v21 = f19.apply(v20);
        Frame f22 = rotated(p, float3(0.0, 1.0, 0.0), -10.0);
        R v23 = sdfCylinder<R>(f22.p, float3(-0.1, 0.055, 0.03), float3(0.18, 0.05, 0.05), 0.005, 0.0, 1u);
        R v24 = f22.apply(v23);
        R v25 = R.opUnion(v21, v24);
        Frame f26 = rotated(p, float3(0.0, 1.0, 0.0), 20.0);
        float3 p27 = f26.p - float3(-0.15, 0.058, -0.02);
        R v28 = sdfSphere<R>(p27, 0.012, 2u);
        R v29 = f26.apply(v28);
        Frame f30 = rotated(p, float3(0.0, 1.0, 0.0), -10.0);
        float3 p31 = f30.p - float3(-0.1, 0.058, 0.03);
        R v32 = sdfSphere<R>(p31, 0.012, 2u);
        R v33 = f30.apply(v32);
        R v34 = R.opUnion(v29, v33);
        R v35 = R.opUnion(v2, v4);
        R v36 = R.opUnion(v35, v6);
        R v37 = R.opUnion(v36, v8);
        R v38 = R.opUnion(v37, v10);
        R v39 = R.opUnion(v38, v12);
        R v40 = R.opUnion(v39, v14);
        R v41 = R.opUnion(v40, v16);
        R v42 = R.opUnion(v41, v18);
        R v43 = R.opUnion(v42, v25);
        R v44 = R.opUnion(v43, v34);
        return v44;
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
