// Generated from desk_fan.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "body" 2 "dark" 3 "blade" 4 "guard" (0 unused).
import sdf;

public struct SlimeDeskFan : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.02, 0.11));
        Aabb b1 = b0.moved(float3(0.0, 0.02, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, 0.04, 0.0), float3(0.0, 0.27, -0.03), 0.015);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b4 = Aabb(min(b3.lo * float3(1.0, 1.0, 1.4), b3.hi * float3(1.0, 1.0, 1.4)), max(b3.lo * float3(1.0, 1.0, 1.4), b3.hi * float3(1.0, 1.0, 1.4)));
        Aabb b5 = b4.moved(float3(0.0, 0.3, -0.06));
        Aabb b6 = b1.join(b2);
        Aabb b7 = b6.join(b5);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.015, 0.005, 0.015));
        Aabb b9 = b8.turned(rotationAbout(float3(1.0, 0.0, 0.0), 70.0));
        Aabb b10 = b9.moved(float3(0.0, 0.04, 0.09));
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.025, 0.015, 0.025));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.06));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 0.15, 0.6), b12.hi * float3(1.0, 0.15, 0.6)), max(b12.lo * float3(1.0, 0.15, 0.6), b12.hi * float3(1.0, 0.15, 0.6)));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 25.0));
        Aabb b15 = b14.moved(float3(0.07, 0.0, 0.0));
        Aabb b16 = b15.aroundY();
        Aabb b17 = b11.join(b16);
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.145 + 0.003, 0.003, 0.145 + 0.003));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.14 + 0.002, 0.002, 0.14 + 0.002));
        Aabb b20 = b19.moved(float3(0.0, -0.03, 0.0));
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.1 + 0.002, 0.002, 0.1 + 0.002));
        Aabb b22 = b21.moved(float3(0.0, 0.04, 0.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(0.02, 0.005, 0.02));
        Aabb b24 = b23.moved(float3(0.0, 0.05, 0.0));
        float3 c25 = float3(0.02, 0.05, 0.0);
        float3 c26 = float3(0.14, 0.05, 0.0);
        float3 c27 = float3(0.145, 0.0, 0.0);
        Aabb b28 = Aabb.around(c25, c27, 0.0).join(Aabb.around(c26, c26, 0.0));
        Aabb b29 = b28.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b30 = b29.aroundY();
        float3 c31 = float3(0.03, -0.03, 0.0);
        float3 c32 = float3(0.14, -0.03, 0.0);
        float3 c33 = float3(0.145, 0.0, 0.0);
        Aabb b34 = Aabb.around(c31, c33, 0.0).join(Aabb.around(c32, c32, 0.0));
        Aabb b35 = b34.grown(float3((0.002 * max(1.0, 1.0))));
        Aabb b36 = b35.aroundY();
        Aabb b37 = b18.join(b20);
        Aabb b38 = b37.join(b22);
        Aabb b39 = b38.join(b24);
        Aabb b40 = b39.join(b30);
        Aabb b41 = b40.join(b36);
        Aabb b42 = b17.join(b41);
        Aabb b43 = b42.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b44 = b43.moved(float3(0.0, 0.3, 0.04));
        Aabb b45 = b7.join(b10);
        Aabb b46 = b45.join(b44);
        return b46;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.11, 0.02, 0.015, 1u);
        R v2 = sdfCylinder<R>(p, float3(0.0, 0.04, 0.0), float3(0.0, 0.27, -0.03), 0.015, 0.0, 1u);
        float3 p3 = p - float3(0.0, 0.3, -0.06);
        Frame f4 = scaledUneven(p3, float3(1.0, 1.0, 1.4));
        R v5 = sdfSphere<R>(f4.p, 0.055, 1u);
        R v6 = f4.apply(v5);
        R v7 = R.opUnion(v1, v2);
        R v8 = R.opUnion(v7, v6);
        float3 p9 = p - float3(0.0, 0.04, 0.09);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 70.0);
        R v11 = sdfCylinder<R>(f10.p, 0.015, 0.005, 0.003, 2u);
        R v12 = f10.apply(v11);
        float3 p13 = p - float3(0.0, 0.3, 0.04);
        Frame f14 = rotated(p13, float3(1.0, 0.0, 0.0), 90.0);
        R v15 = sdfCylinder<R>(f14.p, 0.025, 0.015, 0.01, 3u);
        Frame f16 = repeatedPolar(f14.p, 4);
        float3 p17 = f16.p - float3(0.07, 0.0, 0.0);
        Frame f18 = rotated(p17, float3(1.0, 0.0, 0.0), 25.0);
        Frame f19 = scaledUneven(f18.p, float3(1.0, 0.15, 0.6));
        R v20 = sdfSphere<R>(f19.p, 0.06, 3u);
        R v21 = f19.apply(v20);
        R v22 = f18.apply(v21);
        R v23 = f16.apply(v22);
        R v24 = R.opUnion(v15, v23);
        R v25 = sdfTorus<R>(f14.p, 0.145, 0.003, 4u);
        float3 p26 = f14.p - float3(0.0, -0.03, 0.0);
        R v27 = sdfTorus<R>(p26, 0.14, 0.002, 4u);
        float3 p28 = f14.p - float3(0.0, 0.04, 0.0);
        R v29 = sdfTorus<R>(p28, 0.1, 0.002, 4u);
        float3 p30 = f14.p - float3(0.0, 0.05, 0.0);
        R v31 = sdfCylinder<R>(p30, 0.02, 0.005, 0.004, 4u);
        Frame f32 = repeatedPolar(f14.p, 12);
        float3 q33 = f32.p;
        float3 c34 = float3(0.02, 0.05, 0.0);
        float3 c35 = float3(0.14, 0.05, 0.0);
        float3 c36 = float3(0.145, 0.0, 0.0);
        CurveHit h37 = CurveHit.start();
        h37 = no_diff(curveQuadratic(h37, q33, c34, c35, c36));
        R v38 = sdfWire<R>(q33, h37, 0.002, 0.002 * 1.0, 4u);
        R v39 = f32.apply(v38);
        Frame f40 = repeatedPolar(f14.p, 12);
        float3 q41 = f40.p;
        float3 c42 = float3(0.03, -0.03, 0.0);
        float3 c43 = float3(0.14, -0.03, 0.0);
        float3 c44 = float3(0.145, 0.0, 0.0);
        CurveHit h45 = CurveHit.start();
        h45 = no_diff(curveQuadratic(h45, q41, c42, c43, c44));
        R v46 = sdfWire<R>(q41, h45, 0.002, 0.002 * 1.0, 4u);
        R v47 = f40.apply(v46);
        R v48 = R.opUnion(v25, v27);
        R v49 = R.opUnion(v48, v29);
        R v50 = R.opUnion(v49, v31);
        R v51 = R.opUnion(v50, v39);
        R v52 = R.opUnion(v51, v47);
        R v53 = R.opUnion(v24, v52);
        R v54 = f14.apply(v53);
        R v55 = R.opUnion(v8, v12);
        R v56 = R.opUnion(v55, v54);
        return v56;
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
