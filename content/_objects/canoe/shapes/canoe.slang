// Generated from canoe.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "hull" 2 "wood" (0 unused).
import sdf;

public struct SlimeCanoe : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(2.45, 0.35, 0.42));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.42, 2.45), 0.0));
        Aabb b2 = b1.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.5), float3(b2.hi.xy, 0.5));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = overlap(b0, b4);
        Aabb b6 = b5.grown(float3(0.006));
        Aabb b7 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b8 = b7.anyRotation();
        Aabb b9 = overlap(b6, b8);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.1, 0.01, 0.25));
        Aabb b11 = b10.moved(float3(1.6, -0.06, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.1, 0.01, 0.25));
        Aabb b13 = b12.moved(float3(-1.6, -0.06, 0.0));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.03, 0.01, 0.4));
        Aabb b15 = b14.moved(float3(0.0, -0.02, 0.0));
        Aabb b16 = Aabb.around(float3(-0.9, -0.2, 0.1), float3(0.4, -0.2, 0.12), 0.016);
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.25));
        Aabb b18 = Aabb(min(b17.lo * float3(1.0, 0.15, 0.35), b17.hi * float3(1.0, 0.15, 0.35)), max(b17.lo * float3(1.0, 0.15, 0.35), b17.hi * float3(1.0, 0.15, 0.35)));
        Aabb b19 = b18.moved(float3(0.6, -0.2, 0.12));
        Aabb b20 = b11.join(b13);
        Aabb b21 = b20.join(b15);
        Aabb b22 = b21.join(b16);
        Aabb b23 = b22.join(b19);
        Aabb b24 = b9.join(b23);
        Aabb b25 = b24.moved(float3(0.0, 0.35, 0.0));
        return b25;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.35, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(2.45, 0.35, 0.42), 1u);
        Frame f2 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e3 = extruded(f2.p, 0.5);
        Frame f4 = rotatedZ(e3.p, 90.0);
        R v5 = sdfLens<R>(f4.p, 0.42, 2.45, 1u);
        R v6 = f4.apply(v5);
        R v7 = e3.apply(v6);
        R v8 = f2.apply(v7);
        R v9 = R.opIntersect(v1, v8);
        R v10 = onion(v9, 0.006);
        Aabb b11 = Aabb.centered(float3(0.0), float3(1e5));
        Frame f12 = bent(p0, -6.0, no_diff(bendFactor(-6.0, length(max(abs(b11.lo), abs(b11.hi))))));
        R v13 = sdfPlane<R>(f12.p, float3(0.0, 1.0, 0.0), 0.0, 1u);
        R v14 = f12.apply(v13);
        R v15 = R.opIntersect(v10, v14);
        float3 p16 = p0 - float3(1.6, -0.06, 0.0);
        R v17 = sdfBox<R>(p16, float3(0.1, 0.01, 0.25), 0.006, 2u);
        float3 p18 = p0 - float3(-1.6, -0.06, 0.0);
        R v19 = sdfBox<R>(p18, float3(0.1, 0.01, 0.25), 0.006, 2u);
        float3 p20 = p0 - float3(0.0, -0.02, 0.0);
        R v21 = sdfBox<R>(p20, float3(0.03, 0.01, 0.4), 0.006, 2u);
        R v22 = sdfCylinder<R>(p0, float3(-0.9, -0.2, 0.1), float3(0.4, -0.2, 0.12), 0.016, 0.008, 2u);
        float3 p23 = p0 - float3(0.6, -0.2, 0.12);
        Frame f24 = scaledUneven(p23, float3(1.0, 0.15, 0.35));
        R v25 = sdfSphere<R>(f24.p, 0.25, 2u);
        R v26 = f24.apply(v25);
        R v27 = R.opUnion(v17, v19);
        R v28 = R.opUnion(v27, v21);
        R v29 = R.opUnion(v28, v22);
        R v30 = R.opUnion(v29, v26);
        R v31 = R.opUnion(v15, v30);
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
