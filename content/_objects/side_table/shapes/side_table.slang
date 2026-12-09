// Generated from side_table.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "cover" 3 "pages" 4 "mug" (0 unused).
import sdf;

public struct SlimeSideTable : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.25, 0.0125, 0.25));
        Aabb b1 = b0.moved(float3(0.0, 0.54, 0.0));
        Aabb b2 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.04, 0.06), 0.0)), float3(float2(0.025, 0.2), 0.0)), float3(float2(0.04, 0.35), 0.0)), float3(float2(0.025, 0.48), 0.0)), float3(float2(0.05, 0.5), 0.0)), float3(float2(0.0, 0.5), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.04, 0.06), 0.0)), float3(float2(0.025, 0.2), 0.0)), float3(float2(0.04, 0.35), 0.0)), float3(float2(0.025, 0.48), 0.0)), float3(float2(0.05, 0.5), 0.0)), float3(float2(0.0, 0.5), 0.0)));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = b4.moved(float3(0.0, 0.04, 0.0));
        float3 c6 = float3(0.02, 0.08, 0.0);
        float3 c7 = float3(0.15, 0.08, 0.0);
        float3 c8 = float3(0.2, 0.01, 0.0);
        Aabb b9 = Aabb.around(c6, c8, 0.0).join(Aabb.around(c7, c7, 0.0));
        Aabb b10 = b9.grown(float3((0.02 * max(1.0, 0.75))));
        Aabb b11 = b10.aroundY();
        Aabb b12 = b1.join(b5);
        Aabb b13 = b12.join(b11);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.1, 0.015, 0.07));
        Aabb b15 = b14.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b16 = b15.moved(float3(-0.05, 0.567, 0.02));
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.096, 0.011, 0.065));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b19 = b18.moved(float3(-0.048, 0.567, 0.02));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.04, 0.045, 0.04));
        Aabb b21 = b20.moved(float3(0.13, 0.597, -0.03));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.022 + 0.005, 0.005, 0.022 + 0.005));
        Aabb b23 = b22.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b25 = b24.moved(float3(0.175, 0.6, -0.03));
        Aabb b26 = b21.join(b25);
        Aabb b27 = b13.join(b16);
        Aabb b28 = b27.join(b19);
        Aabb b29 = b28.join(b26);
        return b29;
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
        float3 q8 = f7.p;
        float3 c9 = float3(0.02, 0.08, 0.0);
        float3 c10 = float3(0.15, 0.08, 0.0);
        float3 c11 = float3(0.2, 0.01, 0.0);
        CurveHit h12 = CurveHit.start();
        h12 = no_diff(curveQuadratic(h12, q8, c9, c10, c11));
        R v13 = sdfWire<R>(q8, h12, 0.02, 0.02 * 0.75, 1u);
        R v14 = f7.apply(v13);
        R v15 = R.opUnion(v1, v6);
        R v16 = R.opUnion(v15, v14);
        float3 p17 = p - float3(-0.05, 0.567, 0.02);
        Frame f18 = rotated(p17, float3(0.0, 1.0, 0.0), 20.0);
        R v19 = sdfBox<R>(f18.p, float3(0.1, 0.015, 0.07), 0.003, 2u);
        R v20 = f18.apply(v19);
        float3 p21 = p - float3(-0.048, 0.567, 0.02);
        Frame f22 = rotated(p21, float3(0.0, 1.0, 0.0), 20.0);
        R v23 = sdfBox<R>(f22.p, float3(0.096, 0.011, 0.065), 0.0, 3u);
        R v24 = f22.apply(v23);
        float3 p25 = p - float3(0.13, 0.597, -0.03);
        R v26 = sdfCylinder<R>(p25, 0.04, 0.045, 0.005, 4u);
        float3 p27 = p - float3(0.13, 0.61, -0.03);
        R v28 = sdfCylinder<R>(p27, 0.034, 0.045, 0.0, 4u);
        R v29 = R.opSubtract(v26, v28);
        float3 p30 = p - float3(0.175, 0.6, -0.03);
        Frame f31 = rotated(p30, float3(0.0, 0.0, 1.0), 90.0);
        Frame f32 = rotated(f31.p, float3(1.0, 0.0, 0.0), 90.0);
        R v33 = sdfCappedTorus<R>(f32.p, 0.022, 0.005, 110.0, 4u);
        R v34 = f32.apply(v33);
        R v35 = f31.apply(v34);
        R v36 = R.opUnion(v29, v35);
        R v37 = R.opUnion(v16, v20);
        R v38 = R.opUnion(v37, v24);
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
