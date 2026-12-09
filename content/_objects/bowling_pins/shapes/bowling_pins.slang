// Generated from bowling_pins.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stripe" 2 "white" 3 "ball" (0 unused).
import sdf;

public struct SlimeBowlingPins : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)), max(max(max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(-0.08, 0.0, 0.0));
        Aabb b4 = Aabb(min(min(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)), max(max(max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)));
        float r5 = max(abs(b4.lo.x + 0.0), abs(b4.hi.x + 0.0));
        Aabb b6 = Aabb(float3(-r5, b4.lo.y, -r5), float3(r5, b4.hi.y, r5));
        Aabb b7 = b6.moved(float3(0.1, 0.0, -0.06));
        Aabb b8 = Aabb(min(min(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)), max(max(max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.026, 0.0), 0.0)), float3(float2(0.055, 0.06), 0.0)), float3(float2(0.06, 0.1), 0.0)), float3(float2(0.052, 0.16), 0.0)), float3(float2(0.025, 0.24), 0.0)), float3(float2(0.022, 0.28), 0.0)), float3(float2(0.03, 0.33), 0.0)), float3(float2(0.03, 0.35), 0.0)), float3(float2(0.02, 0.375), 0.0)), float3(float2(0.0, 0.38), 0.0)));
        float r9 = max(abs(b8.lo.x + 0.0), abs(b8.hi.x + 0.0));
        Aabb b10 = Aabb(float3(-r9, b8.lo.y, -r9), float3(r9, b8.hi.y, r9));
        Aabb b11 = b10.moved(float3(0.0, -0.19, 0.0));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b14 = b13.moved(float3(0.0, 0.06, 0.2));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.108));
        Aabb b16 = b15.moved(float3(0.35, 0.108, 0.15));
        Aabb b17 = b3.join(b7);
        Aabb b18 = b17.join(b14);
        Aabb b19 = b18.join(b16);
        return b19;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.08, 0.0, 0.0);
        Frame f1 = revolved(p0, 0.0);
        float2 corners2[11] = { float2(0.0, 0.0), float2(0.026, 0.0), float2(0.055, 0.06), float2(0.06, 0.1), float2(0.052, 0.16), float2(0.025, 0.24), float2(0.022, 0.28), float2(0.03, 0.33), float2(0.03, 0.35), float2(0.02, 0.375), float2(0.0, 0.38) };
        R v3 = sdfPolygon<R, 11>(f1.p, corners2, 2u);
        R v4 = f1.apply(v3);
        float3 p5 = p0 - float3(0.0, 0.245, 0.0);
        float3 p6 = repeatCentered(p5, float3(0.0, 0.022, 0.0), float3(1.0, 2.0, 1.0));
        float v7 = sdfBox<float>(p6, float3(0.1, 0.004, 0.1), 0.0, 0u);
        R v8 = v7 < 0.0 ? v4.withSlot(1u) : v4;
        float3 p9 = p - float3(0.1, 0.0, -0.06);
        Frame f10 = revolved(p9, 0.0);
        float2 corners11[11] = { float2(0.0, 0.0), float2(0.026, 0.0), float2(0.055, 0.06), float2(0.06, 0.1), float2(0.052, 0.16), float2(0.025, 0.24), float2(0.022, 0.28), float2(0.03, 0.33), float2(0.03, 0.35), float2(0.02, 0.375), float2(0.0, 0.38) };
        R v12 = sdfPolygon<R, 11>(f10.p, corners11, 2u);
        R v13 = f10.apply(v12);
        float3 p14 = p9 - float3(0.0, 0.245, 0.0);
        float3 p15 = repeatCentered(p14, float3(0.0, 0.022, 0.0), float3(1.0, 2.0, 1.0));
        float v16 = sdfBox<float>(p15, float3(0.1, 0.004, 0.1), 0.0, 0u);
        R v17 = v16 < 0.0 ? v13.withSlot(1u) : v13;
        float3 p18 = p - float3(0.0, 0.06, 0.2);
        Frame f19 = rotated(p18, float3(0.0, 1.0, 0.0), 20.0);
        Frame f20 = rotated(f19.p, float3(0.0, 0.0, 1.0), 90.0);
        float3 p21 = f20.p - float3(0.0, -0.19, 0.0);
        Frame f22 = revolved(p21, 0.0);
        float2 corners23[11] = { float2(0.0, 0.0), float2(0.026, 0.0), float2(0.055, 0.06), float2(0.06, 0.1), float2(0.052, 0.16), float2(0.025, 0.24), float2(0.022, 0.28), float2(0.03, 0.33), float2(0.03, 0.35), float2(0.02, 0.375), float2(0.0, 0.38) };
        R v24 = sdfPolygon<R, 11>(f22.p, corners23, 2u);
        R v25 = f22.apply(v24);
        float3 p26 = p21 - float3(0.0, 0.245, 0.0);
        float3 p27 = repeatCentered(p26, float3(0.0, 0.022, 0.0), float3(1.0, 2.0, 1.0));
        float v28 = sdfBox<float>(p27, float3(0.1, 0.004, 0.1), 0.0, 0u);
        R v29 = v28 < 0.0 ? v25.withSlot(1u) : v25;
        R v30 = f20.apply(v29);
        R v31 = f19.apply(v30);
        float3 p32 = p - float3(0.35, 0.108, 0.15);
        R v33 = sdfSphere<R>(p32, 0.108, 3u);
        float3 p34 = p32 - float3(0.0, 0.1, 0.0);
        Frame f35 = rotated(p34, float3(1.0, 0.0, 0.0), -20.0);
        R v36 = sdfCylinder<R>(f35.p, 0.011, 0.04, 0.0, 3u);
        R v37 = f35.apply(v36);
        float3 p38 = p32 - float3(0.03, 0.095, -0.03);
        R v39 = sdfCylinder<R>(p38, 0.01, 0.04, 0.0, 3u);
        float3 p40 = p32 - float3(-0.03, 0.095, -0.03);
        R v41 = sdfCylinder<R>(p40, 0.01, 0.04, 0.0, 3u);
        R v42 = R.opSubtract(v33, v37);
        R v43 = R.opSubtract(v42, v39);
        R v44 = R.opSubtract(v43, v41);
        R v45 = R.opUnion(v8, v17);
        R v46 = R.opUnion(v45, v31);
        R v47 = R.opUnion(v46, v44);
        return v47;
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
