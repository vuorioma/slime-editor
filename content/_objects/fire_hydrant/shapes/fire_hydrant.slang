// Generated from fire_hydrant.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "red" 2 "metal" (0 unused).
import sdf;

public struct SlimeFireHydrant : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.17, 0.0), 0.0)), float3(float2(0.17, 0.04), 0.0)), float3(float2(0.12, 0.05), 0.0)), float3(float2(0.11, 0.08), 0.0)), float3(float2(0.13, 0.1), 0.0)), float3(float2(0.13, 0.12), 0.0)), float3(float2(0.11, 0.13), 0.0)), float3(float2(0.11, 0.55), 0.0)), float3(float2(0.135, 0.57), 0.0)), float3(float2(0.135, 0.6), 0.0)), float3(float2(0.11, 0.62), 0.0)), float3(float2(0.08, 0.7), 0.0)), float3(float2(0.03, 0.74), 0.0)), float3(float2(0.0, 0.745), 0.0)), max(max(max(max(max(max(max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.17, 0.0), 0.0)), float3(float2(0.17, 0.04), 0.0)), float3(float2(0.12, 0.05), 0.0)), float3(float2(0.11, 0.08), 0.0)), float3(float2(0.13, 0.1), 0.0)), float3(float2(0.13, 0.12), 0.0)), float3(float2(0.11, 0.13), 0.0)), float3(float2(0.11, 0.55), 0.0)), float3(float2(0.135, 0.57), 0.0)), float3(float2(0.135, 0.6), 0.0)), float3(float2(0.11, 0.62), 0.0)), float3(float2(0.08, 0.7), 0.0)), float3(float2(0.03, 0.74), 0.0)), float3(float2(0.0, 0.745), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.around(float3(0.1, 0.42, 0.0), float3(0.17, 0.42, 0.0), 0.045);
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = Aabb.around(float3(0.0, 0.38, 0.08), float3(0.0, 0.38, 0.17), 0.065);
        Aabb b6 = b2.join(b4);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.centered(float3(0.0), float3(float2(0.03), 0.0));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.02), float3(b8.hi.xy, 0.02));
        Aabb b10 = b9.moved(float3(0.0, 0.765, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.05, 0.009, 0.05));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b13 = b12.moved(float3(0.178, 0.42, 0.0));
        Aabb b14 = b13.mirrored(true, false, false);
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.07, 0.01, 0.07));
        Aabb b16 = b15.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b17 = b16.moved(float3(0.0, 0.38, 0.178));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.01, 0.015, 0.01));
        Aabb b19 = b18.moved(float3(0.12, 0.0, 0.0));
        Aabb b20 = b19.aroundY();
        Aabb b21 = b20.moved(float3(0.0, 0.11, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.009, 0.015, 0.009));
        Aabb b23 = b22.moved(float3(0.123, 0.0, 0.0));
        Aabb b24 = b23.aroundY();
        Aabb b25 = b24.moved(float3(0.0, 0.585, 0.0));
        Aabb b26 = b10.join(b14);
        Aabb b27 = b26.join(b17);
        Aabb b28 = b27.join(b21);
        Aabb b29 = b28.join(b25);
        Aabb b30 = b7.join(b29);
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[15] = { float2(0.0, 0.0), float2(0.17, 0.0), float2(0.17, 0.04), float2(0.12, 0.05), float2(0.11, 0.08), float2(0.13, 0.1), float2(0.13, 0.12), float2(0.11, 0.13), float2(0.11, 0.55), float2(0.135, 0.57), float2(0.135, 0.6), float2(0.11, 0.62), float2(0.08, 0.7), float2(0.03, 0.74), float2(0.0, 0.745) };
        R v2 = sdfPolygon<R, 15>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        R v5 = sdfCylinder<R>(f4.p, float3(0.1, 0.42, 0.0), float3(0.17, 0.42, 0.0), 0.045, 0.008, 1u);
        R v6 = f4.apply(v5);
        R v7 = sdfCylinder<R>(p, float3(0.0, 0.38, 0.08), float3(0.0, 0.38, 0.17), 0.065, 0.01, 1u);
        R v8 = R.opUnion(v3, v6);
        R v9 = R.opUnion(v8, v7);
        float3 p10 = p - float3(0.0, 0.765, 0.0);
        Extrusion e11 = extruded(p10, 0.02);
        R v12 = sdfRegularPolygon<R>(e11.p, 0.03, uint(5), 2u);
        R v13 = e11.apply(v12);
        Frame f14 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p15 = f14.p - float3(0.178, 0.42, 0.0);
        Frame f16 = rotated(p15, float3(0.0, 0.0, 1.0), 90.0);
        R v17 = sdfCylinder<R>(f16.p, 0.05, 0.009, 0.004, 2u);
        R v18 = f16.apply(v17);
        R v19 = f14.apply(v18);
        float3 p20 = p - float3(0.0, 0.38, 0.178);
        Frame f21 = rotated(p20, float3(1.0, 0.0, 0.0), 90.0);
        R v22 = sdfCylinder<R>(f21.p, 0.07, 0.01, 0.004, 2u);
        R v23 = f21.apply(v22);
        float3 p24 = p - float3(0.0, 0.11, 0.0);
        Frame f25 = repeatedPolar(p24, 8);
        float3 p26 = f25.p - float3(0.12, 0.0, 0.0);
        R v27 = sdfCylinder<R>(p26, 0.01, 0.015, 0.0, 2u);
        R v28 = f25.apply(v27);
        float3 p29 = p - float3(0.0, 0.585, 0.0);
        Frame f30 = repeatedPolar(p29, 8);
        float3 p31 = f30.p - float3(0.123, 0.0, 0.0);
        R v32 = sdfCylinder<R>(p31, 0.009, 0.015, 0.0, 2u);
        R v33 = f30.apply(v32);
        R v34 = R.opUnion(v13, v19);
        R v35 = R.opUnion(v34, v23);
        R v36 = R.opUnion(v35, v28);
        R v37 = R.opUnion(v36, v33);
        R v38 = R.opUnion(v9, v37);
        return v38;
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
