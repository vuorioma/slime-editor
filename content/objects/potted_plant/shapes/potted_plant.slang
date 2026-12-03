// Generated from potted_plant.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "terracotta" 2 "soil" 3 "leaf" (0 unused).
import sdf;

public struct SealPottedPlant : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(max(0.09, 0.11), 0.1), 0.0));
        float r1 = max(abs(b0.lo.x + 0.0), abs(b0.hi.x + 0.0));
        Aabb b2 = Aabb(float3(-r1, b0.lo.y, -r1), float3(r1, b0.hi.y, r1));
        Aabb b3 = b2.moved(float3(0.0, 0.1, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11 + 0.015, 0.015, 0.11 + 0.015));
        Aabb b5 = b4.moved(float3(0.0, 0.2, 0.0));
        Aabb b6 = b3.join(b5);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.1, 0.005, 0.1));
        Aabb b8 = b7.moved(float3(0.0, 0.19, 0.0));
        Aabb b9 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0)), float3(0.28, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0)), float3(0.28, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b10 = b9.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b11 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0)), float3(0.32, 0.252, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0)), float3(0.32, 0.252, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b12 = b11.turned(rotationAbout(float3(0.0, 1.0, 0.0), 32.7));
        Aabb b13 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0)), float3(0.36, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0)), float3(0.36, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 1.0, 0.0), 65.4));
        Aabb b15 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0)), float3(0.28, 0.252, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0)), float3(0.28, 0.252, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), 98.1));
        Aabb b17 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0)), float3(0.32, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0)), float3(0.32, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), 130.8));
        Aabb b19 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.18, 0.408, 0.0)), float3(0.36, 0.252, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.18, 0.408, 0.0)), float3(0.36, 0.252, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 1.0, 0.0), 163.5));
        Aabb b21 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0)), float3(0.28, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0)), float3(0.28, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b22 = b21.turned(rotationAbout(float3(0.0, 1.0, 0.0), 196.2));
        Aabb b23 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0)), float3(0.32, 0.252, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0)), float3(0.32, 0.252, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 1.0, 0.0), 228.9));
        Aabb b25 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0)), float3(0.36, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0)), float3(0.36, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b26 = b25.turned(rotationAbout(float3(0.0, 1.0, 0.0), 261.6));
        Aabb b27 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0)), float3(0.28, 0.252, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0)), float3(0.28, 0.252, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b28 = b27.turned(rotationAbout(float3(0.0, 1.0, 0.0), 294.3));
        Aabb b29 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0)), float3(0.32, 0.24, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0)), float3(0.32, 0.24, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b30 = b29.turned(rotationAbout(float3(0.0, 1.0, 0.0), 327.0));
        Aabb b31 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b32 = b31.turned(rotationAbout(float3(0.0, 1.0, 0.0), 15.0));
        Aabb b33 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 1.0, 0.0), 66.4));
        Aabb b35 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b36 = b35.turned(rotationAbout(float3(0.0, 1.0, 0.0), 117.8));
        Aabb b37 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 1.0, 0.0), 169.2));
        Aabb b39 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b40 = b39.turned(rotationAbout(float3(0.0, 1.0, 0.0), 220.6));
        Aabb b41 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b42 = b41.turned(rotationAbout(float3(0.0, 1.0, 0.0), 272.0));
        Aabb b43 = Aabb(min(min(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0)), max(max(float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0)), float3(0.13, 0.28, 0.0))).grown(float3(max(0.008, 0.001)));
        Aabb b44 = b43.turned(rotationAbout(float3(0.0, 1.0, 0.0), 323.4));
        Aabb b45 = b10.join(b12);
        Aabb b46 = b45.join(b14);
        Aabb b47 = b46.join(b16);
        Aabb b48 = b47.join(b18);
        Aabb b49 = b48.join(b20);
        Aabb b50 = b49.join(b22);
        Aabb b51 = b50.join(b24);
        Aabb b52 = b51.join(b26);
        Aabb b53 = b52.join(b28);
        Aabb b54 = b53.join(b30);
        Aabb b55 = b54.join(b32);
        Aabb b56 = b55.join(b34);
        Aabb b57 = b56.join(b36);
        Aabb b58 = b57.join(b38);
        Aabb b59 = b58.join(b40);
        Aabb b60 = b59.join(b42);
        Aabb b61 = b60.join(b44);
        Aabb b62 = b6.join(b8);
        Aabb b63 = b62.join(b61);
        return b63;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Frame f1 = revolved(p0, 0.0);
        R v2 = sdfIsoscelesTrapezoid<R>(f1.p, 0.09, 0.11, 0.1, 1u);
        R v3 = f1.apply(v2);
        float3 p4 = p - float3(0.0, 0.115, 0.0);
        Frame f5 = revolved(p4, 0.0);
        R v6 = sdfIsoscelesTrapezoid<R>(f5.p, 0.08, 0.1, 0.1, 1u);
        R v7 = f5.apply(v6);
        R v8 = R.opSubtract(v3, v7);
        float3 p9 = p - float3(0.0, 0.2, 0.0);
        R v10 = sdfTorus<R>(p9, 0.11, 0.015, 1u);
        R v11 = R.opUnion(v8, v10);
        float3 p12 = p - float3(0.0, 0.19, 0.0);
        R v13 = sdfCylinder<R>(p12, 0.1, 0.005, 0.0, 2u);
        Frame f14 = rotated(p, float3(0.0, 1.0, 0.0), 0.0);
        R v15 = sdfCurve<R>(f14.p, float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0), float3(0.28, 0.24, 0.0), 0.008, 0.001, 3u);
        R v16 = f14.apply(v15);
        Frame f17 = rotated(p, float3(0.0, 1.0, 0.0), 32.7);
        R v18 = sdfCurve<R>(f17.p, float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0), float3(0.32, 0.252, 0.0), 0.008, 0.001, 3u);
        R v19 = f17.apply(v18);
        Frame f20 = rotated(p, float3(0.0, 1.0, 0.0), 65.4);
        R v21 = sdfCurve<R>(f20.p, float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0), float3(0.36, 0.24, 0.0), 0.008, 0.001, 3u);
        R v22 = f20.apply(v21);
        Frame f23 = rotated(p, float3(0.0, 1.0, 0.0), 98.1);
        R v24 = sdfCurve<R>(f23.p, float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0), float3(0.28, 0.252, 0.0), 0.008, 0.001, 3u);
        R v25 = f23.apply(v24);
        Frame f26 = rotated(p, float3(0.0, 1.0, 0.0), 130.8);
        R v27 = sdfCurve<R>(f26.p, float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0), float3(0.32, 0.24, 0.0), 0.008, 0.001, 3u);
        R v28 = f26.apply(v27);
        Frame f29 = rotated(p, float3(0.0, 1.0, 0.0), 163.5);
        R v30 = sdfCurve<R>(f29.p, float3(0.01, 0.2, 0.0), float3(0.18, 0.408, 0.0), float3(0.36, 0.252, 0.0), 0.008, 0.001, 3u);
        R v31 = f29.apply(v30);
        Frame f32 = rotated(p, float3(0.0, 1.0, 0.0), 196.2);
        R v33 = sdfCurve<R>(f32.p, float3(0.01, 0.2, 0.0), float3(0.14, 0.36, 0.0), float3(0.28, 0.24, 0.0), 0.008, 0.001, 3u);
        R v34 = f32.apply(v33);
        Frame f35 = rotated(p, float3(0.0, 1.0, 0.0), 228.9);
        R v36 = sdfCurve<R>(f35.p, float3(0.01, 0.2, 0.0), float3(0.16, 0.408, 0.0), float3(0.32, 0.252, 0.0), 0.008, 0.001, 3u);
        R v37 = f35.apply(v36);
        Frame f38 = rotated(p, float3(0.0, 1.0, 0.0), 261.6);
        R v39 = sdfCurve<R>(f38.p, float3(0.01, 0.2, 0.0), float3(0.18, 0.36, 0.0), float3(0.36, 0.24, 0.0), 0.008, 0.001, 3u);
        R v40 = f38.apply(v39);
        Frame f41 = rotated(p, float3(0.0, 1.0, 0.0), 294.3);
        R v42 = sdfCurve<R>(f41.p, float3(0.01, 0.2, 0.0), float3(0.14, 0.408, 0.0), float3(0.28, 0.252, 0.0), 0.008, 0.001, 3u);
        R v43 = f41.apply(v42);
        Frame f44 = rotated(p, float3(0.0, 1.0, 0.0), 327.0);
        R v45 = sdfCurve<R>(f44.p, float3(0.01, 0.2, 0.0), float3(0.16, 0.36, 0.0), float3(0.32, 0.24, 0.0), 0.008, 0.001, 3u);
        R v46 = f44.apply(v45);
        Frame f47 = rotated(p, float3(0.0, 1.0, 0.0), 15.0);
        R v48 = sdfCurve<R>(f47.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v49 = f47.apply(v48);
        Frame f50 = rotated(p, float3(0.0, 1.0, 0.0), 66.4);
        R v51 = sdfCurve<R>(f50.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v52 = f50.apply(v51);
        Frame f53 = rotated(p, float3(0.0, 1.0, 0.0), 117.8);
        R v54 = sdfCurve<R>(f53.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v55 = f53.apply(v54);
        Frame f56 = rotated(p, float3(0.0, 1.0, 0.0), 169.2);
        R v57 = sdfCurve<R>(f56.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v58 = f56.apply(v57);
        Frame f59 = rotated(p, float3(0.0, 1.0, 0.0), 220.6);
        R v60 = sdfCurve<R>(f59.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v61 = f59.apply(v60);
        Frame f62 = rotated(p, float3(0.0, 1.0, 0.0), 272.0);
        R v63 = sdfCurve<R>(f62.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v64 = f62.apply(v63);
        Frame f65 = rotated(p, float3(0.0, 1.0, 0.0), 323.4);
        R v66 = sdfCurve<R>(f65.p, float3(0.01, 0.2, 0.0), float3(0.065, 0.52, 0.0), float3(0.13, 0.28, 0.0), 0.008, 0.001, 3u);
        R v67 = f65.apply(v66);
        R v68 = R.opUnion(v16, v19);
        R v69 = R.opUnion(v68, v22);
        R v70 = R.opUnion(v69, v25);
        R v71 = R.opUnion(v70, v28);
        R v72 = R.opUnion(v71, v31);
        R v73 = R.opUnion(v72, v34);
        R v74 = R.opUnion(v73, v37);
        R v75 = R.opUnion(v74, v40);
        R v76 = R.opUnion(v75, v43);
        R v77 = R.opUnion(v76, v46);
        R v78 = R.opUnion(v77, v49);
        R v79 = R.opUnion(v78, v52);
        R v80 = R.opUnion(v79, v55);
        R v81 = R.opUnion(v80, v58);
        R v82 = R.opUnion(v81, v61);
        R v83 = R.opUnion(v82, v64);
        R v84 = R.opUnion(v83, v67);
        R v85 = R.opUnion(v11, v13);
        R v86 = R.opUnion(v85, v84);
        return v86;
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
