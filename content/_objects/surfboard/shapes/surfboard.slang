// Generated from surfboard.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "stripe" 2 "board" 3 "fin" 4 "leash" (0 unused).
import sdf;

public struct SlimeSurfboard : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.275, 1.05), 0.0));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.25, 0.45), 0.0));
        Aabb b2 = b1.moved(float3(float2(0.0, -0.45), 0.0));
        Aabb b3 = b0.join(b2);
        Aabb b4 = b3.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b5 = Aabb(float3(b4.lo.xy, -0.02), float3(b4.hi.xy, 0.02));
        Aabb b6 = b5.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b7 = b6.grown(float3(0.015));
        Aabb b8 = Aabb(min(min(float3(float2(-0.06, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(-0.05, -0.1), 0.0)), max(max(float3(float2(-0.06, 0.0), 0.0), float3(float2(0.06, 0.0), 0.0)), float3(float2(-0.05, -0.1), 0.0)));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.004), float3(b8.hi.xy, 0.004));
        Aabb b10 = b9.moved(float3(-0.85, -0.06, 0.0));
        Aabb b11 = Aabb(min(min(float3(float2(-0.05, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(-0.04, -0.07), 0.0)), max(max(float3(float2(-0.05, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(-0.04, -0.07), 0.0)));
        Aabb b12 = Aabb(float3(b11.lo.xy, -0.004), float3(b11.hi.xy, 0.004));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), 5.0));
        Aabb b14 = b13.moved(float3(-0.75, -0.05, 0.17));
        Aabb b15 = b14.mirrored(false, false, true);
        Aabb b16 = b10.join(b15);
        Aabb b17 = b7.join(b16);
        Aabb b18 = b17.moved(float3(0.0, 0.1, 0.0));
        float3 c19 = float3(-0.95, 0.12, 0.0);
        float3 c20 = float3(-1.15, 0.02, 0.1);
        float3 c21 = float3(-1.0, 0.004, 0.3);
        float3 c22 = float3(-0.7, 0.004, 0.25);
        Aabb b23 = Aabb.around(c19, c20, 0.0).join(Aabb.around(c20, c21, 0.0)).join(Aabb.around(c21, c22, 0.0));
        Aabb b24 = b23.grown(float3((0.004 * max(1.0, 1.0))));
        Aabb b25 = b18.join(b24);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.02);
        Frame f3 = rotatedZ(e2.p, -90.0);
        R v4 = sdfLens<R>(f3.p, 0.275, 1.05, 2u);
        float3 p5 = f3.p - float3(float2(0.0, -0.45), 0.0);
        R v6 = sdfEllipse<R>(p5, float2(0.25, 0.45), 2u);
        R v7 = R.opUnion(v4, v6);
        R v8 = f3.apply(v7);
        R v9 = e2.apply(v8);
        R v10 = f1.apply(v9);
        R v11 = rounded(v10, 0.015);
        float v12 = sdfBox<float>(p0, float3(1.5, 0.1, 0.03), 0.0, 0u);
        R v13 = v12 < 0.0 ? v11.withSlot(1u) : v11;
        float3 p14 = p0 - float3(-0.85, -0.06, 0.0);
        Extrusion e15 = extruded(p14, 0.004);
        R v16 = sdfTriangle<R>(e15.p, float2(-0.06, 0.0), float2(0.06, 0.0), float2(-0.05, -0.1), 3u);
        R v17 = e15.apply(v16);
        Frame f18 = mirrorAcross(p0, float3(0.0, 0.0, 1.0));
        float3 p19 = f18.p - float3(-0.75, -0.05, 0.17);
        Frame f20 = rotated(p19, float3(0.0, 1.0, 0.0), 5.0);
        Extrusion e21 = extruded(f20.p, 0.004);
        R v22 = sdfTriangle<R>(e21.p, float2(-0.05, 0.0), float2(0.05, 0.0), float2(-0.04, -0.07), 3u);
        R v23 = e21.apply(v22);
        R v24 = f20.apply(v23);
        R v25 = f18.apply(v24);
        R v26 = R.opUnion(v17, v25);
        R v27 = R.opUnion(v13, v26);
        float3 q28 = p;
        float3 c29 = float3(-0.95, 0.12, 0.0);
        float3 c30 = float3(-1.15, 0.02, 0.1);
        float3 c31 = float3(-1.0, 0.004, 0.3);
        float3 c32 = float3(-0.7, 0.004, 0.25);
        CurveHit h33 = CurveHit.start();
        h33 = no_diff(curveLine(h33, q28, c29, c30));
        h33 = no_diff(curveLine(h33, q28, c30, c31));
        h33 = no_diff(curveLine(h33, q28, c31, c32));
        R v34 = sdfWire<R>(q28, h33, 0.004, 0.004 * 1.0, 4u);
        R v35 = R.opUnion(v27, v34);
        return v35;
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
