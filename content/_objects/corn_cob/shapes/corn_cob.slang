// Generated from corn_cob.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "kernel" 2 "husk" (0 unused).
import sdf;

public struct SlimeCornCob : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.02, 0.08, 0.02));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.0055));
        Aabb b2 = Aabb(min(b1.lo * float3(0.6, 1.0, 1.0), b1.hi * float3(0.6, 1.0, 1.0)), max(b1.lo * float3(0.6, 1.0, 1.0), b1.hi * float3(0.6, 1.0, 1.0)));
        Aabb b3 = b2.moved(float3(0.021, 0.0, 0.0));
        Aabb b4 = b3.grown(float3(0.0, 0.009, 0.0) * (float3(1.0, 18.0, 1.0) - 1.0) * 0.5);
        Aabb b5 = b4.aroundY();
        Aabb b6 = b0.join(b5);
        Aabb b7 = Aabb(float3(b6.lo.x * max(1.0, 0.7), b6.lo.y, b6.lo.z * max(1.0, 0.7)), float3(b6.hi.x * max(1.0, 0.7), b6.hi.y, b6.hi.z * max(1.0, 0.7)));
        float3 c8 = float3(0.02, -0.08, 0.0);
        float3 c9 = float3(0.05, -0.12, 0.0);
        float3 c10 = float3(0.03, -0.2, 0.0);
        Aabb b11 = Aabb.around(c8, c10, 0.0).join(Aabb.around(c9, c9, 0.0));
        Aabb b12 = b11.grown(float3((0.012 * max(1.0, 0.25))));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        float3 c14 = float3(0.02, -0.08, 0.0);
        float3 c15 = float3(0.05, -0.12, 0.0);
        float3 c16 = float3(0.03, -0.2, 0.0);
        Aabb b17 = Aabb.around(c14, c16, 0.0).join(Aabb.around(c15, c15, 0.0));
        Aabb b18 = b17.grown(float3((0.012 * max(1.0, 0.25))));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 120.0));
        float3 c20 = float3(0.02, -0.08, 0.0);
        float3 c21 = float3(0.05, -0.12, 0.0);
        float3 c22 = float3(0.03, -0.2, 0.0);
        Aabb b23 = Aabb.around(c20, c22, 0.0).join(Aabb.around(c21, c21, 0.0));
        Aabb b24 = b23.grown(float3((0.012 * max(1.0, 0.25))));
        Aabb b25 = b24.turned(rotationAbout(float3(0.0, 1.0, 0.0), 240.0));
        Aabb b26 = b13.join(b19);
        Aabb b27 = b26.join(b25);
        Aabb b28 = b7.join(b27);
        Aabb b29 = b28.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b30 = b29.moved(float3(0.0, 0.025, 0.0));
        return b30;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.02, 0.08, 0.02));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.0055));
        Aabb b4 = Aabb(min(b3.lo * float3(0.6, 1.0, 1.0), b3.hi * float3(0.6, 1.0, 1.0)), max(b3.lo * float3(0.6, 1.0, 1.0), b3.hi * float3(0.6, 1.0, 1.0)));
        Aabb b5 = b4.moved(float3(0.021, 0.0, 0.0));
        Aabb b6 = b5.grown(float3(0.0, 0.009, 0.0) * (float3(1.0, 18.0, 1.0) - 1.0) * 0.5);
        Aabb b7 = b6.aroundY();
        Aabb b8 = b2.join(b7);
        Frame f9 = tapered(f1.p, 1.0, 0.7, 0.08, no_diff(taperFactor(1.0, 0.7, 0.08, length(max(abs(b8.lo.xz), abs(b8.hi.xz))))));
        R v10 = sdfCylinder<R>(f9.p, 0.02, 0.08, 0.0, 1u);
        Frame f11 = repeatedPolar(f9.p, 14);
        float3 p12 = repeatCentered(f11.p, float3(0.0, 0.009, 0.0), float3(1.0, 18.0, 1.0));
        float3 p13 = p12 - float3(0.021, 0.0, 0.0);
        Frame f14 = scaledUneven(p13, float3(0.6, 1.0, 1.0));
        R v15 = sdfSphere<R>(f14.p, 0.0055, 1u);
        R v16 = f14.apply(v15);
        R v17 = f11.apply(v16);
        R v18 = R.opUnion(v10, v17);
        R v19 = f9.apply(v18);
        Frame f20 = rotated(f1.p, float3(0.0, 1.0, 0.0), 0.0);
        float3 q21 = f20.p;
        float3 c22 = float3(0.02, -0.08, 0.0);
        float3 c23 = float3(0.05, -0.12, 0.0);
        float3 c24 = float3(0.03, -0.2, 0.0);
        CurveHit h25 = CurveHit.start();
        h25 = no_diff(curveQuadratic(h25, q21, c22, c23, c24));
        R v26 = sdfWire<R>(q21, h25, 0.012, 0.012 * 0.25, 2u);
        R v27 = f20.apply(v26);
        Frame f28 = rotated(f1.p, float3(0.0, 1.0, 0.0), 120.0);
        float3 q29 = f28.p;
        float3 c30 = float3(0.02, -0.08, 0.0);
        float3 c31 = float3(0.05, -0.12, 0.0);
        float3 c32 = float3(0.03, -0.2, 0.0);
        CurveHit h33 = CurveHit.start();
        h33 = no_diff(curveQuadratic(h33, q29, c30, c31, c32));
        R v34 = sdfWire<R>(q29, h33, 0.012, 0.012 * 0.25, 2u);
        R v35 = f28.apply(v34);
        Frame f36 = rotated(f1.p, float3(0.0, 1.0, 0.0), 240.0);
        float3 q37 = f36.p;
        float3 c38 = float3(0.02, -0.08, 0.0);
        float3 c39 = float3(0.05, -0.12, 0.0);
        float3 c40 = float3(0.03, -0.2, 0.0);
        CurveHit h41 = CurveHit.start();
        h41 = no_diff(curveQuadratic(h41, q37, c38, c39, c40));
        R v42 = sdfWire<R>(q37, h41, 0.012, 0.012 * 0.25, 2u);
        R v43 = f36.apply(v42);
        R v44 = R.opUnion(v27, v35);
        R v45 = R.opUnion(v44, v43);
        R v46 = R.opUnion(v19, v45);
        R v47 = f1.apply(v46);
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
