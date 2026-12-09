// Generated from bow_quiver.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "leather" 3 "string" 4 "red" (0 unused).
import sdf;

public struct SlimeBowQuiver : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(1.0, 1.0, 0.0));
        Aabb b1 = b0.grown(float3((0.015 * max(1.0, 1.0)), (0.015 * max(1.0, 1.0)), 0.0));
        Aabb b2 = b1.moved(float3(float2(0.0, -0.9), 0.0));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.0125), float3(b2.hi.xy, 0.0125));
        Aabb b4 = b3.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b5 = b4.moved(float3(0.0, 0.015, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.04, 0.0175, 0.02));
        Aabb b7 = b6.moved(float3(0.0, 0.015, 0.1));
        Aabb b8 = Aabb.around(float3(-0.72, 0.015, -0.207), float3(0.72, 0.015, -0.207), 0.0015);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.05, 0.3, 0.05));
        Aabb b10 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b11 = overlap(b9, b10);
        Aabb b12 = b11.grown(float3(0.003));
        Aabb b13 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b15 = b14.moved(float3(0.006, 0.7, 0.0));
        Aabb b16 = b15.aroundY();
        Aabb b17 = b13.join(b16);
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b19 = b18.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b20 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b22 = b21.moved(float3(0.006, 0.7, 0.0));
        Aabb b23 = b22.aroundY();
        Aabb b24 = b20.join(b23);
        Aabb b25 = b24.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 1.0, 0.0), 72.0));
        Aabb b27 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b29 = b28.moved(float3(0.006, 0.7, 0.0));
        Aabb b30 = b29.aroundY();
        Aabb b31 = b27.join(b30);
        Aabb b32 = b31.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b33 = b32.turned(rotationAbout(float3(0.0, 1.0, 0.0), 144.0));
        Aabb b34 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b35 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b36 = b35.moved(float3(0.006, 0.7, 0.0));
        Aabb b37 = b36.aroundY();
        Aabb b38 = b34.join(b37);
        Aabb b39 = b38.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b40 = b39.turned(rotationAbout(float3(0.0, 1.0, 0.0), 216.0));
        Aabb b41 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b43 = b42.moved(float3(0.006, 0.7, 0.0));
        Aabb b44 = b43.aroundY();
        Aabb b45 = b41.join(b44);
        Aabb b46 = b45.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b47 = b46.turned(rotationAbout(float3(0.0, 1.0, 0.0), 288.0));
        Aabb b48 = b19.join(b26);
        Aabb b49 = b48.join(b33);
        Aabb b50 = b49.join(b40);
        Aabb b51 = b50.join(b47);
        Aabb b52 = b51.moved(float3(0.0, -0.3, 0.0));
        Aabb b53 = b12.join(b52);
        Aabb b54 = b53.turned(rotationAbout(float3(0.0, 0.0, 1.0), 80.0));
        Aabb b55 = b54.moved(float3(0.1, 0.06, 0.35));
        Aabb b56 = b5.join(b7);
        Aabb b57 = b56.join(b8);
        Aabb b58 = b57.join(b55);
        return b58;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.0125);
        float3 p3 = e2.p - float3(float2(0.0, -0.9), 0.0);
        float3 q4 = float3((p3).xy, 0.0);
        CurveHit h5 = CurveHit.start();
        h5 = no_diff(curveArc(h5, q4, float3(0.0), 1.0, 44.0, 136.0));
        R v6 = sdfStroke<R>(q4, h5, 0.015, 0.015 * 1.0, 1u);
        R v7 = e2.apply(v6);
        R v8 = f1.apply(v7);
        float3 p9 = p - float3(0.0, 0.015, 0.1);
        R v10 = sdfBox<R>(p9, float3(0.04, 0.0175, 0.02), 0.012, 2u);
        R v11 = sdfCylinder<R>(p, float3(-0.72, 0.015, -0.207), float3(0.72, 0.015, -0.207), 0.0015, 0.0, 3u);
        float3 p12 = p - float3(0.1, 0.06, 0.35);
        Frame f13 = rotated(p12, float3(0.0, 0.0, 1.0), 80.0);
        R v14 = sdfCylinder<R>(f13.p, 0.05, 0.3, 0.01, 2u);
        R v15 = sdfPlane<R>(f13.p, float3(0.0, -1.0, 0.0), -0.29, 2u);
        R v16 = R.opIntersect(v14, v15);
        R v17 = onion(v16, 0.003);
        float3 p18 = f13.p - float3(0.0, -0.3, 0.0);
        Frame f19 = rotated(p18, float3(0.0, 1.0, 0.0), 0.0);
        Frame f20 = rotated(f19.p, float3(0.0, 0.0, 1.0), -6.0);
        R v21 = sdfCylinder<R>(f20.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f22 = repeatedPolar(f20.p, 3);
        float3 p23 = f22.p - float3(0.006, 0.7, 0.0);
        R v24 = sdfBox<R>(p23, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v25 = f22.apply(v24);
        R v26 = R.opUnion(v21, v25);
        R v27 = f20.apply(v26);
        R v28 = f19.apply(v27);
        Frame f29 = rotated(p18, float3(0.0, 1.0, 0.0), 72.0);
        Frame f30 = rotated(f29.p, float3(0.0, 0.0, 1.0), -6.0);
        R v31 = sdfCylinder<R>(f30.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f32 = repeatedPolar(f30.p, 3);
        float3 p33 = f32.p - float3(0.006, 0.7, 0.0);
        R v34 = sdfBox<R>(p33, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v35 = f32.apply(v34);
        R v36 = R.opUnion(v31, v35);
        R v37 = f30.apply(v36);
        R v38 = f29.apply(v37);
        Frame f39 = rotated(p18, float3(0.0, 1.0, 0.0), 144.0);
        Frame f40 = rotated(f39.p, float3(0.0, 0.0, 1.0), -6.0);
        R v41 = sdfCylinder<R>(f40.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f42 = repeatedPolar(f40.p, 3);
        float3 p43 = f42.p - float3(0.006, 0.7, 0.0);
        R v44 = sdfBox<R>(p43, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v45 = f42.apply(v44);
        R v46 = R.opUnion(v41, v45);
        R v47 = f40.apply(v46);
        R v48 = f39.apply(v47);
        Frame f49 = rotated(p18, float3(0.0, 1.0, 0.0), 216.0);
        Frame f50 = rotated(f49.p, float3(0.0, 0.0, 1.0), -6.0);
        R v51 = sdfCylinder<R>(f50.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f52 = repeatedPolar(f50.p, 3);
        float3 p53 = f52.p - float3(0.006, 0.7, 0.0);
        R v54 = sdfBox<R>(p53, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v55 = f52.apply(v54);
        R v56 = R.opUnion(v51, v55);
        R v57 = f50.apply(v56);
        R v58 = f49.apply(v57);
        Frame f59 = rotated(p18, float3(0.0, 1.0, 0.0), 288.0);
        Frame f60 = rotated(f59.p, float3(0.0, 0.0, 1.0), -6.0);
        R v61 = sdfCylinder<R>(f60.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f62 = repeatedPolar(f60.p, 3);
        float3 p63 = f62.p - float3(0.006, 0.7, 0.0);
        R v64 = sdfBox<R>(p63, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v65 = f62.apply(v64);
        R v66 = R.opUnion(v61, v65);
        R v67 = f60.apply(v66);
        R v68 = f59.apply(v67);
        R v69 = R.opUnion(v28, v38);
        R v70 = R.opUnion(v69, v48);
        R v71 = R.opUnion(v70, v58);
        R v72 = R.opUnion(v71, v68);
        R v73 = R.opUnion(v17, v72);
        R v74 = f13.apply(v73);
        R v75 = R.opUnion(v8, v10);
        R v76 = R.opUnion(v75, v11);
        R v77 = R.opUnion(v76, v74);
        return v77;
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
