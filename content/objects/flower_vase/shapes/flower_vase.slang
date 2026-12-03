// Generated from flower_vase.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "glaze" 2 "stem" 3 "petal" 4 "center" (0 unused).
import sdf;

public struct SealFlowerVase : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(min(min(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.075, 0.06), 0.0)), float3(float2(0.07, 0.14), 0.0)), float3(float2(0.035, 0.2), 0.0)), float3(float2(0.032, 0.23), 0.0)), float3(float2(0.045, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)), max(max(max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.05, 0.0), 0.0)), float3(float2(0.075, 0.06), 0.0)), float3(float2(0.07, 0.14), 0.0)), float3(float2(0.035, 0.2), 0.0)), float3(float2(0.032, 0.23), 0.0)), float3(float2(0.045, 0.25), 0.0)), float3(float2(0.0, 0.25), 0.0)));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = Aabb(min(min(float3(0.0, 0.18, 0.0), float3(0.0, 0.35, 0.0)), float3(0.0, 0.5, 0.0)), max(max(float3(0.0, 0.18, 0.0), float3(0.0, 0.35, 0.0)), float3(0.0, 0.5, 0.0))).grown(float3(max(0.004, 0.003)));
        Aabb b4 = Aabb(min(min(float3(0.01, 0.18, 0.0), float3(0.06, 0.33, 0.0)), float3(0.14, 0.42, 0.03)), max(max(float3(0.01, 0.18, 0.0), float3(0.06, 0.33, 0.0)), float3(0.14, 0.42, 0.03))).grown(float3(max(0.004, 0.003)));
        Aabb b5 = Aabb(min(min(float3(-0.01, 0.18, 0.0), float3(-0.05, 0.32, 0.02)), float3(-0.13, 0.4, 0.05)), max(max(float3(-0.01, 0.18, 0.0), float3(-0.05, 0.32, 0.02)), float3(-0.13, 0.4, 0.05))).grown(float3(max(0.004, 0.003)));
        Aabb b6 = Aabb(min(min(float3(0.0, 0.18, 0.01), float3(0.02, 0.32, 0.07)), float3(0.05, 0.45, 0.12)), max(max(float3(0.0, 0.18, 0.01), float3(0.02, 0.32, 0.07)), float3(0.05, 0.45, 0.12))).grown(float3(max(0.004, 0.003)));
        Aabb b7 = Aabb(min(min(float3(0.0, 0.18, -0.01), float3(-0.02, 0.33, -0.06)), float3(-0.04, 0.46, -0.13)), max(max(float3(0.0, 0.18, -0.01), float3(-0.02, 0.33, -0.06)), float3(-0.04, 0.46, -0.13))).grown(float3(max(0.004, 0.003)));
        Aabb b8 = b3.join(b4);
        Aabb b9 = b8.join(b5);
        Aabb b10 = b9.join(b6);
        Aabb b11 = b10.join(b7);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 0.25, 0.6), b12.hi * float3(1.0, 0.25, 0.6)), max(b12.lo * float3(1.0, 0.25, 0.6), b12.hi * float3(1.0, 0.25, 0.6)));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b15 = b14.moved(float3(0.028, 0.0, 0.0));
        Aabb b16 = b15.aroundY();
        Aabb b17 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b18 = b17.moved(float3(0.0, 0.006, 0.0));
        Aabb b19 = b16.join(b18);
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), 0.0));
        Aabb b21 = b20.moved(float3(0.0, 0.5, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b23 = Aabb(min(b22.lo * float3(1.0, 0.25, 0.6), b22.hi * float3(1.0, 0.25, 0.6)), max(b22.lo * float3(1.0, 0.25, 0.6), b22.hi * float3(1.0, 0.25, 0.6)));
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b25 = b24.moved(float3(0.028, 0.0, 0.0));
        Aabb b26 = b25.aroundY();
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b28 = b27.moved(float3(0.0, 0.006, 0.0));
        Aabb b29 = b26.join(b28);
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 0.0, 1.0), -35.0));
        Aabb b31 = b30.moved(float3(0.14, 0.42, 0.03));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b33 = Aabb(min(b32.lo * float3(1.0, 0.25, 0.6), b32.hi * float3(1.0, 0.25, 0.6)), max(b32.lo * float3(1.0, 0.25, 0.6), b32.hi * float3(1.0, 0.25, 0.6)));
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b35 = b34.moved(float3(0.028, 0.0, 0.0));
        Aabb b36 = b35.aroundY();
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b38 = b37.moved(float3(0.0, 0.006, 0.0));
        Aabb b39 = b36.join(b38);
        Aabb b40 = b39.turned(rotationAbout(float3(0.0, 0.0, 1.0), 35.0));
        Aabb b41 = b40.moved(float3(-0.13, 0.4, 0.05));
        Aabb b42 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b43 = Aabb(min(b42.lo * float3(1.0, 0.25, 0.6), b42.hi * float3(1.0, 0.25, 0.6)), max(b42.lo * float3(1.0, 0.25, 0.6), b42.hi * float3(1.0, 0.25, 0.6)));
        Aabb b44 = b43.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b45 = b44.moved(float3(0.028, 0.0, 0.0));
        Aabb b46 = b45.aroundY();
        Aabb b47 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b48 = b47.moved(float3(0.0, 0.006, 0.0));
        Aabb b49 = b46.join(b48);
        Aabb b50 = b49.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b51 = b50.moved(float3(0.13, 0.45, 0.0));
        Aabb b52 = b51.turned(rotationAbout(float3(0.0, 1.0, 0.0), -70.0));
        Aabb b53 = Aabb.centered(float3(0.0), float3(0.026));
        Aabb b54 = Aabb(min(b53.lo * float3(1.0, 0.25, 0.6), b53.hi * float3(1.0, 0.25, 0.6)), max(b53.lo * float3(1.0, 0.25, 0.6), b53.hi * float3(1.0, 0.25, 0.6)));
        Aabb b55 = b54.turned(rotationAbout(float3(0.0, 0.0, 1.0), 12.0));
        Aabb b56 = b55.moved(float3(0.028, 0.0, 0.0));
        Aabb b57 = b56.aroundY();
        Aabb b58 = Aabb.centered(float3(0.0), float3(0.011));
        Aabb b59 = b58.moved(float3(0.0, 0.006, 0.0));
        Aabb b60 = b57.join(b59);
        Aabb b61 = b60.turned(rotationAbout(float3(0.0, 0.0, 1.0), -30.0));
        Aabb b62 = b61.moved(float3(0.13, 0.46, 0.0));
        Aabb b63 = b62.turned(rotationAbout(float3(0.0, 1.0, 0.0), 110.0));
        Aabb b64 = b2.join(b11);
        Aabb b65 = b64.join(b21);
        Aabb b66 = b65.join(b31);
        Aabb b67 = b66.join(b41);
        Aabb b68 = b67.join(b52);
        Aabb b69 = b68.join(b63);
        return b69;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = revolved(p, 0.0);
        float2 corners1[8] = { float2(0.0, 0.0), float2(0.05, 0.0), float2(0.075, 0.06), float2(0.07, 0.14), float2(0.035, 0.2), float2(0.032, 0.23), float2(0.045, 0.25), float2(0.0, 0.25) };
        R v2 = sdfPolygon<R, 8>(f0.p, corners1, 1u);
        R v3 = f0.apply(v2);
        float3 p4 = p - float3(0.0, 0.16, 0.0);
        R v5 = sdfCylinder<R>(p4, 0.03, 0.1, 0.0, 1u);
        R v6 = R.opSubtract(v3, v5);
        R v7 = sdfCurve<R>(p, float3(0.0, 0.18, 0.0), float3(0.0, 0.35, 0.0), float3(0.0, 0.5, 0.0), 0.004, 0.003, 2u);
        R v8 = sdfCurve<R>(p, float3(0.01, 0.18, 0.0), float3(0.06, 0.33, 0.0), float3(0.14, 0.42, 0.03), 0.004, 0.003, 2u);
        R v9 = sdfCurve<R>(p, float3(-0.01, 0.18, 0.0), float3(-0.05, 0.32, 0.02), float3(-0.13, 0.4, 0.05), 0.004, 0.003, 2u);
        R v10 = sdfCurve<R>(p, float3(0.0, 0.18, 0.01), float3(0.02, 0.32, 0.07), float3(0.05, 0.45, 0.12), 0.004, 0.003, 2u);
        R v11 = sdfCurve<R>(p, float3(0.0, 0.18, -0.01), float3(-0.02, 0.33, -0.06), float3(-0.04, 0.46, -0.13), 0.004, 0.003, 2u);
        R v12 = R.opUnion(v7, v8);
        R v13 = R.opUnion(v12, v9);
        R v14 = R.opUnion(v13, v10);
        R v15 = R.opUnion(v14, v11);
        float3 p16 = p - float3(0.0, 0.5, 0.0);
        Frame f17 = rotated(p16, float3(0.0, 0.0, 1.0), 0.0);
        Frame f18 = repeatedPolar(f17.p, 5);
        float3 p19 = f18.p - float3(0.028, 0.0, 0.0);
        Frame f20 = rotated(p19, float3(0.0, 0.0, 1.0), 12.0);
        Frame f21 = scaledUneven(f20.p, float3(1.0, 0.25, 0.6));
        R v22 = sdfSphere<R>(f21.p, 0.026, 3u);
        R v23 = f21.apply(v22);
        R v24 = f20.apply(v23);
        R v25 = f18.apply(v24);
        float3 p26 = f17.p - float3(0.0, 0.006, 0.0);
        R v27 = sdfSphere<R>(p26, 0.011, 4u);
        R v28 = R.opUnion(v25, v27);
        R v29 = f17.apply(v28);
        float3 p30 = p - float3(0.14, 0.42, 0.03);
        Frame f31 = rotated(p30, float3(0.0, 0.0, 1.0), -35.0);
        Frame f32 = repeatedPolar(f31.p, 5);
        float3 p33 = f32.p - float3(0.028, 0.0, 0.0);
        Frame f34 = rotated(p33, float3(0.0, 0.0, 1.0), 12.0);
        Frame f35 = scaledUneven(f34.p, float3(1.0, 0.25, 0.6));
        R v36 = sdfSphere<R>(f35.p, 0.026, 3u);
        R v37 = f35.apply(v36);
        R v38 = f34.apply(v37);
        R v39 = f32.apply(v38);
        float3 p40 = f31.p - float3(0.0, 0.006, 0.0);
        R v41 = sdfSphere<R>(p40, 0.011, 4u);
        R v42 = R.opUnion(v39, v41);
        R v43 = f31.apply(v42);
        float3 p44 = p - float3(-0.13, 0.4, 0.05);
        Frame f45 = rotated(p44, float3(0.0, 0.0, 1.0), 35.0);
        Frame f46 = repeatedPolar(f45.p, 5);
        float3 p47 = f46.p - float3(0.028, 0.0, 0.0);
        Frame f48 = rotated(p47, float3(0.0, 0.0, 1.0), 12.0);
        Frame f49 = scaledUneven(f48.p, float3(1.0, 0.25, 0.6));
        R v50 = sdfSphere<R>(f49.p, 0.026, 3u);
        R v51 = f49.apply(v50);
        R v52 = f48.apply(v51);
        R v53 = f46.apply(v52);
        float3 p54 = f45.p - float3(0.0, 0.006, 0.0);
        R v55 = sdfSphere<R>(p54, 0.011, 4u);
        R v56 = R.opUnion(v53, v55);
        R v57 = f45.apply(v56);
        Frame f58 = rotated(p, float3(0.0, 1.0, 0.0), -70.0);
        float3 p59 = f58.p - float3(0.13, 0.45, 0.0);
        Frame f60 = rotated(p59, float3(0.0, 0.0, 1.0), -30.0);
        Frame f61 = repeatedPolar(f60.p, 5);
        float3 p62 = f61.p - float3(0.028, 0.0, 0.0);
        Frame f63 = rotated(p62, float3(0.0, 0.0, 1.0), 12.0);
        Frame f64 = scaledUneven(f63.p, float3(1.0, 0.25, 0.6));
        R v65 = sdfSphere<R>(f64.p, 0.026, 3u);
        R v66 = f64.apply(v65);
        R v67 = f63.apply(v66);
        R v68 = f61.apply(v67);
        float3 p69 = f60.p - float3(0.0, 0.006, 0.0);
        R v70 = sdfSphere<R>(p69, 0.011, 4u);
        R v71 = R.opUnion(v68, v70);
        R v72 = f60.apply(v71);
        R v73 = f58.apply(v72);
        Frame f74 = rotated(p, float3(0.0, 1.0, 0.0), 110.0);
        float3 p75 = f74.p - float3(0.13, 0.46, 0.0);
        Frame f76 = rotated(p75, float3(0.0, 0.0, 1.0), -30.0);
        Frame f77 = repeatedPolar(f76.p, 5);
        float3 p78 = f77.p - float3(0.028, 0.0, 0.0);
        Frame f79 = rotated(p78, float3(0.0, 0.0, 1.0), 12.0);
        Frame f80 = scaledUneven(f79.p, float3(1.0, 0.25, 0.6));
        R v81 = sdfSphere<R>(f80.p, 0.026, 3u);
        R v82 = f80.apply(v81);
        R v83 = f79.apply(v82);
        R v84 = f77.apply(v83);
        float3 p85 = f76.p - float3(0.0, 0.006, 0.0);
        R v86 = sdfSphere<R>(p85, 0.011, 4u);
        R v87 = R.opUnion(v84, v86);
        R v88 = f76.apply(v87);
        R v89 = f74.apply(v88);
        R v90 = R.opUnion(v6, v15);
        R v91 = R.opUnion(v90, v29);
        R v92 = R.opUnion(v91, v43);
        R v93 = R.opUnion(v92, v57);
        R v94 = R.opUnion(v93, v73);
        R v95 = R.opUnion(v94, v89);
        return v95;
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
