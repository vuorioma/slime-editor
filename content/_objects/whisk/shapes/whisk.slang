// Generated from whisk.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "handle" 2 "wire" (0 unused).
import sdf;

public struct SlimeWhisk : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.around(float3(0.0, -0.12, 0.0), float3(0.0, 0.0, 0.0), 0.013);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.01 + 0.001, 0.001, 0.01 + 0.001));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, -0.13, 0.0));
        Aabb b4 = b0.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.05 + 6e-04, 6e-04, 0.05 + 6e-04));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 1.9, 1.0), b5.hi * float3(1.0, 1.9, 1.0)), max(b5.lo * float3(1.0, 1.9, 1.0), b5.hi * float3(1.0, 1.9, 1.0)));
        Aabb b7 = b6.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b8 = b7.moved(float3(0.0, 0.09, 0.0));
        Aabb b9 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b10 = overlap(b8, b9);
        Aabb b11 = b10.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.05 + 6e-04, 6e-04, 0.05 + 6e-04));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 1.9, 1.0), b12.hi * float3(1.0, 1.9, 1.0)), max(b12.lo * float3(1.0, 1.9, 1.0), b12.hi * float3(1.0, 1.9, 1.0)));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b15 = b14.moved(float3(0.0, 0.09, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b17 = overlap(b15, b16);
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), 45.0));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.05 + 6e-04, 6e-04, 0.05 + 6e-04));
        Aabb b20 = Aabb(min(b19.lo * float3(1.0, 1.9, 1.0), b19.hi * float3(1.0, 1.9, 1.0)), max(b19.lo * float3(1.0, 1.9, 1.0), b19.hi * float3(1.0, 1.9, 1.0)));
        Aabb b21 = b20.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b22 = b21.moved(float3(0.0, 0.09, 0.0));
        Aabb b23 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b24 = overlap(b22, b23);
        Aabb b25 = b24.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b26 = Aabb.centered(float3(0.0), float3(0.05 + 6e-04, 6e-04, 0.05 + 6e-04));
        Aabb b27 = Aabb(min(b26.lo * float3(1.0, 1.9, 1.0), b26.hi * float3(1.0, 1.9, 1.0)), max(b26.lo * float3(1.0, 1.9, 1.0), b26.hi * float3(1.0, 1.9, 1.0)));
        Aabb b28 = b27.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b29 = b28.moved(float3(0.0, 0.09, 0.0));
        Aabb b30 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b31 = overlap(b29, b30);
        Aabb b32 = b31.turned(rotationAbout(float3(0.0, 1.0, 0.0), 135.0));
        Aabb b33 = b11.join(b18);
        Aabb b34 = b33.join(b25);
        Aabb b35 = b34.join(b32);
        Aabb b36 = b4.join(b35);
        Aabb b37 = b36.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b38 = b37.moved(float3(0.0, 0.025, 0.0));
        return b38;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 0.0, 1.0), -90.0);
        R v2 = sdfCylinder<R>(f1.p, float3(0.0, -0.12, 0.0), float3(0.0, 0.0, 0.0), 0.013, 0.004, 1u);
        float3 p3 = f1.p - float3(0.0, -0.13, 0.0);
        Frame f4 = rotated(p3, float3(1.0, 0.0, 0.0), 90.0);
        R v5 = sdfTorus<R>(f4.p, 0.01, 0.001, 1u);
        R v6 = f4.apply(v5);
        R v7 = R.opUnion(v2, v6);
        Frame f8 = rotated(f1.p, float3(0.0, 1.0, 0.0), 0.0);
        float3 p9 = f8.p - float3(0.0, 0.09, 0.0);
        Frame f10 = rotated(p9, float3(1.0, 0.0, 0.0), 90.0);
        Frame f11 = scaledUneven(f10.p, float3(1.0, 1.9, 1.0));
        R v12 = sdfTorus<R>(f11.p, 0.05, 6e-04, 2u);
        R v13 = f11.apply(v12);
        R v14 = f10.apply(v13);
        R v15 = sdfPlane<R>(f8.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v16 = R.opIntersect(v14, v15);
        R v17 = f8.apply(v16);
        Frame f18 = rotated(f1.p, float3(0.0, 1.0, 0.0), 45.0);
        float3 p19 = f18.p - float3(0.0, 0.09, 0.0);
        Frame f20 = rotated(p19, float3(1.0, 0.0, 0.0), 90.0);
        Frame f21 = scaledUneven(f20.p, float3(1.0, 1.9, 1.0));
        R v22 = sdfTorus<R>(f21.p, 0.05, 6e-04, 2u);
        R v23 = f21.apply(v22);
        R v24 = f20.apply(v23);
        R v25 = sdfPlane<R>(f18.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v26 = R.opIntersect(v24, v25);
        R v27 = f18.apply(v26);
        Frame f28 = rotated(f1.p, float3(0.0, 1.0, 0.0), 90.0);
        float3 p29 = f28.p - float3(0.0, 0.09, 0.0);
        Frame f30 = rotated(p29, float3(1.0, 0.0, 0.0), 90.0);
        Frame f31 = scaledUneven(f30.p, float3(1.0, 1.9, 1.0));
        R v32 = sdfTorus<R>(f31.p, 0.05, 6e-04, 2u);
        R v33 = f31.apply(v32);
        R v34 = f30.apply(v33);
        R v35 = sdfPlane<R>(f28.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v36 = R.opIntersect(v34, v35);
        R v37 = f28.apply(v36);
        Frame f38 = rotated(f1.p, float3(0.0, 1.0, 0.0), 135.0);
        float3 p39 = f38.p - float3(0.0, 0.09, 0.0);
        Frame f40 = rotated(p39, float3(1.0, 0.0, 0.0), 90.0);
        Frame f41 = scaledUneven(f40.p, float3(1.0, 1.9, 1.0));
        R v42 = sdfTorus<R>(f41.p, 0.05, 6e-04, 2u);
        R v43 = f41.apply(v42);
        R v44 = f40.apply(v43);
        R v45 = sdfPlane<R>(f38.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v46 = R.opIntersect(v44, v45);
        R v47 = f38.apply(v46);
        R v48 = R.opUnion(v17, v27);
        R v49 = R.opUnion(v48, v37);
        R v50 = R.opUnion(v49, v47);
        R v51 = R.opUnion(v7, v50);
        R v52 = f1.apply(v51);
        return v52;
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
