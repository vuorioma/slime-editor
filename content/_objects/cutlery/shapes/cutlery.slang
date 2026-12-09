// Generated from cutlery.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "steel" 2 "handle" (0 unused).
import sdf;

public struct SlimeCutlery : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(float3(float2(-0.008, 0.0), 0.0), float3(float2(0.011, 0.0), 0.0)), float3(float2(0.011, 0.08), 0.0)), float3(float2(0.006, 0.11), 0.0)), float3(float2(-0.008, 0.128), 0.0)), max(max(max(max(float3(float2(-0.008, 0.0), 0.0), float3(float2(0.011, 0.0), 0.0)), float3(float2(0.011, 0.08), 0.0)), float3(float2(0.006, 0.11), 0.0)), float3(float2(-0.008, 0.128), 0.0)));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.001), float3(b0.hi.xy, 0.001));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.002, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.009, 0.003, 0.006));
        Aabb b5 = b4.moved(float3(0.0015, 0.004, -0.004));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.009, 0.006, 0.045));
        Aabb b8 = b7.moved(float3(0.0015, 0.006, -0.055));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.0025, 0.001, 0.0025));
        Aabb b10 = b9.grown(float3(0.0, 0.0, 0.05) * (float3(1.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b11 = b10.moved(float3(0.0015, 0.012, -0.055));
        Aabb b12 = b6.join(b8);
        Aabb b13 = b12.join(b11);
        Aabb b14 = b13.moved(float3(-0.05, 0.0, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.0011, 0.0015, 0.02));
        Aabb b16 = b15.grown(float3(0.0055, 0.0, 0.0) * (float3(4.0, 1.0, 1.0) - 1.0) * 0.5);
        Aabb b17 = b16.moved(float3(0.0, 0.002, 0.075));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.012, 0.0015, 0.0075));
        Aabb b19 = b18.moved(float3(0.0, 0.002, 0.05));
        Aabb b20 = Aabb.centered(float3(0.0), float3(float2(max(0.004, 0.012), 0.015), 0.0));
        Aabb b21 = Aabb(float3(b20.lo.xy, -0.0015), float3(b20.hi.xy, 0.0015));
        Aabb b22 = b21.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b23 = b22.moved(float3(0.0, 0.002, 0.03));
        Aabb b24 = Aabb.centered(float3(0.0), float3(float2(max(0.01, 0.004), 0.055), 0.0));
        Aabb b25 = Aabb(float3(b24.lo.xy, -0.002), float3(b24.hi.xy, 0.002));
        Aabb b26 = b25.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b27 = b26.moved(float3(0.0, 0.003, -0.04));
        Aabb b28 = b17.join(b19);
        Aabb b29 = b28.join(b23);
        Aabb b30 = b29.join(b27);
        Aabb b31 = Aabb.centered(float3(0.0), float3(0.021, 0.008, 0.032));
        Aabb b32 = b31.grown(float3(0.00075));
        Aabb b33 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b34 = overlap(b32, b33);
        Aabb b35 = b34.moved(float3(0.0, 0.009, 0.055));
        Aabb b36 = Aabb.centered(float3(0.0), float3(float2(max(0.006, 0.0035), 0.025), 0.0));
        Aabb b37 = Aabb(float3(b36.lo.xy, -0.0015), float3(b36.hi.xy, 0.0015));
        Aabb b38 = b37.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b39 = b38.moved(float3(0.0, 0.008, 0.0));
        Aabb b40 = Aabb.centered(float3(0.0), float3(float2(max(0.011, 0.006), 0.035), 0.0));
        Aabb b41 = Aabb(float3(b40.lo.xy, -0.002), float3(b40.hi.xy, 0.002));
        Aabb b42 = b41.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b43 = b42.moved(float3(0.0, 0.008, -0.06));
        Aabb b44 = b35.join(b39);
        Aabb b45 = b44.join(b43);
        Aabb b46 = b45.moved(float3(0.05, 0.0, 0.0));
        Aabb b47 = b14.join(b30);
        Aabb b48 = b47.join(b46);
        Aabb b49 = b48.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        return b49;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = rotated(p, float3(0.0, 1.0, 0.0), 90.0);
        float3 p1 = f0.p - float3(-0.05, 0.0, 0.0);
        float3 p2 = p1 - float3(0.0, 0.002, 0.0);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e4 = extruded(f3.p, 0.001);
        float2 corners5[5] = { float2(-0.008, 0.0), float2(0.011, 0.0), float2(0.011, 0.08), float2(0.006, 0.11), float2(-0.008, 0.128) };
        R v6 = sdfPolygon<R, 5>(e4.p, corners5, 1u);
        R v7 = e4.apply(v6);
        R v8 = f3.apply(v7);
        float3 p9 = p1 - float3(0.0015, 0.004, -0.004);
        R v10 = sdfBox<R>(p9, float3(0.009, 0.003, 0.006), 0.002, 1u);
        R v11 = R.opUnion(v8, v10);
        float3 p12 = p1 - float3(0.0015, 0.006, -0.055);
        R v13 = sdfBox<R>(p12, float3(0.009, 0.006, 0.045), 0.005, 2u);
        float3 p14 = p1 - float3(0.0015, 0.012, -0.055);
        float3 p15 = repeatCentered(p14, float3(0.0, 0.0, 0.05), float3(1.0, 1.0, 2.0));
        R v16 = sdfCylinder<R>(p15, 0.0025, 0.001, 0.0, 1u);
        R v17 = R.opUnion(v11, v13);
        R v18 = R.opUnion(v17, v16);
        float3 p19 = f0.p - float3(0.0, 0.002, 0.075);
        float3 p20 = repeatCentered(p19, float3(0.0055, 0.0, 0.0), float3(4.0, 1.0, 1.0));
        R v21 = sdfBox<R>(p20, float3(0.0011, 0.0015, 0.02), 0.001, 1u);
        float3 p22 = f0.p - float3(0.0, 0.002, 0.05);
        R v23 = sdfBox<R>(p22, float3(0.012, 0.0015, 0.0075), 0.0012, 1u);
        float3 p24 = f0.p - float3(0.0, 0.002, 0.03);
        Frame f25 = rotated(p24, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e26 = extruded(f25.p, 0.0015);
        R v27 = sdfIsoscelesTrapezoid<R>(e26.p, 0.004, 0.012, 0.015, 1u);
        R v28 = e26.apply(v27);
        R v29 = f25.apply(v28);
        float3 p30 = f0.p - float3(0.0, 0.003, -0.04);
        Frame f31 = rotated(p30, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e32 = extruded(f31.p, 0.002);
        R v33 = sdfIsoscelesTrapezoid<R>(e32.p, 0.01, 0.004, 0.055, 1u);
        R v34 = e32.apply(v33);
        R v35 = f31.apply(v34);
        R v36 = R.opUnion(v21, v23);
        R v37 = R.opUnion(v36, v29);
        R v38 = R.opUnion(v37, v35);
        float3 p39 = f0.p - float3(0.05, 0.0, 0.0);
        float3 p40 = p39 - float3(0.0, 0.009, 0.055);
        R v41 = sdfEllipsoid<R>(p40, float3(0.021, 0.008, 0.032), 1u);
        R v42 = onion(v41, 0.00075);
        R v43 = sdfPlane<R>(p40, float3(0.0, 1.0, 0.0), 0.0, 1u);
        R v44 = R.opIntersect(v42, v43);
        float3 p45 = p39 - float3(0.0, 0.008, 0.0);
        Frame f46 = rotated(p45, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e47 = extruded(f46.p, 0.0015);
        R v48 = sdfIsoscelesTrapezoid<R>(e47.p, 0.006, 0.0035, 0.025, 1u);
        R v49 = e47.apply(v48);
        R v50 = f46.apply(v49);
        float3 p51 = p39 - float3(0.0, 0.008, -0.06);
        Frame f52 = rotated(p51, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e53 = extruded(f52.p, 0.002);
        R v54 = sdfIsoscelesTrapezoid<R>(e53.p, 0.011, 0.006, 0.035, 1u);
        R v55 = e53.apply(v54);
        R v56 = f52.apply(v55);
        R v57 = R.opUnion(v44, v50);
        R v58 = R.opUnion(v57, v56);
        R v59 = R.opUnion(v18, v38);
        R v60 = R.opUnion(v59, v58);
        R v61 = f0.apply(v60);
        return v61;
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
