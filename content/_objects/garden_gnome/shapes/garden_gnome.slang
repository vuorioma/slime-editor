// Generated from garden_gnome.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "boot" 2 "coat" 3 "belt" 4 "skin" 5 "beard" 6 "hat" (0 unused).
import sdf;

public struct SlimeGardenGnome : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b1 = Aabb(min(b0.lo * float3(1.0, 0.8, 1.4), b0.hi * float3(1.0, 0.8, 1.4)), max(b0.lo * float3(1.0, 0.8, 1.4), b0.hi * float3(1.0, 0.8, 1.4)));
        Aabb b2 = b1.moved(float3(0.035, 0.025, 0.02));
        Aabb b3 = b2.mirrored(true, false, false);
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.07, 0.08, 0.07));
        Aabb b5 = Aabb(float3(b4.lo.x * max(1.0, 0.75), b4.lo.y, b4.lo.z * max(1.0, 0.75)), float3(b4.hi.x * max(1.0, 0.75), b4.hi.y, b4.hi.z * max(1.0, 0.75)));
        Aabb b6 = b5.moved(float3(0.0, 0.12, 0.0));
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.07 + 0.006, 0.009, 0.07 + 0.006));
        Aabb b8 = b7.moved(float3(0.0, 0.11, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b10 = b9.moved(float3(0.0, 0.24, 0.0));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b12 = b11.moved(float3(0.0, 0.24, 0.055));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b14 = b13.moved(float3(0.07, 0.16, 0.03));
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = b10.join(b12);
        Aabb b17 = b16.join(b15);
        float3 c18 = float3(0.05, 0.2, 0.0);
        float3 c19 = float3(0.08, 0.18, 0.0);
        float3 c20 = float3(0.07, 0.16, 0.03);
        Aabb b21 = Aabb.around(c18, c20, 0.0).join(Aabb.around(c19, c19, 0.0));
        Aabb b22 = b21.grown(float3((0.022 * max(1.0, 0.9091))));
        Aabb b23 = b22.mirrored(true, false, false);
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.05));
        Aabb b25 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b26 = overlap(b24, b25);
        Aabb b27 = Aabb(min(b26.lo * float3(1.0, 1.5, 0.7), b26.hi * float3(1.0, 1.5, 0.7)), max(b26.lo * float3(1.0, 1.5, 0.7), b26.hi * float3(1.0, 1.5, 0.7)));
        Aabb b28 = b27.moved(float3(0.0, 0.19, 0.035));
        Aabb b29 = Aabb.centered(float3(0.0), float3(max(0.06, 0.012), 0.07, max(0.06, 0.012)));
        Aabb b30 = b29.moved(float3(0.0, 0.27, 0.0));
        float3 c31 = float3(0.0, 0.34, 0.0);
        float3 c32 = float3(0.0, 0.39, 0.0);
        float3 c33 = float3(0.04, 0.4, -0.03);
        Aabb b34 = Aabb.around(c31, c33, 0.0).join(Aabb.around(c32, c32, 0.0));
        Aabb b35 = b34.grown(float3((0.012 * max(1.0, 0.3333))));
        Aabb b36 = b30.join(b35);
        Aabb b37 = b3.join(b6);
        Aabb b38 = b37.join(b8);
        Aabb b39 = b38.join(b17);
        Aabb b40 = b39.join(b23);
        Aabb b41 = b40.join(b28);
        Aabb b42 = b41.join(b36);
        return b42;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p1 = f0.p - float3(0.035, 0.025, 0.02);
        Frame f2 = scaledUneven(p1, float3(1.0, 0.8, 1.4));
        R v3 = sdfSphere<R>(f2.p, 0.03, 1u);
        R v4 = f2.apply(v3);
        R v5 = f0.apply(v4);
        float3 p6 = p - float3(0.0, 0.12, 0.0);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.07, 0.08, 0.07));
        Frame f8 = tapered(p6, 1.0, 0.75, 0.08, no_diff(taperFactor(1.0, 0.75, 0.08, length(max(abs(b7.lo.xz), abs(b7.hi.xz))))));
        R v9 = sdfCylinder<R>(f8.p, 0.07, 0.08, 0.04, 2u);
        R v10 = f8.apply(v9);
        float3 p11 = p - float3(0.0, 0.11, 0.0);
        R v12 = sdfTube<R>(p11, 0.07, 0.006, 0.009, 3u);
        float3 p13 = p - float3(0.0, 0.24, 0.0);
        R v14 = sdfSphere<R>(p13, 0.055, 4u);
        float3 p15 = p - float3(0.0, 0.24, 0.055);
        R v16 = sdfSphere<R>(p15, 0.02, 4u);
        Frame f17 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p18 = f17.p - float3(0.07, 0.16, 0.03);
        R v19 = sdfSphere<R>(p18, 0.02, 4u);
        R v20 = f17.apply(v19);
        R v21 = R.opUnion(v14, v16);
        R v22 = R.opUnion(v21, v20);
        Frame f23 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 q24 = f23.p;
        float3 c25 = float3(0.05, 0.2, 0.0);
        float3 c26 = float3(0.08, 0.18, 0.0);
        float3 c27 = float3(0.07, 0.16, 0.03);
        CurveHit h28 = CurveHit.start();
        h28 = no_diff(curveQuadratic(h28, q24, c25, c26, c27));
        R v29 = sdfWire<R>(q24, h28, 0.022, 0.022 * 0.9091, 2u);
        R v30 = f23.apply(v29);
        float3 p31 = p - float3(0.0, 0.19, 0.035);
        Frame f32 = scaledUneven(p31, float3(1.0, 1.5, 0.7));
        R v33 = sdfSphere<R>(f32.p, 0.05, 5u);
        R v34 = sdfPlane<R>(f32.p, float3(0.0, 0.0, -1.0), 0.0, 5u);
        R v35 = R.opIntersect(v33, v34);
        R v36 = f32.apply(v35);
        float3 p37 = p - float3(0.0, 0.27, 0.0);
        R v38 = sdfCone<R>(p37, 0.07, 0.06, 0.012, 6u);
        float3 q39 = p;
        float3 c40 = float3(0.0, 0.34, 0.0);
        float3 c41 = float3(0.0, 0.39, 0.0);
        float3 c42 = float3(0.04, 0.4, -0.03);
        CurveHit h43 = CurveHit.start();
        h43 = no_diff(curveQuadratic(h43, q39, c40, c41, c42));
        R v44 = sdfWire<R>(q39, h43, 0.012, 0.012 * 0.3333, 6u);
        R v45 = R.opUnion(v38, v44);
        R v46 = R.opUnion(v5, v10);
        R v47 = R.opUnion(v46, v12);
        R v48 = R.opUnion(v47, v22);
        R v49 = R.opUnion(v48, v30);
        R v50 = R.opUnion(v49, v36);
        R v51 = R.opUnion(v50, v45);
        return v51;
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
