// Generated from dog.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "fur" 2 "ear" 3 "nose" 4 "collar" (0 unused).
import sdf;

public struct SlimeDog : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.09));
        Aabb b1 = Aabb(min(b0.lo * float3(1.6, 1.0, 0.9), b0.hi * float3(1.6, 1.0, 0.9)), max(b0.lo * float3(1.6, 1.0, 0.9), b0.hi * float3(1.6, 1.0, 0.9)));
        Aabb b2 = b1.moved(float3(0.0, 0.24, 0.0));
        Aabb b3 = Aabb.around(float3(0.11, 0.22, 0.05), float3(0.12, 0.02, 0.055), 0.025);
        Aabb b4 = b3.mirrored(true, false, false);
        Aabb b5 = b4.mirrored(false, false, true);
        Aabb b6 = Aabb.around(float3(0.12, 0.27, 0.0), float3(0.18, 0.36, 0.0), 0.045);
        Aabb b7 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b8 = b7.moved(float3(0.2, 0.38, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.035));
        Aabb b10 = Aabb(min(b9.lo * float3(1.2, 0.8, 0.8), b9.hi * float3(1.2, 0.8, 0.8)), max(b9.lo * float3(1.2, 0.8, 0.8), b9.hi * float3(1.2, 0.8, 0.8)));
        Aabb b11 = b10.moved(float3(0.26, 0.36, 0.0));
        Aabb b12 = b2.join(b5);
        Aabb b13 = b12.join(b6);
        Aabb b14 = b13.join(b8);
        Aabb b15 = b14.join(b11);
        Aabb b16 = b15.grown(float3(0.03 * 0.25));
        float3 c17 = float3(-0.13, 0.27, 0.0);
        float3 c18 = float3(-0.2, 0.3, 0.0);
        float3 c19 = float3(-0.22, 0.4, 0.0);
        Aabb b20 = Aabb.around(c17, c19, 0.0).join(Aabb.around(c18, c18, 0.0));
        Aabb b21 = b20.grown(float3((0.018 * max(1.0, 0.4444))));
        Aabb b22 = b16.join(b21);
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.04));
        Aabb b24 = Aabb(min(b23.lo * float3(0.6, 1.3, 0.3), b23.hi * float3(0.6, 1.3, 0.3)), max(b23.lo * float3(0.6, 1.3, 0.3), b23.hi * float3(0.6, 1.3, 0.3)));
        Aabb b25 = b24.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b26 = b25.moved(float3(0.19, 0.37, 0.06));
        Aabb b27 = b26.mirrored(false, false, true);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.012));
        Aabb b29 = b28.moved(float3(0.295, 0.365, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b31 = b30.moved(float3(0.245, 0.4, 0.03));
        Aabb b32 = b31.mirrored(false, false, true);
        Aabb b33 = b29.join(b32);
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.048 + 0.006, 0.006, 0.048 + 0.006));
        Aabb b35 = b34.turned(rotationAbout(float3(0.0, 0.0, 1.0), 55.0));
        Aabb b36 = b35.moved(float3(0.15, 0.32, 0.0));
        Aabb b37 = b22.join(b27);
        Aabb b38 = b37.join(b33);
        Aabb b39 = b38.join(b36);
        return b39;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.24, 0.0);
        Frame f1 = scaledUneven(p0, float3(1.6, 1.0, 0.9));
        R v2 = sdfSphere<R>(f1.p, 0.09, 1u);
        R v3 = f1.apply(v2);
        Frame f4 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f5 = mirrorAcross(f4.p, float3(0.0, 0.0, 1.0));
        R v6 = sdfCapsule<R>(f5.p, float3(0.11, 0.22, 0.05), float3(0.12, 0.02, 0.055), 0.025, 1u);
        R v7 = f5.apply(v6);
        R v8 = f4.apply(v7);
        R v9 = sdfCapsule<R>(p, float3(0.12, 0.27, 0.0), float3(0.18, 0.36, 0.0), 0.045, 1u);
        float3 p10 = p - float3(0.2, 0.38, 0.0);
        R v11 = sdfSphere<R>(p10, 0.06, 1u);
        float3 p12 = p - float3(0.26, 0.36, 0.0);
        Frame f13 = scaledUneven(p12, float3(1.2, 0.8, 0.8));
        R v14 = sdfSphere<R>(f13.p, 0.035, 1u);
        R v15 = f13.apply(v14);
        R v16 = R.opSmoothUnion(v3, v8, 0.03);
        R v17 = R.opSmoothUnion(v16, v9, 0.03);
        R v18 = R.opSmoothUnion(v17, v11, 0.03);
        R v19 = R.opSmoothUnion(v18, v15, 0.03);
        float3 q20 = p;
        float3 c21 = float3(-0.13, 0.27, 0.0);
        float3 c22 = float3(-0.2, 0.3, 0.0);
        float3 c23 = float3(-0.22, 0.4, 0.0);
        CurveHit h24 = CurveHit.start();
        h24 = no_diff(curveQuadratic(h24, q20, c21, c22, c23));
        R v25 = sdfWire<R>(q20, h24, 0.018, 0.018 * 0.4444, 1u);
        R v26 = R.opUnion(v19, v25);
        Frame f27 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p28 = f27.p - float3(0.19, 0.37, 0.06);
        Frame f29 = rotated(p28, float3(1.0, 0.0, 0.0), -20.0);
        Frame f30 = scaledUneven(f29.p, float3(0.6, 1.3, 0.3));
        R v31 = sdfSphere<R>(f30.p, 0.04, 2u);
        R v32 = f30.apply(v31);
        R v33 = f29.apply(v32);
        R v34 = f27.apply(v33);
        float3 p35 = p - float3(0.295, 0.365, 0.0);
        R v36 = sdfSphere<R>(p35, 0.012, 3u);
        Frame f37 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        float3 p38 = f37.p - float3(0.245, 0.4, 0.03);
        R v39 = sdfSphere<R>(p38, 0.008, 3u);
        R v40 = f37.apply(v39);
        R v41 = R.opUnion(v36, v40);
        float3 p42 = p - float3(0.15, 0.32, 0.0);
        Frame f43 = rotated(p42, float3(0.0, 0.0, 1.0), 55.0);
        R v44 = sdfTorus<R>(f43.p, 0.048, 0.006, 4u);
        R v45 = f43.apply(v44);
        R v46 = R.opUnion(v26, v34);
        R v47 = R.opUnion(v46, v41);
        R v48 = R.opUnion(v47, v45);
        return v48;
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
