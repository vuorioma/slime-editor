// Generated from desk_lamp.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paint" 2 "steel" 3 "bulb" (0 unused).
import sdf;

public struct SlimeDeskLamp : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.08, 0.012, 0.08));
        Aabb b1 = b0.moved(float3(0.0, 0.012, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, 0.02, 0.0), float3(-0.06, 0.26, 0.0), length(float2(0.008, 0.008)));
        Aabb b3 = Aabb.around(float3(-0.06, 0.26, 0.0), float3(0.17, 0.4, 0.0), length(float2(0.007, 0.007)));
        Aabb b4 = Aabb.centered(float3(0.0), float3(max(0.075, 0.03), 0.06, max(0.075, 0.03)));
        Aabb b5 = b4.moved(float3(0.0, -0.04, 0.0));
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 0.0, 1.0), -40.0));
        Aabb b7 = b6.moved(float3(0.2, 0.38, 0.0));
        Aabb b8 = b1.join(b2);
        Aabb b9 = b8.join(b3);
        Aabb b10 = b9.join(b7);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.015, 0.01, 0.015));
        Aabb b12 = b11.moved(float3(0.0, 0.03, 0.0));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.018, 0.02, 0.018));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.moved(float3(-0.06, 0.26, 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.007 + 0.001, 0.07, 0.007 + 0.001));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -14.0));
        Aabb b19 = b18.moved(float3(-0.03, 0.15, 0.022));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.025));
        Aabb b21 = b20.moved(float3(0.0, -0.07, 0.0));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 0.0, 1.0), -40.0));
        Aabb b23 = b22.moved(float3(0.2, 0.38, 0.0));
        Aabb b24 = b10.join(b16);
        Aabb b25 = b24.join(b19);
        Aabb b26 = b25.join(b23);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.012, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.08, 0.012, 0.006, 1u);
        R v2 = sdfBeam<R>(p, float3(0.0, 0.02, 0.0), float3(-0.06, 0.26, 0.0), float2(0.008, 0.008), 0.004, 1u);
        R v3 = sdfBeam<R>(p, float3(-0.06, 0.26, 0.0), float3(0.17, 0.4, 0.0), float2(0.007, 0.007), 0.004, 1u);
        float3 p4 = p - float3(0.2, 0.38, 0.0);
        Frame f5 = rotated(p4, float3(0.0, 0.0, 1.0), -40.0);
        float3 p6 = f5.p - float3(0.0, -0.04, 0.0);
        R v7 = sdfCone<R>(p6, 0.06, 0.075, 0.03, 1u);
        float3 p8 = f5.p - float3(0.0, -0.05, 0.0);
        R v9 = sdfCone<R>(p8, 0.06, 0.07, 0.024, 1u);
        R v10 = R.opSubtract(v7, v9);
        R v11 = f5.apply(v10);
        R v12 = R.opUnion(v1, v2);
        R v13 = R.opUnion(v12, v3);
        R v14 = R.opUnion(v13, v11);
        float3 p15 = p - float3(0.0, 0.03, 0.0);
        R v16 = sdfCylinder<R>(p15, 0.015, 0.01, 0.0, 2u);
        float3 p17 = p - float3(-0.06, 0.26, 0.0);
        Frame f18 = rotated(p17, float3(1.0, 0.0, 0.0), 90.0);
        R v19 = sdfCylinder<R>(f18.p, 0.018, 0.02, 0.0, 2u);
        R v20 = f18.apply(v19);
        R v21 = R.opUnion(v16, v20);
        float3 p22 = p - float3(-0.03, 0.15, 0.022);
        Frame f23 = rotated(p22, float3(0.0, 0.0, 1.0), -14.0);
        R v24 = sdfHelix<R>(f23.p, 0.007, 0.006, 0.07, 0.001, 2u);
        R v25 = f23.apply(v24);
        float3 p26 = p - float3(0.2, 0.38, 0.0);
        Frame f27 = rotated(p26, float3(0.0, 0.0, 1.0), -40.0);
        float3 p28 = f27.p - float3(0.0, -0.07, 0.0);
        R v29 = sdfSphere<R>(p28, 0.025, 3u);
        R v30 = f27.apply(v29);
        R v31 = R.opUnion(v14, v21);
        R v32 = R.opUnion(v31, v25);
        R v33 = R.opUnion(v32, v30);
        return v33;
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
