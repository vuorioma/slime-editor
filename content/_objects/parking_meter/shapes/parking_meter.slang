// Generated from parking_meter.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "post" 2 "head" 3 "window" 4 "chrome" (0 unused).
import sdf;

public struct SlimeParkingMeter : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.06, 0.015, 0.06));
        Aabb b1 = Aabb.around(float3(0.0, 0.0, 0.0), float3(0.0, 1.1, 0.0), 0.03);
        Aabb b2 = b0.join(b1);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.09, 0.11, 0.065));
        Aabb b4 = b3.moved(float3(0.0, 1.2, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.09));
        Aabb b6 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b7 = overlap(b5, b6);
        Aabb b8 = Aabb(min(b7.lo * float3(1.0, 0.6, 0.72), b7.hi * float3(1.0, 0.6, 0.72)), max(b7.lo * float3(1.0, 0.6, 0.72), b7.hi * float3(1.0, 0.6, 0.72)));
        Aabb b9 = b8.moved(float3(0.0, 1.31, 0.0));
        Aabb b10 = b4.join(b9);
        Aabb b11 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b12 = Aabb(min(b11.lo * float3(1.0, 1.0, 0.3), b11.hi * float3(1.0, 1.0, 0.3)), max(b11.lo * float3(1.0, 1.0, 0.3), b11.hi * float3(1.0, 1.0, 0.3)));
        Aabb b13 = b12.moved(float3(0.0, 1.24, 0.066));
        Aabb b14 = Aabb.centered(float3(0.0), float3(0.015, 0.002, 0.003));
        Aabb b15 = b14.moved(float3(0.0, 1.15, 0.066));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.015, 0.01, 0.015));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.07, 1.15, 0.07));
        Aabb b19 = b15.join(b18);
        Aabb b20 = b2.join(b10);
        Aabb b21 = b20.join(b13);
        Aabb b22 = b21.join(b19);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R v0 = sdfCylinder<R>(p, 0.06, 0.015, 0.005, 1u);
        R v1 = sdfCylinder<R>(p, float3(0.0, 0.0, 0.0), float3(0.0, 1.1, 0.0), 0.03, 0.0, 1u);
        R v2 = R.opUnion(v0, v1);
        float3 p3 = p - float3(0.0, 1.2, 0.0);
        R v4 = sdfBox<R>(p3, float3(0.09, 0.11, 0.065), 0.03, 2u);
        float3 p5 = p - float3(0.0, 1.31, 0.0);
        Frame f6 = scaledUneven(p5, float3(1.0, 0.6, 0.72));
        R v7 = sdfSphere<R>(f6.p, 0.09, 2u);
        R v8 = sdfPlane<R>(f6.p, float3(0.0, -1.0, 0.0), 0.0, 2u);
        R v9 = R.opIntersect(v7, v8);
        R v10 = f6.apply(v9);
        R v11 = R.opUnion(v4, v10);
        float3 p12 = p - float3(0.0, 1.24, 0.066);
        Frame f13 = scaledUneven(p12, float3(1.0, 1.0, 0.3));
        R v14 = sdfSphere<R>(f13.p, 0.055, 3u);
        R v15 = f13.apply(v14);
        float3 p16 = p - float3(0.0, 1.15, 0.066);
        R v17 = sdfBox<R>(p16, float3(0.015, 0.002, 0.003), 0.0, 4u);
        float3 p18 = p - float3(0.07, 1.15, 0.07);
        Frame f19 = rotated(p18, float3(1.0, 0.0, 0.0), 90.0);
        R v20 = sdfCylinder<R>(f19.p, 0.015, 0.01, 0.003, 4u);
        R v21 = f19.apply(v20);
        R v22 = R.opUnion(v17, v21);
        R v23 = R.opUnion(v2, v11);
        R v24 = R.opUnion(v23, v15);
        R v25 = R.opUnion(v24, v22);
        return v25;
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
