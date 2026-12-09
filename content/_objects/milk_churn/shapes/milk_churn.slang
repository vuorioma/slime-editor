// Generated from milk_churn.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" (0 unused).
import sdf;

public struct SlimeMilkChurn : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.15, 0.0), 0.0)), float3(float2(0.16, 0.02), 0.0)), float3(float2(0.16, 0.38), 0.0)), float3(float2(0.15, 0.42), 0.0)), float3(float2(0.1, 0.52), 0.0)), float3(float2(0.09, 0.6), 0.0)), float3(float2(0.1, 0.62), 0.0)), float3(float2(0.0, 0.62), 0.0)), max(max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.15, 0.0), 0.0)), float3(float2(0.16, 0.02), 0.0)), float3(float2(0.16, 0.38), 0.0)), float3(float2(0.15, 0.42), 0.0)), float3(float2(0.1, 0.52), 0.0)), float3(float2(0.09, 0.6), 0.0)), float3(float2(0.1, 0.62), 0.0)), float3(float2(0.0, 0.62), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.158 + 0.008, 0.008, 0.158 + 0.008));
        Aabb b4 = b3.moved(float3(0.0, 0.02, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.162 + 0.006, 0.006, 0.162 + 0.006));
        Aabb b6 = b5.moved(float3(0.0, 0.25, 0.0));
        Aabb b7 = Aabb(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.11, 0.0), 0.0)), float3(float2(0.11, 0.02), 0.0)), float3(float2(0.07, 0.05), 0.0)), float3(float2(0.03, 0.06), 0.0)), float3(float2(0.0, 0.06), 0.0)), max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.11, 0.0), 0.0)), float3(float2(0.11, 0.02), 0.0)), float3(float2(0.07, 0.05), 0.0)), float3(float2(0.03, 0.06), 0.0)), float3(float2(0.0, 0.06), 0.0)));
        float r8 = max(abs(b7.lo.x + 0.0), abs(b7.hi.x + 0.0));
        Aabb b9 = Aabb(float3(-r8, b7.lo.y, -r8), float3(r8, b7.hi.y, r8));
        Aabb b10 = b9.moved(float3(0.0, 0.62, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.045 + 0.006, 0.006, 0.045 + 0.006));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), 25.0));
        Aabb b15 = b14.moved(float3(0.1, 0.52, 0.0));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = b2.join(b4);
        Aabb b18 = b17.join(b6);
        Aabb b19 = b18.join(b10);
        Aabb b20 = b19.join(b16);
        return b20;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[9] = { float2(0.0, 0.0), float2(0.15, 0.0), float2(0.16, 0.02), float2(0.16, 0.38), float2(0.15, 0.42), float2(0.1, 0.52), float2(0.09, 0.6), float2(0.1, 0.62), float2(0.0, 0.62) };
        R v2 = sdfPolygon<R, 9>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.6, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.08, 0.05, 0.0, 1u);
        R v6 = R.opSubtract(v3, v5);
        float3 p7 = p - float3(0.0, 0.02, 0.0);
        R v8 = sdfTorus<R>(p7, 0.158, 0.008, 1u);
        float3 p9 = p - float3(0.0, 0.25, 0.0);
        R v10 = sdfTorus<R>(p9, 0.162, 0.006, 1u);
        float3 p11 = p - float3(0.0, 0.62, 0.0);
        Frame f12 = revolved(p11, 0.0);
        float2 corners13[6] = { float2(0.0, 0.0), float2(0.11, 0.0), float2(0.11, 0.02), float2(0.07, 0.05), float2(0.03, 0.06), float2(0.0, 0.06) };
        R v14 = sdfPolygon<R, 6>(f12.p, corners13, 1u);
        R v15 = f12.apply(v14);
        Frame f16 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p17 = f16.p - float3(0.1, 0.52, 0.0);
        Frame f18 = rotated(p17, float3(0.0, 0.0, 1.0), 25.0);
        Frame f19 = rotated(f18.p, float3(1.0, 0.0, 0.0), 90.0);
        Frame f20 = rotated(f19.p, float3(0.0, 1.0, 0.0), 90.0);
        R v21 = sdfCappedTorus<R>(f20.p, 0.045, 0.006, 100.0, 1u);
        R v22 = f20.apply(v21);
        R v23 = f19.apply(v22);
        R v24 = f18.apply(v23);
        R v25 = f16.apply(v24);
        R v26 = R.opUnion(v6, v8);
        R v27 = R.opUnion(v26, v10);
        R v28 = R.opUnion(v27, v15);
        R v29 = R.opUnion(v28, v25);
        return v29;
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
