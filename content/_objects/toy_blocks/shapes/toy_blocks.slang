// Generated from toy_blocks.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "red" 2 "white" 3 "yellow" 4 "blue" 5 "green" 6 "orange" 7 "violet" (0 unused).
import sdf;

public struct SlimeToyBlocks : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b1 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b2 = b1.grown(float3(0.002));
        Aabb b3 = Aabb(float3(b2.lo.xy, -0.0015), float3(b2.hi.xy, 0.0015));
        Aabb b4 = b3.moved(float3(0.0, 0.0, 0.031));
        Aabb b5 = b0.join(b4);
        Aabb b6 = b5.turned(rotationAbout(float3(0.0, 1.0, 0.0), -10.5));
        Aabb b7 = b6.moved(float3(-0.0975, 0.03, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b9 = Aabb(float3(-0.61 * 0.02, 0.0, 0.0), float3(0.61 * 0.02, 1.11 * 0.02, 0.0));
        Aabb b10 = b9.grown(float3(0.002));
        Aabb b11 = Aabb(float3(b10.lo.xy, -0.0015), float3(b10.hi.xy, 0.0015));
        Aabb b12 = b11.moved(float3(0.0, 0.0, 0.031));
        Aabb b13 = b8.join(b12);
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), -3.5));
        Aabb b15 = b14.moved(float3(-0.0325, 0.03, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b17 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b18 = b17.grown(float3(0.002));
        Aabb b19 = Aabb(float3(b18.lo.xy, -0.0015), float3(b18.hi.xy, 0.0015));
        Aabb b20 = b19.moved(float3(0.0, 0.0, 0.031));
        Aabb b21 = b16.join(b20);
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 3.5));
        Aabb b23 = b22.moved(float3(0.0325, 0.03, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b25 = Aabb.centered(float3(0.0), float3(float2(0.016), 0.0));
        Aabb b26 = b25.grown(float3(0.002));
        Aabb b27 = Aabb(float3(b26.lo.xy, -0.0015), float3(b26.hi.xy, 0.0015));
        Aabb b28 = b27.moved(float3(0.0, 0.0, 0.031));
        Aabb b29 = b24.join(b28);
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 1.0, 0.0), 10.5));
        Aabb b31 = b30.moved(float3(0.0975, 0.03, 0.0));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b33 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b34 = b33.grown(float3(0.002));
        Aabb b35 = Aabb(float3(b34.lo.xy, -0.0015), float3(b34.hi.xy, 0.0015));
        Aabb b36 = b35.moved(float3(0.0, 0.0, 0.031));
        Aabb b37 = b32.join(b36);
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 1.0, 0.0), 10.0));
        Aabb b39 = b38.moved(float3(-0.035, 0.09, 0.0));
        Aabb b40 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b41 = Aabb(float3(-0.61 * 0.02, 0.0, 0.0), float3(0.61 * 0.02, 1.11 * 0.02, 0.0));
        Aabb b42 = b41.grown(float3(0.002));
        Aabb b43 = Aabb(float3(b42.lo.xy, -0.0015), float3(b42.hi.xy, 0.0015));
        Aabb b44 = b43.moved(float3(0.0, 0.0, 0.031));
        Aabb b45 = b40.join(b44);
        Aabb b46 = b45.turned(rotationAbout(float3(0.0, 1.0, 0.0), -8.0));
        Aabb b47 = b46.moved(float3(0.035, 0.09, 0.0));
        Aabb b48 = Aabb.centered(float3(0.0), float3(0.03, 0.03, 0.03));
        Aabb b49 = Aabb.centered(float3(0.0), float3(float2(0.02), 0.0));
        Aabb b50 = b49.grown(float3(0.002));
        Aabb b51 = Aabb(float3(b50.lo.xy, -0.0015), float3(b50.hi.xy, 0.0015));
        Aabb b52 = b51.moved(float3(0.0, 0.0, 0.031));
        Aabb b53 = b48.join(b52);
        Aabb b54 = b53.turned(rotationAbout(float3(0.0, 1.0, 0.0), 25.0));
        Aabb b55 = b54.moved(float3(0.005, 0.15, 0.0));
        Aabb b56 = b7.join(b15);
        Aabb b57 = b56.join(b23);
        Aabb b58 = b57.join(b31);
        Aabb b59 = b58.join(b39);
        Aabb b60 = b59.join(b47);
        Aabb b61 = b60.join(b55);
        return b61;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.0975, 0.03, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), -10.5);
        R v2 = sdfBox<R>(f1.p, float3(0.03, 0.03, 0.03), 0.006, 1u);
        float3 p3 = f1.p - float3(0.0, 0.0, 0.031);
        Extrusion e4 = extruded(p3, 0.0015);
        R v5 = sdfStar<R>(e4.p, 0.02, 0.009, uint(5), 2u);
        R v6 = rounded(v5, 0.002);
        R v7 = e4.apply(v6);
        R v8 = R.opUnion(v2, v7);
        R v9 = f1.apply(v8);
        float3 p10 = p - float3(-0.0325, 0.03, 0.0);
        Frame f11 = rotated(p10, float3(0.0, 1.0, 0.0), -3.5);
        R v12 = sdfBox<R>(f11.p, float3(0.03, 0.03, 0.03), 0.006, 3u);
        float3 p13 = f11.p - float3(0.0, 0.0, 0.031);
        Extrusion e14 = extruded(p13, 0.0015);
        R v15 = sdfHeart<R>(e14.p, 0.02, 2u);
        R v16 = rounded(v15, 0.002);
        R v17 = e14.apply(v16);
        R v18 = R.opUnion(v12, v17);
        R v19 = f11.apply(v18);
        float3 p20 = p - float3(0.0325, 0.03, 0.0);
        Frame f21 = rotated(p20, float3(0.0, 1.0, 0.0), 3.5);
        R v22 = sdfBox<R>(f21.p, float3(0.03, 0.03, 0.03), 0.006, 4u);
        float3 p23 = f21.p - float3(0.0, 0.0, 0.031);
        Extrusion e24 = extruded(p23, 0.0015);
        R v25 = sdfMoon<R>(e24.p, 0.02, 0.017, 0.01, 2u);
        R v26 = rounded(v25, 0.002);
        R v27 = e24.apply(v26);
        R v28 = R.opUnion(v22, v27);
        R v29 = f21.apply(v28);
        float3 p30 = p - float3(0.0975, 0.03, 0.0);
        Frame f31 = rotated(p30, float3(0.0, 1.0, 0.0), 10.5);
        R v32 = sdfBox<R>(f31.p, float3(0.03, 0.03, 0.03), 0.006, 5u);
        float3 p33 = f31.p - float3(0.0, 0.0, 0.031);
        Extrusion e34 = extruded(p33, 0.0015);
        R v35 = sdfCross<R>(e34.p, float2(0.016, 0.005), 2u);
        R v36 = rounded(v35, 0.002);
        R v37 = e34.apply(v36);
        R v38 = R.opUnion(v32, v37);
        R v39 = f31.apply(v38);
        float3 p40 = p - float3(-0.035, 0.09, 0.0);
        Frame f41 = rotated(p40, float3(0.0, 1.0, 0.0), 10.0);
        R v42 = sdfBox<R>(f41.p, float3(0.03, 0.03, 0.03), 0.006, 6u);
        float3 p43 = f41.p - float3(0.0, 0.0, 0.031);
        Extrusion e44 = extruded(p43, 0.0015);
        R v45 = sdfStar<R>(e44.p, 0.02, 0.009, uint(5), 2u);
        R v46 = rounded(v45, 0.002);
        R v47 = e44.apply(v46);
        R v48 = R.opUnion(v42, v47);
        R v49 = f41.apply(v48);
        float3 p50 = p - float3(0.035, 0.09, 0.0);
        Frame f51 = rotated(p50, float3(0.0, 1.0, 0.0), -8.0);
        R v52 = sdfBox<R>(f51.p, float3(0.03, 0.03, 0.03), 0.006, 7u);
        float3 p53 = f51.p - float3(0.0, 0.0, 0.031);
        Extrusion e54 = extruded(p53, 0.0015);
        R v55 = sdfHeart<R>(e54.p, 0.02, 2u);
        R v56 = rounded(v55, 0.002);
        R v57 = e54.apply(v56);
        R v58 = R.opUnion(v52, v57);
        R v59 = f51.apply(v58);
        float3 p60 = p - float3(0.005, 0.15, 0.0);
        Frame f61 = rotated(p60, float3(0.0, 1.0, 0.0), 25.0);
        R v62 = sdfBox<R>(f61.p, float3(0.03, 0.03, 0.03), 0.006, 4u);
        float3 p63 = f61.p - float3(0.0, 0.0, 0.031);
        Extrusion e64 = extruded(p63, 0.0015);
        R v65 = sdfMoon<R>(e64.p, 0.02, 0.017, 0.01, 2u);
        R v66 = rounded(v65, 0.002);
        R v67 = e64.apply(v66);
        R v68 = R.opUnion(v62, v67);
        R v69 = f61.apply(v68);
        R v70 = R.opUnion(v9, v19);
        R v71 = R.opUnion(v70, v29);
        R v72 = R.opUnion(v71, v39);
        R v73 = R.opUnion(v72, v49);
        R v74 = R.opUnion(v73, v59);
        R v75 = R.opUnion(v74, v69);
        return v75;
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
