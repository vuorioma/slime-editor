// Generated from terracotta_pots.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "clay" 2 "soil" 3 "leaf" (0 unused).
import sdf;

public struct SlimeTerracottaPots : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.1, 0.016, 0.1));
        Aabb b4 = b3.moved(float3(0.0, 0.168, 0.0));
        Aabb b5 = b2.join(b4);
        Aabb b6 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)));
        float r7 = max(abs(b6.lo.x + 0.0), abs(b6.hi.x + 0.0));
        Aabb b8 = Aabb(float3(-r7, b6.lo.y, -r7), float3(r7, b6.hi.y, r7));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.1, 0.016, 0.1));
        Aabb b10 = b9.moved(float3(0.0, 0.168, 0.0));
        Aabb b11 = b8.join(b10);
        Aabb b12 = b11.moved(float3(0.0, 0.04, 0.0));
        Aabb b13 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.066, 0.0), 0.0)), float3(float2(0.084, 0.16), 0.0)), float3(float2(0.0, 0.16), 0.0)));
        float r14 = max(abs(b13.lo.x + 0.0), abs(b13.hi.x + 0.0));
        Aabb b15 = Aabb(float3(-r14, b13.lo.y, -r14), float3(r14, b13.hi.y, r14));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.1, 0.016, 0.1));
        Aabb b17 = b16.moved(float3(0.0, 0.168, 0.0));
        Aabb b18 = b15.join(b17);
        Aabb b19 = b18.moved(float3(0.0, 0.08, 0.0));
        Aabb b20 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.0462, 0.0), 0.0)), float3(float2(0.0588, 0.112), 0.0)), float3(float2(0.0, 0.112), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.0462, 0.0), 0.0)), float3(float2(0.0588, 0.112), 0.0)), float3(float2(0.0, 0.112), 0.0)));
        float r21 = max(abs(b20.lo.x + 0.0), abs(b20.hi.x + 0.0));
        Aabb b22 = Aabb(float3(-r21, b20.lo.y, -r21), float3(r21, b20.hi.y, r21));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.07, 0.0112, 0.07));
        Aabb b24 = b23.moved(float3(0.0, 0.1176, 0.0));
        Aabb b25 = b22.join(b24);
        Aabb b26 = b25.moved(float3(0.0, -0.07, 0.0));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b28 = b27.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b29 = b28.moved(float3(0.28, 0.07, 0.05));
        Aabb b30 = Aabb(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.0528, 0.0), 0.0)), float3(float2(0.0672, 0.128), 0.0)), float3(float2(0.0, 0.128), 0.0)), max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.0528, 0.0), 0.0)), float3(float2(0.0672, 0.128), 0.0)), float3(float2(0.0, 0.128), 0.0)));
        float r31 = max(abs(b30.lo.x + 0.0), abs(b30.hi.x + 0.0));
        Aabb b32 = Aabb(float3(-r31, b30.lo.y, -r31), float3(r31, b30.hi.y, r31));
        Aabb b33 = Aabb.centered(float3(0.0), float3(0.08, 0.0128, 0.08));
        Aabb b34 = b33.moved(float3(0.0, 0.1344, 0.0));
        Aabb b35 = b32.join(b34);
        Aabb b36 = b35.moved(float3(-0.24, 0.0, 0.1));
        Aabb b37 = b5.join(b12);
        Aabb b38 = b37.join(b19);
        Aabb b39 = b38.join(b29);
        Aabb b40 = b39.join(b36);
        Aabb b41 = Aabb.centered(float3(0.0), float3(0.065, 0.005, 0.065));
        Aabb b42 = b41.grown(float3(abs(0.002)));
        Aabb b43 = b42.moved(float3(-0.24, 0.12, 0.1));
        Aabb b44 = Aabb.around(float3(-0.24, 0.12, 0.1), float3(-0.24, 0.18, 0.1), 0.002);
        Aabb b45 = Aabb.centered(float3(0.0), float3(float2(0.0075, 0.015), 0.0));
        Aabb b46 = Aabb(float3(b45.lo.xy, -5e-04), float3(b45.hi.xy, 5e-04));
        Aabb b47 = b46.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b48 = b47.turned(rotationAbout(float3(0.0, 0.0, 1.0), -60.0));
        Aabb b49 = b48.moved(float3(0.015, 0.0, 0.0));
        Aabb b50 = b49.mirrored(true, false, false);
        Aabb b51 = b50.moved(float3(-0.24, 0.18, 0.1));
        Aabb b52 = b44.join(b51);
        Aabb b53 = b40.join(b43);
        Aabb b54 = b53.join(b52);
        return b54;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[4] = { float2(0.0, 0.0), float2(0.066, 0.0), float2(0.084, 0.16), float2(0.0, 0.16) };
        R v2 = sdfPolygon<R, 4>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.168, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.1, 0.016, 0.004, 1u);
        R v6 = R.opUnion(v3, v5);
        Frame f7 = revolved(p, 0.0);
        float2 corners8[4] = { float2(0.0, 0.006), float2(0.058, 0.006), float2(0.084, 0.19), float2(0.0, 0.19) };
        R v9 = sdfPolygon<R, 4>(f7.p, corners8, 1u);
        R v10 = f7.apply(v9);
        R v11 = R.opSubtract(v6, v10);
        float3 p12 = p - float3(0.0, 0.04, 0.0);
        Frame f13 = revolved(p12, 0.0);
        float2 corners14[4] = { float2(0.0, 0.0), float2(0.066, 0.0), float2(0.084, 0.16), float2(0.0, 0.16) };
        R v15 = sdfPolygon<R, 4>(f13.p, corners14, 1u);
        R v16 = f13.apply(v15);
        float3 p17 = p12 - float3(0.0, 0.168, 0.0);
        R v18 = sdfCylinder<R>(p17, 0.1, 0.016, 0.004, 1u);
        R v19 = R.opUnion(v16, v18);
        Frame f20 = revolved(p12, 0.0);
        float2 corners21[4] = { float2(0.0, 0.006), float2(0.058, 0.006), float2(0.084, 0.19), float2(0.0, 0.19) };
        R v22 = sdfPolygon<R, 4>(f20.p, corners21, 1u);
        R v23 = f20.apply(v22);
        R v24 = R.opSubtract(v19, v23);
        float3 p25 = p - float3(0.0, 0.08, 0.0);
        Frame f26 = revolved(p25, 0.0);
        float2 corners27[4] = { float2(0.0, 0.0), float2(0.066, 0.0), float2(0.084, 0.16), float2(0.0, 0.16) };
        R v28 = sdfPolygon<R, 4>(f26.p, corners27, 1u);
        R v29 = f26.apply(v28);
        float3 p30 = p25 - float3(0.0, 0.168, 0.0);
        R v31 = sdfCylinder<R>(p30, 0.1, 0.016, 0.004, 1u);
        R v32 = R.opUnion(v29, v31);
        Frame f33 = revolved(p25, 0.0);
        float2 corners34[4] = { float2(0.0, 0.006), float2(0.058, 0.006), float2(0.084, 0.19), float2(0.0, 0.19) };
        R v35 = sdfPolygon<R, 4>(f33.p, corners34, 1u);
        R v36 = f33.apply(v35);
        R v37 = R.opSubtract(v32, v36);
        float3 p38 = p - float3(0.28, 0.07, 0.05);
        Frame f39 = rotated(p38, float3(1.0, 0.0, 0.0), 90.0);
        Frame f40 = rotated(f39.p, float3(0.0, 0.0, 1.0), 0.0);
        float3 p41 = f40.p - float3(0.0, -0.07, 0.0);
        Frame f42 = revolved(p41, 0.0);
        float2 corners43[4] = { float2(0.0, 0.0), float2(0.0462, 0.0), float2(0.0588, 0.112), float2(0.0, 0.112) };
        R v44 = sdfPolygon<R, 4>(f42.p, corners43, 1u);
        R v45 = f42.apply(v44);
        float3 p46 = p41 - float3(0.0, 0.1176, 0.0);
        R v47 = sdfCylinder<R>(p46, 0.07, 0.0112, 0.0028, 1u);
        R v48 = R.opUnion(v45, v47);
        Frame f49 = revolved(p41, 0.0);
        float2 corners50[4] = { float2(0.0, 0.006), float2(0.0382, 0.006), float2(0.0564, 0.133), float2(0.0, 0.133) };
        R v51 = sdfPolygon<R, 4>(f49.p, corners50, 1u);
        R v52 = f49.apply(v51);
        R v53 = R.opSubtract(v48, v52);
        R v54 = f40.apply(v53);
        R v55 = f39.apply(v54);
        float3 p56 = p - float3(-0.24, 0.0, 0.1);
        Frame f57 = revolved(p56, 0.0);
        float2 corners58[4] = { float2(0.0, 0.0), float2(0.0528, 0.0), float2(0.0672, 0.128), float2(0.0, 0.128) };
        R v59 = sdfPolygon<R, 4>(f57.p, corners58, 1u);
        R v60 = f57.apply(v59);
        float3 p61 = p56 - float3(0.0, 0.1344, 0.0);
        R v62 = sdfCylinder<R>(p61, 0.08, 0.0128, 0.0032, 1u);
        R v63 = R.opUnion(v60, v62);
        Frame f64 = revolved(p56, 0.0);
        float2 corners65[4] = { float2(0.0, 0.006), float2(0.0448, 0.006), float2(0.0656, 0.152), float2(0.0, 0.152) };
        R v66 = sdfPolygon<R, 4>(f64.p, corners65, 1u);
        R v67 = f64.apply(v66);
        R v68 = R.opSubtract(v63, v67);
        R v69 = R.opUnion(v11, v24);
        R v70 = R.opUnion(v69, v37);
        R v71 = R.opUnion(v70, v55);
        R v72 = R.opUnion(v71, v68);
        float3 p73 = p - float3(-0.24, 0.12, 0.1);
        R v74 = sdfCylinder<R>(p73, 0.065, 0.005, 0.0, 2u);
        R v75 = withNoise3(v74, p73, 0.002, 50.0, 1, noise3Factor(0.002, 50.0, 1));
        R v76 = sdfCylinder<R>(p, float3(-0.24, 0.12, 0.1), float3(-0.24, 0.18, 0.1), 0.002, 0.0, 3u);
        float3 p77 = p - float3(-0.24, 0.18, 0.1);
        Frame f78 = mirrorAcross(p77, float3(1.0, 0.0, 0.0));
        float3 p79 = f78.p - float3(0.015, 0.0, 0.0);
        Frame f80 = rotated(p79, float3(0.0, 0.0, 1.0), -60.0);
        Frame f81 = rotated(f80.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e82 = extruded(f81.p, 5e-04);
        R v83 = sdfLens<R>(e82.p, 0.0075, 0.015, 3u);
        R v84 = e82.apply(v83);
        R v85 = f81.apply(v84);
        R v86 = f80.apply(v85);
        R v87 = f78.apply(v86);
        R v88 = R.opUnion(v76, v87);
        R v89 = R.opUnion(v72, v75);
        R v90 = R.opUnion(v89, v88);
        return v90;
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
