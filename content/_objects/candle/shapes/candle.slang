// Generated from candle.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "wax" 3 "wick" 4 "flame" (0 unused).
import sdf;

public struct SlimeCandle : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(0.06, 0.012), 0.0)), float3(float2(0.054, 0.014), 0.0)), float3(float2(0.05, 0.006), 0.0)), float3(float2(0.016, 0.006), 0.0)), float3(float2(0.016, 0.03), 0.0)), float3(float2(0.0, 0.03), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(0.06, 0.012), 0.0)), float3(float2(0.054, 0.014), 0.0)), float3(float2(0.05, 0.006), 0.0)), float3(float2(0.016, 0.006), 0.0)), float3(float2(0.016, 0.03), 0.0)), float3(float2(0.0, 0.03), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.016 + 0.003, 0.003, 0.016 + 0.003));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b6 = b5.moved(float3(0.07, 0.01, 0.0));
        Aabb b7 = b2.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.012, 0.065, 0.012));
        Aabb b9 = b8.moved(float3(0.0, 0.09, 0.0));
        Aabb b10 = Aabb.around(float3(0.012, 0.15, 0.0), float3(0.0125, 0.12, 0.0), 0.003);
        Aabb b11 = Aabb.around(float3(-0.006, 0.15, 0.0105), float3(-0.0065, 0.105, 0.011), 0.0025);
        Aabb b12 = b9.join(b10);
        Aabb b13 = b12.join(b11);
        float3 c14 = float3(0.0, 0.152, 0.0);
        float3 c15 = float3(0.0, 0.16, 0.0);
        float3 c16 = float3(0.002, 0.166, 0.0);
        Aabb b17 = Aabb.around(c14, c16, 0.0).join(Aabb.around(c15, c15, 0.0));
        Aabb b18 = b17.grown(float3((8e-04 * max(1.0, 1.0))));
        Aabb b19 = Aabb(float3(-0.008, -0.008, 0.0), float3(0.008, 1.7320508 * (0.008 - 0.0015) + 0.0015, 0.0));
        float r20 = max(abs(b19.lo.x + 0.0), abs(b19.hi.x + 0.0));
        Aabb b21 = Aabb(float3(-r20, b19.lo.y, -r20), float3(r20, b19.hi.y, r20));
        Aabb b22 = b21.scaled(0.8);
        Aabb b23 = b22.moved(float3(0.002, 0.174, 0.0));
        Aabb b24 = b7.join(b13);
        Aabb b25 = b24.join(b18);
        Aabb b26 = b25.join(b23);
        return b26;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[8] = { float2(0.0, 0.0), float2(0.06, 0.0), float2(0.06, 0.012), float2(0.054, 0.014), float2(0.05, 0.006), float2(0.016, 0.006), float2(0.016, 0.03), float2(0.0, 0.03) };
        R v2 = sdfPolygon<R, 8>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.07, 0.01, 0.0);
        Frame f5 = rotated(p4, float3(0.0, 0.0, 1.0), 90.0);
        Frame f6 = rotated(f5.p, float3(1.0, 0.0, 0.0), 90.0);
        R v7 = sdfCappedTorus<R>(f6.p, 0.016, 0.003, 130.0, 1u);
        R v8 = f6.apply(v7);
        R v9 = f5.apply(v8);
        R v10 = R.opUnion(v3, v9);
        float3 p11 = p - float3(0.0, 0.09, 0.0);
        R v12 = sdfCylinder<R>(p11, 0.012, 0.065, 0.002, 2u);
        R v13 = sdfCapsule<R>(p, float3(0.012, 0.15, 0.0), float3(0.0125, 0.12, 0.0), 0.003, 2u);
        R v14 = sdfCapsule<R>(p, float3(-0.006, 0.15, 0.0105), float3(-0.0065, 0.105, 0.011), 0.0025, 2u);
        R v15 = R.opUnion(v12, v13);
        R v16 = R.opUnion(v15, v14);
        float3 q17 = p;
        float3 c18 = float3(0.0, 0.152, 0.0);
        float3 c19 = float3(0.0, 0.16, 0.0);
        float3 c20 = float3(0.002, 0.166, 0.0);
        CurveHit h21 = CurveHit.start();
        h21 = no_diff(curveQuadratic(h21, q17, c18, c19, c20));
        R v22 = sdfWire<R>(q17, h21, 8e-04, 8e-04 * 1.0, 3u);
        float3 p23 = p - float3(0.002, 0.174, 0.0);
        Frame f24 = scaled(p23, 0.8);
        Frame f25 = revolved(f24.p, 0.0);
        R v26 = sdfEgg<R>(f25.p, 0.008, 0.0015, 4u);
        R v27 = f25.apply(v26);
        R v28 = f24.apply(v27);
        R v29 = R.opUnion(v10, v16);
        R v30 = R.opUnion(v29, v22);
        R v31 = R.opUnion(v30, v28);
        return v31;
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
