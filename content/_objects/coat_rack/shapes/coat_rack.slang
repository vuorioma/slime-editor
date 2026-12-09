// Generated from coat_rack.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "felt" 3 "scarf" (0 unused).
import sdf;

public struct SlimeCoatRack : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, 0.1, 0.0), float3(0.0, 1.78, 0.0), 0.022);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b2 = b1.moved(float3(0.0, 1.8, 0.0));
        float3 c3 = float3(0.0, 0.22, 0.0);
        float3 c4 = float3(0.18, 0.15, 0.0);
        float3 c5 = float3(0.3, 0.02, 0.0);
        Aabb b6 = Aabb.around(c3, c5, 0.0).join(Aabb.around(c4, c4, 0.0));
        Aabb b7 = b6.grown(float3((0.016 * max(1.0, 0.875))));
        Aabb b8 = b7.aroundY();
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.16 + 0.008, 0.008, 0.16 + 0.008));
        Aabb b10 = b9.moved(float3(0.0, 0.6, 0.0));
        Aabb b11 = Aabb.around(float3(0.02, 0.6, 0.0), float3(0.16, 0.6, 0.0), 0.008);
        Aabb b12 = b11.aroundY();
        float3 c13 = float3(0.0, 1.6, 0.0);
        float3 c14 = float3(0.14, 1.68, 0.0);
        float3 c15 = float3(0.18, 1.62, 0.0);
        float3 c16 = float3(0.15, 1.56, 0.0);
        Aabb b17 = Aabb.around(c13, c14, 0.0).join(Aabb.around(c14, c15, 0.0)).join(Aabb.around(c15, c16, 0.0));
        Aabb b18 = b17.grown(float3((0.008 * max(1.0, 1.0))));
        Aabb b19 = b18.aroundY();
        float3 c20 = float3(0.0, 1.45, 0.0);
        float3 c21 = float3(0.1, 1.5, 0.0);
        float3 c22 = float3(0.13, 1.46, 0.0);
        Aabb b23 = Aabb.around(c20, c21, 0.0).join(Aabb.around(c21, c22, 0.0));
        Aabb b24 = b23.grown(float3((0.007 * max(1.0, 1.0))));
        Aabb b25 = b24.aroundY();
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 1.0, 0.0), 22.5));
        Aabb b27 = b0.join(b2);
        Aabb b28 = b27.join(b8);
        Aabb b29 = b28.join(b10);
        Aabb b30 = b29.join(b12);
        Aabb b31 = b30.join(b19);
        Aabb b32 = b31.join(b26);
        Aabb b33 = Aabb.centered(float3(0.0), float3(0.12, 0.006, 0.12));
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.075, 0.055, 0.075));
        Aabb b35 = b34.moved(float3(0.0, 0.06, 0.0));
        Aabb b36 = b33.join(b35);
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 0.0, 1.0), -20.0));
        Aabb b38 = b37.moved(float3(0.17, 1.64, 0.0));
        Aabb b39 = Aabb.centered(float3(0.0), float3(0.025, 0.015, 0.1));
        Aabb b40 = b39.grown(float3(abs(0.004)));
        Aabb b41 = b40.moved(float3(0.16, 1.6, 0.0));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.01, 0.3, 0.035));
        Aabb b43 = b42.grown(float3(abs(0.004)));
        Aabb b44 = b43.moved(float3(0.17, 1.3, 0.05));
        Aabb b45 = b44.mirrored(false, false, true);
        Aabb b46 = b41.join(b45);
        Aabb b47 = b46.turned(rotationAbout(float3(0.0, 1.0, 0.0), -90.0));
        Aabb b48 = b32.join(b38);
        Aabb b49 = b48.join(b47);
        return b49;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, float3(0.0, 0.1, 0.0), float3(0.0, 1.78, 0.0), 0.022, 0.01, 1u);
        float3 p1 = p - float3(0.0, 1.8, 0.0);
        R v2 = sdfSphere<R>(p1, 0.035, 1u);
        Frame f3 = repeatedPolar(p, 4);
        float3 q4 = f3.p;
        float3 c5 = float3(0.0, 0.22, 0.0);
        float3 c6 = float3(0.18, 0.15, 0.0);
        float3 c7 = float3(0.3, 0.02, 0.0);
        CurveHit h8 = CurveHit.start();
        h8 = no_diff(curveQuadratic(h8, q4, c5, c6, c7));
        R v9 = sdfWire<R>(q4, h8, 0.016, 0.016 * 0.875, 1u);
        R v10 = f3.apply(v9);
        float3 p11 = p - float3(0.0, 0.6, 0.0);
        R v12 = sdfTorus<R>(p11, 0.16, 0.008, 1u);
        Frame f13 = repeatedPolar(p, 4);
        R v14 = sdfCylinder<R>(f13.p, float3(0.02, 0.6, 0.0), float3(0.16, 0.6, 0.0), 0.008, 0.0, 1u);
        R v15 = f13.apply(v14);
        Frame f16 = repeatedPolar(p, 8);
        float3 q17 = f16.p;
        float3 c18 = float3(0.0, 1.6, 0.0);
        float3 c19 = float3(0.14, 1.68, 0.0);
        float3 c20 = float3(0.18, 1.62, 0.0);
        float3 c21 = float3(0.15, 1.56, 0.0);
        CurveHit h22 = CurveHit.start();
        h22 = no_diff(curveLine(h22, q17, c18, c19));
        h22 = no_diff(curveLine(h22, q17, c19, c20));
        h22 = no_diff(curveLine(h22, q17, c20, c21));
        R v23 = sdfWire<R>(q17, h22, 0.008, 0.008 * 1.0, 1u);
        R v24 = f16.apply(v23);
        Frame f25 = rotated(p, float3(0.0, 1.0, 0.0), 22.5);
        Frame f26 = repeatedPolar(f25.p, 4);
        float3 q27 = f26.p;
        float3 c28 = float3(0.0, 1.45, 0.0);
        float3 c29 = float3(0.1, 1.5, 0.0);
        float3 c30 = float3(0.13, 1.46, 0.0);
        CurveHit h31 = CurveHit.start();
        h31 = no_diff(curveLine(h31, q27, c28, c29));
        h31 = no_diff(curveLine(h31, q27, c29, c30));
        R v32 = sdfWire<R>(q27, h31, 0.007, 0.007 * 1.0, 1u);
        R v33 = f26.apply(v32);
        R v34 = f25.apply(v33);
        R v35 = R.opUnion(v0, v2);
        R v36 = R.opUnion(v35, v10);
        R v37 = R.opUnion(v36, v12);
        R v38 = R.opUnion(v37, v15);
        R v39 = R.opUnion(v38, v24);
        R v40 = R.opUnion(v39, v34);
        float3 p41 = p - float3(0.17, 1.64, 0.0);
        Frame f42 = rotated(p41, float3(0.0, 0.0, 1.0), -20.0);
        R v43 = sdfCylinder<R>(f42.p, 0.12, 0.006, 0.004, 2u);
        float3 p44 = f42.p - float3(0.0, 0.06, 0.0);
        R v45 = sdfCylinder<R>(p44, 0.075, 0.055, 0.02, 2u);
        R v46 = R.opUnion(v43, v45);
        R v47 = f42.apply(v46);
        Frame f48 = rotated(p, float3(0.0, 1.0, 0.0), -90.0);
        float3 p49 = f48.p - float3(0.16, 1.6, 0.0);
        R v50 = sdfBox<R>(p49, float3(0.025, 0.015, 0.1), 0.012, 3u);
        R v51 = withNoise3(v50, p49, 0.004, 25.0, 1, noise3Factor(0.004, 25.0, 1));
        Frame f52 = mirrorAcross(f48.p, float3(0.0, 0.0, 1.0));
        float3 p53 = f52.p - float3(0.17, 1.3, 0.05);
        R v54 = sdfBox<R>(p53, float3(0.01, 0.3, 0.035), 0.008, 3u);
        R v55 = withNoise3(v54, p53, 0.004, 25.0, 1, noise3Factor(0.004, 25.0, 1));
        R v56 = f52.apply(v55);
        R v57 = R.opUnion(v51, v56);
        R v58 = f48.apply(v57);
        R v59 = R.opUnion(v40, v47);
        R v60 = R.opUnion(v59, v58);
        return v60;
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
