// Generated from bird_bath.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stone" 2 "water" 3 "bird" 4 "beak" (0 unused).
import sdf;

public struct SlimeBirdBath : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15, 0.04, 0.15));
        Aabb b1 = b0.moved(float3(0.0, 0.04, 0.0));
        Aabb b2 = Aabb(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.1, 0.0), 0.0)), float3(float2(0.09, 0.03), 0.0)), float3(float2(0.06, 0.06), 0.0)), float3(float2(0.05, 0.45), 0.0)), float3(float2(0.08, 0.53), 0.0)), float3(float2(0.0, 0.53), 0.0)), max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.1, 0.0), 0.0)), float3(float2(0.09, 0.03), 0.0)), float3(float2(0.06, 0.06), 0.0)), float3(float2(0.05, 0.45), 0.0)), float3(float2(0.08, 0.53), 0.0)), float3(float2(0.0, 0.53), 0.0)));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = b4.moved(float3(0.0, 0.08, 0.0));
        Aabb b6 = Aabb(float3(-(0.32 + 0.02)), float3((0.32 + 0.02), min(0.0 + 0.02, (0.32 + 0.02)), (0.32 + 0.02)));
        Aabb b7 = b6.moved(float3(0.0, 0.75, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.31 + 0.02, 0.02, 0.31 + 0.02));
        Aabb b9 = b8.moved(float3(0.0, 0.74, 0.0));
        Aabb b10 = b1.join(b5);
        Aabb b11 = b10.join(b7);
        Aabb b12 = b11.join(b9);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.26, 0.005, 0.26));
        Aabb b14 = b13.moved(float3(0.0, 0.69, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b16 = Aabb(min(b15.lo * float3(1.3, 1.0, 1.0), b15.hi * float3(1.3, 1.0, 1.0)), max(b15.lo * float3(1.3, 1.0, 1.0), b15.hi * float3(1.3, 1.0, 1.0)));
        Aabb b17 = b16.moved(float3(0.0, 0.03, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.016));
        Aabb b19 = b18.moved(float3(0.024, 0.052, 0.0));
        float3 c20 = float3(-0.02, 0.03, 0.0);
        float3 c21 = float3(-0.04, 0.035, 0.0);
        float3 c22 = float3(-0.06, 0.045, 0.0);
        Aabb b23 = Aabb.around(c20, c22, 0.0).join(Aabb.around(c21, c21, 0.0));
        Aabb b24 = b23.grown(float3((0.01 * max(1.0, 0.3))));
        Aabb b25 = b17.join(b19);
        Aabb b26 = b25.join(b24);
        Aabb b27 = Aabb.centered(float3(0.0), float3(max(0.004, 0.0), 0.006, max(0.004, 0.0)));
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b29 = b28.moved(float3(0.042, 0.052, 0.0));
        Aabb b30 = Aabb.around(float3(0.005, 0.012, 0.006), float3(0.005, 0.0, 0.008), 0.0015);
        Aabb b31 = b30.mirrored(false, false, true);
        Aabb b32 = b26.join(b29);
        Aabb b33 = b32.join(b31);
        Aabb b34 = b33.moved(float3(0.29, 0.77, 0.0));
        Aabb b35 = b12.join(b14);
        Aabb b36 = b35.join(b34);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.04, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.15, 0.04, 0.15), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.08, 0.0);
        Frame f3 = revolved(p2, 0.0);
        float2 corners4[7] = { float2(0.0, 0.0), float2(0.1, 0.0), float2(0.09, 0.03), float2(0.06, 0.06), float2(0.05, 0.45), float2(0.08, 0.53), float2(0.0, 0.53) };
        R v5 = sdfPolygon<R, 7>(f3.p, corners4, 1u);
        R v6 = f3.apply(v5);
        float3 p7 = p - float3(0.0, 0.75, 0.0);
        R v8 = sdfBowl<R>(p7, 0.32, 0.0, 0.02, 1u);
        float3 p9 = p - float3(0.0, 0.74, 0.0);
        R v10 = sdfTorus<R>(p9, 0.31, 0.02, 1u);
        R v11 = R.opUnion(v1, v6);
        R v12 = R.opUnion(v11, v8);
        R v13 = R.opUnion(v12, v10);
        float3 p14 = p - float3(0.0, 0.69, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.26, 0.005, 0.0, 2u);
        float3 p16 = p - float3(0.29, 0.77, 0.0);
        float3 p17 = p16 - float3(0.0, 0.03, 0.0);
        Frame f18 = scaledUneven(p17, float3(1.3, 1.0, 1.0));
        R v19 = sdfSphere<R>(f18.p, 0.022, 3u);
        R v20 = f18.apply(v19);
        float3 p21 = p16 - float3(0.024, 0.052, 0.0);
        R v22 = sdfSphere<R>(p21, 0.016, 3u);
        float3 q23 = p16;
        float3 c24 = float3(-0.02, 0.03, 0.0);
        float3 c25 = float3(-0.04, 0.035, 0.0);
        float3 c26 = float3(-0.06, 0.045, 0.0);
        CurveHit h27 = CurveHit.start();
        h27 = no_diff(curveQuadratic(h27, q23, c24, c25, c26));
        R v28 = sdfWire<R>(q23, h27, 0.01, 0.01 * 0.3, 3u);
        R v29 = R.opUnion(v20, v22);
        R v30 = R.opUnion(v29, v28);
        float3 p31 = p16 - float3(0.042, 0.052, 0.0);
        Frame f32 = rotated(p31, float3(0.0, 0.0, 1.0), -90.0);
        R v33 = sdfCone<R>(f32.p, 0.006, 0.004, 0.0, 4u);
        R v34 = f32.apply(v33);
        Frame f35 = mirrorAcross(p16, float3(0.0, 0.0, 1.0));
        R v36 = sdfCylinder<R>(f35.p, float3(0.005, 0.012, 0.006), float3(0.005, 0.0, 0.008), 0.0015, 0.0, 4u);
        R v37 = f35.apply(v36);
        R v38 = R.opUnion(v30, v34);
        R v39 = R.opUnion(v38, v37);
        R v40 = R.opUnion(v13, v15);
        R v41 = R.opUnion(v40, v39);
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
