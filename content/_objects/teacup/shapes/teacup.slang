// Generated from teacup.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "china" 2 "tea" 3 "gold" (0 unused).
import sdf;

public struct SlimeTeacup : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-(0.11 + 0.0015)), float3((0.11 + 0.0015), min(-0.1 + 0.0015, (0.11 + 0.0015)), (0.11 + 0.0015)));
        Aabb b1 = b0.moved(float3(0.0, 0.112, 0.0));
        Aabb b2 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.035, 0.0), 0.0)), float3(float2(0.025, 0.008), 0.0)), float3(float2(0.0, 0.008), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.035, 0.0), 0.0)), float3(float2(0.025, 0.008), 0.0)), float3(float2(0.0, 0.008), 0.0)));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.022, 0.0), 0.0)), float3(float2(0.02, 0.006), 0.0)), float3(float2(0.0, 0.006), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.022, 0.0), 0.0)), float3(float2(0.02, 0.006), 0.0)), float3(float2(0.0, 0.006), 0.0)));
        float r6 = max(abs(b5.lo.x + 0.0), abs(b5.hi.x + 0.0));
        Aabb b7 = Aabb(float3(-r6, b5.lo.y, -r6), float3(r6, b5.hi.y, r6));
        Aabb b8 = b7.moved(float3(0.0, 0.012, 0.0));
        Aabb b9 = Aabb(float3(-(0.052 + 0.0015)), float3((0.052 + 0.0015), min(0.0 + 0.0015, (0.052 + 0.0015)), (0.052 + 0.0015)));
        Aabb b10 = b9.moved(float3(0.0, 0.07, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.018 + 0.002, 0.002, 0.018 + 0.002));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b13 = b12.moved(float3(0.055, 0.045, 0.0));
        Aabb b14 = b1.join(b4);
        Aabb b15 = b14.join(b8);
        Aabb b16 = b15.join(b10);
        Aabb b17 = b16.join(b13);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.049, 0.001, 0.049));
        Aabb b19 = b18.moved(float3(0.0, 0.058, 0.0));
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.052 + 0.001, 0.001, 0.052 + 0.001));
        Aabb b21 = b20.moved(float3(0.0, 0.07, 0.0));
        Aabb b22 = b17.join(b19);
        Aabb b23 = b22.join(b21);
        return b23;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.112, 0.0);
        R v1 = sdfBowl<R>(p0, 0.11, -0.1, 0.0015, 1u);
        Frame f2 = revolved(p, 0.0);
        float2 corners3[4] = { float2(0.0, 0.0), float2(0.035, 0.0), float2(0.025, 0.008), float2(0.0, 0.008) };
        R v4 = sdfPolygon<R, 4>(f2.p, corners3, 1u);
        R v5 = f2.apply(v4);
        float3 p6 = p - float3(0.0, 0.012, 0.0);
        Frame f7 = revolved(p6, 0.0);
        float2 corners8[4] = { float2(0.0, 0.0), float2(0.022, 0.0), float2(0.02, 0.006), float2(0.0, 0.006) };
        R v9 = sdfPolygon<R, 4>(f7.p, corners8, 1u);
        R v10 = f7.apply(v9);
        float3 p11 = p - float3(0.0, 0.07, 0.0);
        R v12 = sdfBowl<R>(p11, 0.052, 0.0, 0.0015, 1u);
        float3 p13 = p - float3(0.055, 0.045, 0.0);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), 90.0);
        R v15 = sdfCappedTorus<R>(f14.p, 0.018, 0.002, 70.0, 1u);
        R v16 = f14.apply(v15);
        R v17 = R.opUnion(v1, v5);
        R v18 = R.opUnion(v17, v10);
        R v19 = R.opUnion(v18, v12);
        R v20 = R.opUnion(v19, v16);
        float3 p21 = p - float3(0.0, 0.058, 0.0);
        R v22 = sdfCylinder<R>(p21, 0.049, 0.001, 0.0, 2u);
        float3 p23 = p - float3(0.0, 0.07, 0.0);
        R v24 = sdfTorus<R>(p23, 0.052, 0.001, 3u);
        R v25 = R.opUnion(v20, v22);
        R v26 = R.opUnion(v25, v24);
        return v26;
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
