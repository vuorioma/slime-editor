// Generated from toy_train.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "green" 2 "yellow" 3 "red" 4 "blue" 5 "log" 6 "white" (0 unused).
import sdf;

public struct SlimeToyTrain : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.015, 0.045));
        Aabb b1 = b0.moved(float3(0.0, 0.05, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.04, 0.05, 0.045));
        Aabb b3 = b2.moved(float3(-0.06, 0.11, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.05, 0.006, 0.05));
        Aabb b5 = b4.moved(float3(-0.06, 0.165, 0.0));
        Aabb b6 = b1.join(b3);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.around(float3(-0.02, 0.1, 0.0), float3(0.11, 0.1, 0.0), 0.035);
        Aabb b9 = Aabb.centered(float3(0.0), float3(max(0.015, 0.022), 0.025, max(0.015, 0.022)));
        Aabb b10 = b9.moved(float3(0.07, 0.15, 0.0));
        Aabb b11 = b8.join(b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.01, 0.02, 0.04));
        Aabb b13 = b12.turned(rotationAbout(float3(0.0, 0.0, 1.0), 25.0));
        Aabb b14 = b13.moved(float3(0.12, 0.04, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.022, 0.006, 0.022));
        Aabb b16 = b15.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b17 = b16.moved(float3(0.066, 0.022, 0.045));
        Aabb b18 = b17.mirrored(true, false, false);
        Aabb b19 = b18.mirrored(false, false, true);
        Aabb b20 = b7.join(b11);
        Aabb b21 = b20.join(b14);
        Aabb b22 = b21.join(b19);
        Aabb b23 = b22.moved(float3(0.18, 0.0, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.09, 0.015, 0.045));
        Aabb b25 = b24.moved(float3(0.0, 0.05, 0.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.02));
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b28 = b27.moved(float3(-0.05, 0.085, 0.0));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.02));
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        Aabb b31 = b30.moved(float3(0.0, 0.085, 0.0));
        Aabb b32 = Aabb.centered(float3(0.0), float3(0.02, 0.02, 0.02));
        Aabb b33 = b32.turned(rotationAbout(float3(0.0, 1.0, 0.0), 40.0));
        Aabb b34 = b33.moved(float3(0.05, 0.085, 0.0));
        Aabb b35 = Aabb.centered(float3(0.0), float3(0.022, 0.006, 0.022));
        Aabb b36 = b35.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b37 = b36.moved(float3(0.054, 0.022, 0.045));
        Aabb b38 = b37.mirrored(true, false, false);
        Aabb b39 = b38.mirrored(false, false, true);
        Aabb b40 = b25.join(b28);
        Aabb b41 = b40.join(b31);
        Aabb b42 = b41.join(b34);
        Aabb b43 = b42.join(b39);
        Aabb b44 = b43.moved(float3(-0.05, 0.0, 0.0));
        Aabb b45 = Aabb.centered(float3(0.0), float3(0.08, 0.015, 0.045));
        Aabb b46 = b45.moved(float3(0.0, 0.05, 0.0));
        Aabb b47 = Aabb.around(float3(-0.07, 0.0, 0.0), float3(0.07, 0.0, 0.0), 0.014);
        Aabb b48 = b47.grown(float3(0.0, 0.0, 0.03) * (float3(1.0, 1.0, 3.0) - 1.0) * 0.5);
        Aabb b49 = b48.moved(float3(0.0, 0.08, 0.0));
        Aabb b50 = Aabb.around(float3(-0.07, 0.0, 0.0), float3(0.07, 0.0, 0.0), 0.014);
        Aabb b51 = b50.grown(float3(0.0, 0.0, 0.03) * (float3(1.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b52 = b51.moved(float3(0.0, 0.105, 0.0));
        Aabb b53 = Aabb.centered(float3(0.0), float3(0.022, 0.006, 0.022));
        Aabb b54 = b53.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b55 = b54.moved(float3(0.048, 0.022, 0.045));
        Aabb b56 = b55.mirrored(true, false, false);
        Aabb b57 = b56.mirrored(false, false, true);
        Aabb b58 = b46.join(b49);
        Aabb b59 = b58.join(b52);
        Aabb b60 = b59.join(b57);
        Aabb b61 = b60.moved(float3(-0.25, 0.0, 0.0));
        Aabb b62 = Aabb.around(float3(0.05, 0.05, 0.0), float3(0.08, 0.05, 0.0), 0.006);
        Aabb b63 = Aabb.around(float3(-0.17, 0.05, 0.0), float3(-0.14, 0.05, 0.0), 0.006);
        Aabb b64 = b62.join(b63);
        Aabb b65 = b23.join(b44);
        Aabb b66 = b65.join(b61);
        Aabb b67 = b66.join(b64);
        return b67;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.18, 0.0, 0.0);
        float3 p1 = p0 - float3(0.0, 0.05, 0.0);
        R v2 = sdfBox<R>(p1, float3(0.11, 0.015, 0.045), 0.004, 1u);
        float3 p3 = p0 - float3(-0.06, 0.11, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.04, 0.05, 0.045), 0.006, 1u);
        float3 p5 = p0 - float3(-0.06, 0.165, 0.0);
        R v6 = sdfBox<R>(p5, float3(0.05, 0.006, 0.05), 0.004, 1u);
        R v7 = R.opUnion(v2, v4);
        R v8 = R.opUnion(v7, v6);
        R v9 = sdfCylinder<R>(p0, float3(-0.02, 0.1, 0.0), float3(0.11, 0.1, 0.0), 0.035, 0.01, 2u);
        float3 p10 = p0 - float3(0.07, 0.15, 0.0);
        R v11 = sdfCone<R>(p10, 0.025, 0.015, 0.022, 2u);
        R v12 = R.opUnion(v9, v11);
        float3 p13 = p0 - float3(0.12, 0.04, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 0.0, 1.0), 25.0);
        R v15 = sdfBox<R>(f14.p, float3(0.01, 0.02, 0.04), 0.004, 3u);
        R v16 = f14.apply(v15);
        Frame f17 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        Frame f18 = mirrorAcross(f17.p, float3(0.0, 0.0, 1.0));
        float3 p19 = f18.p - float3(0.066, 0.022, 0.045);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 90.0);
        R v21 = sdfCylinder<R>(f20.p, 0.022, 0.006, 0.003, 3u);
        R v22 = f20.apply(v21);
        R v23 = f18.apply(v22);
        R v24 = f17.apply(v23);
        R v25 = R.opUnion(v8, v12);
        R v26 = R.opUnion(v25, v16);
        R v27 = R.opUnion(v26, v24);
        float3 p28 = p - float3(-0.05, 0.0, 0.0);
        float3 p29 = p28 - float3(0.0, 0.05, 0.0);
        R v30 = sdfBox<R>(p29, float3(0.09, 0.015, 0.045), 0.004, 4u);
        float3 p31 = p28 - float3(-0.05, 0.085, 0.0);
        Frame f32 = rotated(p31, float3(0.0, 1.0, 0.0), 0.0);
        R v33 = sdfBox<R>(f32.p, float3(0.02, 0.02, 0.02), 0.004, 3u);
        R v34 = f32.apply(v33);
        float3 p35 = p28 - float3(0.0, 0.085, 0.0);
        Frame f36 = rotated(p35, float3(0.0, 1.0, 0.0), 20.0);
        R v37 = sdfBox<R>(f36.p, float3(0.02, 0.02, 0.02), 0.004, 2u);
        R v38 = f36.apply(v37);
        float3 p39 = p28 - float3(0.05, 0.085, 0.0);
        Frame f40 = rotated(p39, float3(0.0, 1.0, 0.0), 40.0);
        R v41 = sdfBox<R>(f40.p, float3(0.02, 0.02, 0.02), 0.004, 1u);
        R v42 = f40.apply(v41);
        Frame f43 = mirrorAcross(p28, float3(1.0, 0.0, 0.0));
        Frame f44 = mirrorAcross(f43.p, float3(0.0, 0.0, 1.0));
        float3 p45 = f44.p - float3(0.054, 0.022, 0.045);
        Frame f46 = rotated(p45, float3(1.0, 0.0, 0.0), 90.0);
        R v47 = sdfCylinder<R>(f46.p, 0.022, 0.006, 0.003, 3u);
        R v48 = f46.apply(v47);
        R v49 = f44.apply(v48);
        R v50 = f43.apply(v49);
        R v51 = R.opUnion(v30, v34);
        R v52 = R.opUnion(v51, v38);
        R v53 = R.opUnion(v52, v42);
        R v54 = R.opUnion(v53, v50);
        float3 p55 = p - float3(-0.25, 0.0, 0.0);
        float3 p56 = p55 - float3(0.0, 0.05, 0.0);
        R v57 = sdfBox<R>(p56, float3(0.08, 0.015, 0.045), 0.004, 3u);
        float3 p58 = p55 - float3(0.0, 0.08, 0.0);
        float3 p59 = repeatCentered(p58, float3(0.0, 0.0, 0.03), float3(1.0, 1.0, 3.0));
        R v60 = sdfCylinder<R>(p59, float3(-0.07, 0.0, 0.0), float3(0.07, 0.0, 0.0), 0.014, 0.003, 5u);
        float3 p61 = p55 - float3(0.0, 0.105, 0.0);
        float3 p62 = repeatCentered(p61, float3(0.0, 0.0, 0.03), float3(1.0, 1.0, 2.0));
        R v63 = sdfCylinder<R>(p62, float3(-0.07, 0.0, 0.0), float3(0.07, 0.0, 0.0), 0.014, 0.003, 5u);
        Frame f64 = mirrorAcross(p55, float3(1.0, 0.0, 0.0));
        Frame f65 = mirrorAcross(f64.p, float3(0.0, 0.0, 1.0));
        float3 p66 = f65.p - float3(0.048, 0.022, 0.045);
        Frame f67 = rotated(p66, float3(1.0, 0.0, 0.0), 90.0);
        R v68 = sdfCylinder<R>(f67.p, 0.022, 0.006, 0.003, 3u);
        R v69 = f67.apply(v68);
        R v70 = f65.apply(v69);
        R v71 = f64.apply(v70);
        R v72 = R.opUnion(v57, v60);
        R v73 = R.opUnion(v72, v63);
        R v74 = R.opUnion(v73, v71);
        R v75 = sdfCylinder<R>(p, float3(0.05, 0.05, 0.0), float3(0.08, 0.05, 0.0), 0.006, 0.0, 6u);
        R v76 = sdfCylinder<R>(p, float3(-0.17, 0.05, 0.0), float3(-0.14, 0.05, 0.0), 0.006, 0.0, 6u);
        R v77 = R.opUnion(v75, v76);
        R v78 = R.opUnion(v27, v54);
        R v79 = R.opUnion(v78, v74);
        R v80 = R.opUnion(v79, v77);
        return v80;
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
