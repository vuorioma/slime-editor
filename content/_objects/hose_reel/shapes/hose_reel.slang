// Generated from hose_reel.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "plastic" 2 "hose" 3 "steel" 4 "nozzle" (0 unused).
import sdf;

public struct SlimeHoseReel : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06, 0.15, 0.06));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.18 + 0.006, 0.006, 0.18 + 0.006));
        Aabb b3 = Aabb.around(float3(0.03, 0.0, 0.0), float3(0.17, 0.0, 0.0), 0.008);
        Aabb b4 = b3.aroundY();
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.03, 0.01, 0.03));
        Aabb b6 = b2.join(b4);
        Aabb b7 = b6.join(b5);
        Aabb b8 = b7.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b9 = b8.moved(float3(0.16, 0.0, 0.0));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = b1.join(b10);
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.13 + 0.0065, 0.0065, 0.13 + 0.0065));
        Aabb b13 = b12.grown(float3(0.0, 0.026, 0.0) * (float3(1.0, 11.0, 1.0) - 1.0) * 0.5);
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.01, 0.225, 0.01));
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b17 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 0.1, 0.0), 0.008);
        Aabb b18 = b17.moved(float3(-0.225, 0.0, 0.0));
        Aabb b19 = Aabb.around(float3(-0.225, 0.1, 0.0), float3(-0.28, 0.1, 0.0), 0.006);
        Aabb b20 = b16.join(b18);
        Aabb b21 = b20.join(b19);
        Aabb b22 = b11.join(b14);
        Aabb b23 = b22.join(b21);
        Aabb b24 = b23.moved(float3(0.0, 0.3, 0.0));
        Aabb b25 = Aabb.around(float3(0.19, 0.3, 0.0), float3(0.19, 0.0, 0.18), length(float2(0.015, 0.01)));
        Aabb b26 = b25.mirrored(false, false, true);
        Aabb b27 = b26.mirrored(true, false, false);
        float3 c28 = float3(0.02, 0.17, 0.13);
        float3 c29 = float3(0.1, 0.0, 0.4);
        float3 c30 = float3(0.4, 0.013, 0.5);
        Aabb b31 = Aabb.around(c28, c30, 0.0).join(Aabb.around(c29, c29, 0.0));
        Aabb b32 = b31.grown(float3((0.013 * max(1.0, 1.0))));
        Aabb b33 = Aabb.around(float3(0.4, 0.016, 0.5), float3(0.5, 0.016, 0.52), 0.016);
        Aabb b34 = b24.join(b27);
        Aabb b35 = b34.join(b32);
        Aabb b36 = b35.join(b33);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.3, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        R v2 = sdfCylinder<R>(f1.p, 0.06, 0.15, 0.0, 1u);
        R v3 = f1.apply(v2);
        Frame f4 = mirrorAcross(p0, float3(1.0, 0.0, 0.0));
        float3 p5 = f4.p - float3(0.16, 0.0, 0.0);
        Frame f6 = rotated(p5, float3(0.0, 0.0, 1.0), 90.0);
        R v7 = sdfTorus<R>(f6.p, 0.18, 0.006, 1u);
        Frame f8 = repeatedPolar(f6.p, 6);
        R v9 = sdfCylinder<R>(f8.p, float3(0.03, 0.0, 0.0), float3(0.17, 0.0, 0.0), 0.008, 0.0, 1u);
        R v10 = f8.apply(v9);
        R v11 = sdfCylinder<R>(f6.p, 0.03, 0.01, 0.0, 1u);
        R v12 = R.opUnion(v7, v10);
        R v13 = R.opUnion(v12, v11);
        R v14 = f6.apply(v13);
        R v15 = f4.apply(v14);
        R v16 = R.opUnion(v3, v15);
        Frame f17 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        float3 p18 = repeatCentered(f17.p, float3(0.0, 0.026, 0.0), float3(1.0, 11.0, 1.0));
        R v19 = sdfTorus<R>(p18, 0.13, 0.0065, 2u);
        R v20 = f17.apply(v19);
        Frame f21 = rotated(p0, float3(0.0, 0.0, 1.0), 90.0);
        R v22 = sdfCylinder<R>(f21.p, 0.01, 0.225, 0.0, 3u);
        R v23 = f21.apply(v22);
        float3 p24 = p0 - float3(-0.225, 0.0, 0.0);
        R v25 = sdfCylinder<R>(p24, float3(0.0, 0.0, 0.0), float3(0.0, 0.1, 0.0), 0.008, 0.0, 3u);
        R v26 = sdfCylinder<R>(p0, float3(-0.225, 0.1, 0.0), float3(-0.28, 0.1, 0.0), 0.006, 0.0, 3u);
        R v27 = R.opUnion(v23, v25);
        R v28 = R.opUnion(v27, v26);
        R v29 = R.opUnion(v16, v20);
        R v30 = R.opUnion(v29, v28);
        Frame f31 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        Frame f32 = mirrorAcross(f31.p, float3(0.0, 0.0, 1.0));
        R v33 = sdfBeam<R>(f32.p, float3(0.19, 0.3, 0.0), float3(0.19, 0.0, 0.18), float2(0.015, 0.01), 0.005, 1u);
        R v34 = f32.apply(v33);
        R v35 = f31.apply(v34);
        float3 q36 = p;
        float3 c37 = float3(0.02, 0.17, 0.13);
        float3 c38 = float3(0.1, 0.0, 0.4);
        float3 c39 = float3(0.4, 0.013, 0.5);
        CurveHit h40 = CurveHit.start();
        h40 = no_diff(curveQuadratic(h40, q36, c37, c38, c39));
        R v41 = sdfWire<R>(q36, h40, 0.013, 0.013 * 1.0, 2u);
        R v42 = sdfCylinder<R>(p, float3(0.4, 0.016, 0.5), float3(0.5, 0.016, 0.52), 0.016, 0.004, 4u);
        R v43 = R.opUnion(v30, v35);
        R v44 = R.opUnion(v43, v41);
        R v45 = R.opUnion(v44, v42);
        return v45;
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
