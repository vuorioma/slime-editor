// Generated from hurricane_lantern.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "red" 2 "metal" 3 "glass" 4 "flame" (0 unused).
import sdf;

public struct SlimeHurricaneLantern : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.075, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.07, 0.045), 0.0)), float3(float2(0.04, 0.055), 0.0)), float3(float2(0.0, 0.055), 0.0)), max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.075, 0.0), 0.0)), float3(float2(0.08, 0.02), 0.0)), float3(float2(0.07, 0.045), 0.0)), float3(float2(0.04, 0.055), 0.0)), float3(float2(0.0, 0.055), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(0.05, 0.025), 0.0)), float3(float2(0.02, 0.035), 0.0)), float3(float2(0.0, 0.035), 0.0)), max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(0.05, 0.025), 0.0)), float3(float2(0.02, 0.035), 0.0)), float3(float2(0.0, 0.035), 0.0)));
        float r4 = max(abs(b3.lo.x + 0.0), abs(b3.hi.x + 0.0));
        Aabb b5 = Aabb(float3(-r4, b3.lo.y, -r4), float3(r4, b3.hi.y, r4));
        Aabb b6 = b5.moved(float3(0.0, 0.205, 0.0));
        Aabb b7 = b2.join(b6);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.045, 0.006, 0.045));
        Aabb b9 = b8.moved(float3(0.0, 0.06, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.05, 0.005, 0.05));
        Aabb b11 = b10.moved(float3(0.0, 0.2, 0.0));
        float3 c12 = float3(0.055, 0.06, 0.0);
        float3 c13 = float3(0.09, 0.13, 0.0);
        float3 c14 = float3(0.05, 0.2, 0.0);
        Aabb b15 = Aabb.around(c12, c14, 0.0).join(Aabb.around(c13, c13, 0.0));
        Aabb b16 = b15.grown(float3((0.0025 * max(1.0, 1.0))));
        Aabb b17 = b16.aroundY();
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.065 + 0.002, 0.002, 0.065 + 0.002));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), -90.0));
        Aabb b20 = b19.moved(float3(0.0, 0.245, 0.0));
        Aabb b21 = b9.join(b11);
        Aabb b22 = b21.join(b17);
        Aabb b23 = b22.join(b20);
        Aabb b24 = Aabb(float3(-0.055, -0.055, 0.0), float3(0.055, 1.7320508 * (0.055 - 0.04) + 0.04, 0.0));
        float r25 = max(abs(b24.lo.x + 0.0), abs(b24.hi.x + 0.0));
        Aabb b26 = Aabb(float3(-r25, b24.lo.y, -r25), float3(r25, b24.hi.y, r25));
        Aabb b27 = b26.moved(float3(0.0, 0.07, 0.0));
        Aabb b28 = Aabb(float3(-0.008, -0.008, 0.0), float3(0.008, 1.7320508 * (0.008 - 0.0015) + 0.0015, 0.0));
        float r29 = max(abs(b28.lo.x + 0.0), abs(b28.hi.x + 0.0));
        Aabb b30 = Aabb(float3(-r29, b28.lo.y, -r29), float3(r29, b28.hi.y, r29));
        Aabb b31 = b30.scaled(1.2);
        Aabb b32 = b31.moved(float3(0.0, 0.1, 0.0));
        Aabb b33 = b7.join(b23);
        Aabb b34 = b33.join(b27);
        Aabb b35 = b34.join(b32);
        return b35;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[6] = { float2(0.0, 0.0), float2(0.075, 0.0), float2(0.08, 0.02), float2(0.07, 0.045), float2(0.04, 0.055), float2(0.0, 0.055) };
        R v2 = sdfPolygon<R, 6>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.205, 0.0);
        Frame f5 = revolved(p4, 0.0);
        float2 corners6[5] = { float2(0.0, 0.0), float2(0.06, 0.0), float2(0.05, 0.025), float2(0.02, 0.035), float2(0.0, 0.035) };
        R v7 = sdfPolygon<R, 5>(f5.p, corners6, 1u);
        R v8 = f5.apply(v7);
        R v9 = R.opUnion(v3, v8);
        float3 p10 = p - float3(0.0, 0.06, 0.0);
        R v11 = sdfCylinder<R>(p10, 0.045, 0.006, 0.003, 2u);
        float3 p12 = p - float3(0.0, 0.2, 0.0);
        R v13 = sdfCylinder<R>(p12, 0.05, 0.005, 0.003, 2u);
        Frame f14 = repeatedPolar(p, 4);
        float3 q15 = f14.p;
        float3 c16 = float3(0.055, 0.06, 0.0);
        float3 c17 = float3(0.09, 0.13, 0.0);
        float3 c18 = float3(0.05, 0.2, 0.0);
        CurveHit h19 = CurveHit.start();
        h19 = no_diff(curveQuadratic(h19, q15, c16, c17, c18));
        R v20 = sdfWire<R>(q15, h19, 0.0025, 0.0025 * 1.0, 2u);
        R v21 = f14.apply(v20);
        float3 p22 = p - float3(0.0, 0.245, 0.0);
        Frame f23 = rotated(p22, float3(1.0, 0.0, 0.0), -90.0);
        R v24 = sdfCappedTorus<R>(f23.p, 0.065, 0.002, 90.0, 2u);
        R v25 = f23.apply(v24);
        R v26 = R.opUnion(v11, v13);
        R v27 = R.opUnion(v26, v21);
        R v28 = R.opUnion(v27, v25);
        float3 p29 = p - float3(0.0, 0.07, 0.0);
        Frame f30 = revolved(p29, 0.0);
        R v31 = sdfEgg<R>(f30.p, 0.055, 0.04, 3u);
        R v32 = f30.apply(v31);
        float3 p33 = p - float3(0.0, 0.1, 0.0);
        Frame f34 = scaled(p33, 1.2);
        Frame f35 = revolved(f34.p, 0.0);
        R v36 = sdfEgg<R>(f35.p, 0.008, 0.0015, 4u);
        R v37 = f35.apply(v36);
        R v38 = f34.apply(v37);
        R v39 = R.opUnion(v9, v28);
        R v40 = R.opUnion(v39, v32);
        R v41 = R.opUnion(v40, v38);
        return v41;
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
