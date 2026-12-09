// Generated from camp_chair.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "frame" 2 "fabric" 3 "arm" (0 unused).
import sdf;

public struct SlimeCampChair : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        float3 c0 = float3(0.28, 0.0, 0.22);
        float3 c1 = float3(0.28, 0.45, -0.22);
        float3 c2 = float3(0.28, 0.9, -0.32);
        Aabb b3 = Aabb.around(c0, c1, 0.0).join(Aabb.around(c1, c2, 0.0));
        Aabb b4 = b3.grown(float3((0.01 * max(1.0, 1.0))));
        float3 c5 = float3(0.28, 0.0, -0.22);
        float3 c6 = float3(0.28, 0.62, 0.22);
        Aabb b7 = Aabb.around(c5, c6, 0.0);
        Aabb b8 = b7.grown(float3((0.01 * max(1.0, 1.0))));
        float3 c9 = float3(0.28, 0.62, 0.22);
        float3 c10 = float3(0.28, 0.62, -0.24);
        Aabb b11 = Aabb.around(c9, c10, 0.0);
        Aabb b12 = b11.grown(float3((0.01 * max(1.0, 1.0))));
        Aabb b13 = b4.join(b8);
        Aabb b14 = b13.join(b12);
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = Aabb.around(float3(-0.28, 0.04, 0.22), float3(0.28, 0.04, 0.22), 0.008);
        Aabb b17 = b16.mirrored(false, false, true);
        Aabb b18 = Aabb.around(float3(-0.28, 0.42, 0.2), float3(0.28, 0.42, 0.2), 0.008);
        Aabb b19 = b15.join(b17);
        Aabb b20 = b19.join(b18);
        Aabb b21 = Aabb.around(float3(-0.27, 0.0, 0.0), float3(0.27, 0.0, 0.0), 0.55);
        Aabb b22 = b21.grown(float3(0.003));
        Aabb b23 = b22.moved(float3(0.0, 0.95, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.28, 0.1, 0.22));
        Aabb b25 = b24.moved(float3(0.0, 0.4, 0.0));
        Aabb b26 = overlap(b23, b25);
        Aabb b27 = Aabb.around(float3(-0.27, 0.0, 0.45), float3(0.27, 0.0, 0.45), 0.5);
        Aabb b28 = b27.grown(float3(0.003));
        Aabb b29 = Aabb.centered(float3(0.0), float3(0.28, 0.21, 0.1));
        Aabb b30 = overlap(b28, b29);
        Aabb b31 = b30.turned(rotationAbout(float3(1.0, 0.0, 0.0), -12.0));
        Aabb b32 = b31.moved(float3(0.0, 0.67, -0.29));
        Aabb b33 = b26.join(b32);
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.03, 0.015, 0.2));
        Aabb b35 = b34.moved(float3(0.29, 0.64, 0.0));
        Aabb b36 = b35.mirrored(true, false, false);
        Aabb b37 = Aabb.centered(float3(0.0), float3(0.035 + 0.002, 0.025, 0.035 + 0.002));
        Aabb b38 = b37.moved(float3(0.32, 0.6, 0.15));
        Aabb b39 = b20.join(b33);
        Aabb b40 = b39.join(b36);
        Aabb b41 = b40.join(b38);
        return b41;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f0 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 q1 = f0.p;
        float3 c2 = float3(0.28, 0.0, 0.22);
        float3 c3 = float3(0.28, 0.45, -0.22);
        float3 c4 = float3(0.28, 0.9, -0.32);
        CurveHit h5 = CurveHit.start();
        h5 = no_diff(curveLine(h5, q1, c2, c3));
        h5 = no_diff(curveLine(h5, q1, c3, c4));
        R v6 = sdfWire<R>(q1, h5, 0.01, 0.01 * 1.0, 1u);
        float3 q7 = f0.p;
        float3 c8 = float3(0.28, 0.0, -0.22);
        float3 c9 = float3(0.28, 0.62, 0.22);
        CurveHit h10 = CurveHit.start();
        h10 = no_diff(curveLine(h10, q7, c8, c9));
        R v11 = sdfWire<R>(q7, h10, 0.01, 0.01 * 1.0, 1u);
        float3 q12 = f0.p;
        float3 c13 = float3(0.28, 0.62, 0.22);
        float3 c14 = float3(0.28, 0.62, -0.24);
        CurveHit h15 = CurveHit.start();
        h15 = no_diff(curveLine(h15, q12, c13, c14));
        R v16 = sdfWire<R>(q12, h15, 0.01, 0.01 * 1.0, 1u);
        R v17 = R.opUnion(v6, v11);
        R v18 = R.opUnion(v17, v16);
        R v19 = f0.apply(v18);
        Frame f20 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
        R v21 = sdfCylinder<R>(f20.p, float3(-0.28, 0.04, 0.22), float3(0.28, 0.04, 0.22), 0.008, 0.0, 1u);
        R v22 = f20.apply(v21);
        R v23 = sdfCylinder<R>(p, float3(-0.28, 0.42, 0.2), float3(0.28, 0.42, 0.2), 0.008, 0.0, 1u);
        R v24 = R.opUnion(v19, v22);
        R v25 = R.opUnion(v24, v23);
        float3 p26 = p - float3(0.0, 0.95, 0.0);
        R v27 = sdfCylinder<R>(p26, float3(-0.27, 0.0, 0.0), float3(0.27, 0.0, 0.0), 0.55, 0.0, 2u);
        R v28 = onion(v27, 0.003);
        float3 p29 = p - float3(0.0, 0.4, 0.0);
        R v30 = sdfBox<R>(p29, float3(0.28, 0.1, 0.22), 0.0, 2u);
        R v31 = R.opIntersect(v28, v30);
        float3 p32 = p - float3(0.0, 0.67, -0.29);
        Frame f33 = rotated(p32, float3(1.0, 0.0, 0.0), -12.0);
        R v34 = sdfCylinder<R>(f33.p, float3(-0.27, 0.0, 0.45), float3(0.27, 0.0, 0.45), 0.5, 0.0, 2u);
        R v35 = onion(v34, 0.003);
        R v36 = sdfBox<R>(f33.p, float3(0.28, 0.21, 0.1), 0.0, 2u);
        R v37 = R.opIntersect(v35, v36);
        R v38 = f33.apply(v37);
        R v39 = R.opUnion(v31, v38);
        Frame f40 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p41 = f40.p - float3(0.29, 0.64, 0.0);
        R v42 = sdfBox<R>(p41, float3(0.03, 0.015, 0.2), 0.012, 3u);
        R v43 = f40.apply(v42);
        float3 p44 = p - float3(0.32, 0.6, 0.15);
        R v45 = sdfTube<R>(p44, 0.035, 0.002, 0.025, 1u);
        R v46 = R.opUnion(v25, v39);
        R v47 = R.opUnion(v46, v43);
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
