// Generated from coffee_maker.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "steel" 3 "glass" 4 "coffee" 5 "switch" (0 unused).
import sdf;

public struct SlimeCoffeeMaker : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.18, 0.055));
        Aabb b1 = b0.moved(float3(0.0, 0.18, -0.07));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.04, 0.1));
        Aabb b3 = b2.moved(float3(0.0, 0.32, 0.02));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.015, 0.11));
        Aabb b5 = b4.moved(float3(0.0, 0.015, 0.03));
        Aabb b6 = b1.join(b3);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.07, 0.005, 0.07));
        Aabb b9 = b8.moved(float3(0.0, 0.035, 0.05));
        Aabb b10 = Aabb(min(min(min(min(min(float3(float2(0.0, -0.07), 0.0), float3(float2(0.065, -0.07), 0.0)), float3(float2(0.072, -0.02), 0.0)), float3(float2(0.06, 0.04), 0.0)), float3(float2(0.045, 0.07), 0.0)), float3(float2(0.0, 0.07), 0.0)), max(max(max(max(max(float3(float2(0.0, -0.07), 0.0), float3(float2(0.065, -0.07), 0.0)), float3(float2(0.072, -0.02), 0.0)), float3(float2(0.06, 0.04), 0.0)), float3(float2(0.045, 0.07), 0.0)), float3(float2(0.0, 0.07), 0.0)));
        float r11 = max(abs(b10.lo.x + 0.0), abs(b10.hi.x + 0.0));
        Aabb b12 = Aabb(float3(-r11, b10.lo.y, -r11), float3(r11, b10.hi.y, r11));
        Aabb b13 = b12.moved(float3(0.0, 0.11, 0.05));
        Aabb b14 = Aabb(min(min(min(min(float3(float2(0.0, -0.035), 0.0), float3(float2(0.061, -0.035), 0.0)), float3(float2(0.0675, 0.0), 0.0)), float3(float2(0.066, 0.025), 0.0)), float3(float2(0.0, 0.025), 0.0)), max(max(max(max(float3(float2(0.0, -0.035), 0.0), float3(float2(0.061, -0.035), 0.0)), float3(float2(0.0675, 0.0), 0.0)), float3(float2(0.066, 0.025), 0.0)), float3(float2(0.0, 0.025), 0.0)));
        float r15 = max(abs(b14.lo.x + 0.0), abs(b14.hi.x + 0.0));
        Aabb b16 = Aabb(float3(-r15, b14.lo.y, -r15), float3(r15, b14.hi.y, r15));
        Aabb b17 = b16.moved(float3(0.0, 0.08, 0.05));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.035 + 0.006, 0.006, 0.035 + 0.006));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.12, 0.13));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.0125, 0.006, 0.002));
        Aabb b23 = b22.moved(float3(0.08, 0.015, 0.142));
        Aabb b24 = b7.join(b9);
        Aabb b25 = b24.join(b13);
        Aabb b26 = b25.join(b17);
        Aabb b27 = b26.join(b21);
        Aabb b28 = b27.join(b23);
        return b28;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.18, -0.07);
        R v1 = sdfBox<R>(p0, float3(0.11, 0.18, 0.055), 0.015, 1u);
        float3 p2 = p - float3(0.0, 0.32, 0.02);
        R v3 = sdfBox<R>(p2, float3(0.11, 0.04, 0.1), 0.015, 1u);
        float3 p4 = p - float3(0.0, 0.015, 0.03);
        R v5 = sdfBox<R>(p4, float3(0.11, 0.015, 0.11), 0.01, 1u);
        R v6 = R.opUnion(v1, v3);
        R v7 = R.opUnion(v6, v5);
        float3 p8 = p - float3(0.0, 0.035, 0.05);
        R v9 = sdfCylinder<R>(p8, 0.07, 0.005, 0.0, 2u);
        float3 p10 = p - float3(0.0, 0.11, 0.05);
        Frame f11 = revolved(p10, 0.0);
        float2 corners12[6] = { float2(0.0, -0.07), float2(0.065, -0.07), float2(0.072, -0.02), float2(0.06, 0.04), float2(0.045, 0.07), float2(0.0, 0.07) };
        R v13 = sdfPolygon<R, 6>(f11.p, corners12, 3u);
        R v14 = f11.apply(v13);
        float3 p15 = p - float3(0.0, 0.115, 0.05);
        Frame f16 = revolved(p15, 0.0);
        float2 corners17[6] = { float2(0.0, -0.065), float2(0.06, -0.065), float2(0.067, -0.02), float2(0.055, 0.04), float2(0.04, 0.075), float2(0.0, 0.075) };
        R v18 = sdfPolygon<R, 6>(f16.p, corners17, 3u);
        R v19 = f16.apply(v18);
        R v20 = R.opSubtract(v14, v19);
        float3 p21 = p - float3(0.0, 0.08, 0.05);
        Frame f22 = revolved(p21, 0.0);
        float2 corners23[5] = { float2(0.0, -0.035), float2(0.061, -0.035), float2(0.0675, 0.0), float2(0.066, 0.025), float2(0.0, 0.025) };
        R v24 = sdfPolygon<R, 5>(f22.p, corners23, 4u);
        R v25 = f22.apply(v24);
        float3 p26 = p - float3(0.0, 0.12, 0.13);
        Frame f27 = rotated(p26, float3(0.0, 0.0, 1.0), 90.0);
        Frame f28 = rotated(f27.p, float3(1.0, 0.0, 0.0), 90.0);
        R v29 = sdfCappedTorus<R>(f28.p, 0.035, 0.006, 90.0, 1u);
        R v30 = f28.apply(v29);
        R v31 = f27.apply(v30);
        float3 p32 = p - float3(0.08, 0.015, 0.142);
        R v33 = sdfBox<R>(p32, float3(0.0125, 0.006, 0.002), 0.002, 5u);
        R v34 = R.opUnion(v7, v9);
        R v35 = R.opUnion(v34, v20);
        R v36 = R.opUnion(v35, v25);
        R v37 = R.opUnion(v36, v31);
        R v38 = R.opUnion(v37, v33);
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
