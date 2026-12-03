// Generated from side_table.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "cover" 3 "pages" 4 "mug" (0 unused).
import sdf;

public struct SealSideTable : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25, 0.0125, 0.25));
        Aabb b1 = b0.moved(float3(0.0, 0.54, 0.0));
        Aabb b2 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.04, 0.06), 0.0)), float3(float2(0.025, 0.2), 0.0)), float3(float2(0.04, 0.35), 0.0)), float3(float2(0.025, 0.48), 0.0)), float3(float2(0.05, 0.5), 0.0)), float3(float2(0.0, 0.5), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.04, 0.06), 0.0)), float3(float2(0.025, 0.2), 0.0)), float3(float2(0.04, 0.35), 0.0)), float3(float2(0.025, 0.48), 0.0)), float3(float2(0.05, 0.5), 0.0)), float3(float2(0.0, 0.5), 0.0)));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = b4.moved(float3(0.0, 0.04, 0.0));
        Aabb b6 = Aabb(min(min(float3(0.02, 0.08, 0.0), float3(0.15, 0.08, 0.0)), float3(0.2, 0.01, 0.0)), max(max(float3(0.02, 0.08, 0.0), float3(0.15, 0.08, 0.0)), float3(0.2, 0.01, 0.0))).grown(float3(max(0.02, 0.015)));
        Aabb b7 = b6.aroundY();
        Aabb b8 = b1.join(b5);
        Aabb b9 = b8.join(b7);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.1, 0.015, 0.07));
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b12 = b11.moved(float3(-0.05, 0.567, 0.02));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.096, 0.011, 0.065));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b15 = b14.moved(float3(-0.048, 0.567, 0.02));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.04, 0.045, 0.04));
        Aabb b17 = b16.moved(float3(0.13, 0.597, -0.03));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.022 + 0.005, 0.005, 0.022 + 0.005));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b21 = b20.moved(float3(0.175, 0.6, -0.03));
        Aabb b22 = b17.join(b21);
        Aabb b23 = b9.join(b12);
        Aabb b24 = b23.join(b15);
        Aabb b25 = b24.join(b22);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.54, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.25, 0.0125, 0.008, 1u);
        float3 p2 = p - float3(0.0, 0.04, 0.0);
        Frame f3 = revolved(p2, 0.0);
        float2 corners4[8] = { float2(0.0, 0.0), float2(0.05, 0.0), float2(0.04, 0.06), float2(0.025, 0.2), float2(0.04, 0.35), float2(0.025, 0.48), float2(0.05, 0.5), float2(0.0, 0.5) };
        R v5 = sdfPolygon<R, 8>(f3.p, corners4, 1u);
        R v6 = f3.apply(v5);
        Frame f7 = repeatedPolar(p, 3);
        R v8 = sdfCurve<R>(f7.p, float3(0.02, 0.08, 0.0), float3(0.15, 0.08, 0.0), float3(0.2, 0.01, 0.0), 0.02, 0.015, 1u);
        R v9 = f7.apply(v8);
        R v10 = R.opUnion(v1, v6);
        R v11 = R.opUnion(v10, v9);
        float3 p12 = p - float3(-0.05, 0.567, 0.02);
        Frame f13 = rotated(p12, float3(0.0, 1.0, 0.0), 20.0);
        R v14 = sdfBox<R>(f13.p, float3(0.1, 0.015, 0.07), 0.003, 2u);
        R v15 = f13.apply(v14);
        float3 p16 = p - float3(-0.048, 0.567, 0.02);
        Frame f17 = rotated(p16, float3(0.0, 1.0, 0.0), 20.0);
        R v18 = sdfBox<R>(f17.p, float3(0.096, 0.011, 0.065), 0.0, 3u);
        R v19 = f17.apply(v18);
        float3 p20 = p - float3(0.13, 0.597, -0.03);
        R v21 = sdfCylinder<R>(p20, 0.04, 0.045, 0.005, 4u);
        float3 p22 = p - float3(0.13, 0.61, -0.03);
        R v23 = sdfCylinder<R>(p22, 0.034, 0.045, 0.0, 4u);
        R v24 = R.opSubtract(v21, v23);
        float3 p25 = p - float3(0.175, 0.6, -0.03);
        Frame f26 = rotated(p25, float3(0.0, 0.0, 1.0), 90.0);
        Frame f27 = rotated(f26.p, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfCappedTorus<R>(f27.p, 0.022, 0.005, 110.0, 4u);
        R v29 = f27.apply(v28);
        R v30 = f26.apply(v29);
        R v31 = R.opUnion(v24, v30);
        R v32 = R.opUnion(v11, v15);
        R v33 = R.opUnion(v32, v19);
        R v34 = R.opUnion(v33, v31);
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
