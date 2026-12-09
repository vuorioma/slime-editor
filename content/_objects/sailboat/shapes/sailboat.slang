// Generated from sailboat.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "hull" 2 "keel" 3 "mast" 4 "sail" (0 unused).
import sdf;

public struct SlimeSailboat : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(2.0));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.7, 1.0), b0.hi * float3(1.0, 0.7, 1.0)), max(b0.lo * float3(1.0, 0.7, 1.0), b0.hi * float3(1.0, 0.7, 1.0)));
        Aabb b2 = Aabb.centered(float3(0.0), float3(float2(0.8, 2.1), 0.0));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b4 = Aabb(float3(b3.lo.xy, -0.8), float3(b3.hi.xy, 0.8));
        Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b7 = overlap(b1, b5);
        Aabb b8 = overlap(b7, b6);
        Aabb b9 = b8.moved(float3(0.0, 0.55, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.3, 0.25, 0.03));
        Aabb b11 = b10.moved(float3(0.1, 0.1, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.125, 0.25, 0.02));
        Aabb b13 = b12.moved(float3(-1.9, 0.4, 0.0));
        Aabb b14 = b11.join(b13);
        Aabb b15 = Aabb.around(float3(0.5, 0.7, 0.0), float3(0.5, 5.6, 0.0), 0.05);
        Aabb b16 = Aabb.around(float3(0.5, 1.3, 0.0), float3(-1.8, 1.3, 0.0), 0.04);
        Aabb b17 = b15.join(b16);
        Aabb b18 = Aabb(min(min(float3(float2(0.45, 1.35), 0.0), float3(float2(-1.75, 1.35), 0.0)), float3(float2(0.45, 5.4), 0.0)), max(max(float3(float2(0.45, 1.35), 0.0), float3(float2(-1.75, 1.35), 0.0)), float3(float2(0.45, 5.4), 0.0)));
        Aabb b19 = Aabb(float3(b18.lo.xy, -0.005), float3(b18.hi.xy, 0.005));
        Aabb b20 = Aabb(min(min(float3(float2(0.58, 1.0), 0.0), float3(float2(1.85, 0.85), 0.0)), float3(float2(0.58, 4.8), 0.0)), max(max(float3(float2(0.58, 1.0), 0.0), float3(float2(1.85, 0.85), 0.0)), float3(float2(0.58, 4.8), 0.0)));
        Aabb b21 = Aabb(float3(b20.lo.xy, -0.005), float3(b20.hi.xy, 0.005));
        Aabb b22 = b19.join(b21);
        Aabb b23 = b9.join(b14);
        Aabb b24 = b23.join(b17);
        Aabb b25 = b24.join(b22);
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.55, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.0, 0.7, 1.0));
        R v2 = sdfSphere<R>(f1.p, 2.0, 1u);
        R v3 = f1.apply(v2);
        Frame f4 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e5 = extruded(f4.p, 0.8);
        Frame f6 = rotatedZ(e5.p, 90.0);
        R v7 = sdfLens<R>(f6.p, 0.8, 2.1, 1u);
        R v8 = f6.apply(v7);
        R v9 = e5.apply(v8);
        R v10 = f4.apply(v9);
        R v11 = sdfPlane<R>(p0, float3(0.0, 1.0, 0.0), 0.2, 1u);
        R v12 = R.opIntersect(v3, v10);
        R v13 = R.opIntersect(v12, v11);
        float3 p14 = p0 - float3(-0.8, 0.25, 0.0);
        R v15 = sdfBox<R>(p14, float3(0.65, 0.15, 0.45), 0.1, 1u);
        R v16 = R.opSubtract(v13, v15);
        float3 p17 = p - float3(0.1, 0.1, 0.0);
        R v18 = sdfBox<R>(p17, float3(0.3, 0.25, 0.03), 0.02, 2u);
        float3 p19 = p - float3(-1.9, 0.4, 0.0);
        R v20 = sdfBox<R>(p19, float3(0.125, 0.25, 0.02), 0.02, 2u);
        R v21 = R.opUnion(v18, v20);
        R v22 = sdfCylinder<R>(p, float3(0.5, 0.7, 0.0), float3(0.5, 5.6, 0.0), 0.05, 0.0, 3u);
        R v23 = sdfCylinder<R>(p, float3(0.5, 1.3, 0.0), float3(-1.8, 1.3, 0.0), 0.04, 0.0, 3u);
        R v24 = R.opUnion(v22, v23);
        Extrusion e25 = extruded(p, 0.005);
        R v26 = sdfTriangle<R>(e25.p, float2(0.45, 1.35), float2(-1.75, 1.35), float2(0.45, 5.4), 4u);
        R v27 = e25.apply(v26);
        Extrusion e28 = extruded(p, 0.005);
        R v29 = sdfTriangle<R>(e28.p, float2(0.58, 1.0), float2(1.85, 0.85), float2(0.58, 4.8), 4u);
        R v30 = e28.apply(v29);
        R v31 = R.opUnion(v27, v30);
        R v32 = R.opUnion(v16, v21);
        R v33 = R.opUnion(v32, v24);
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
