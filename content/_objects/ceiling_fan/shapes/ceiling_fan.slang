// Generated from ceiling_fan.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brass" 2 "glass" 3 "bulb" 4 "blade" (0 unused).
import sdf;

public struct SlimeCeilingFan : IShape {
    public struct Params {
        public float time;
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.2, 0.02, 0.2));
        Aabb b1 = b0.moved(float3(0.0, 0.02, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, 0.04, 0.0), float3(0.0, 2.2, 0.0), 0.015);
        Aabb b3 = Aabb.centered(float3(0.0), float3(0.1, 0.05, 0.1));
        Aabb b4 = b3.moved(float3(0.0, 2.0, 0.0));
        Aabb b5 = b1.join(b2);
        Aabb b6 = b5.join(b4);
        Aabb b7 = Aabb(float3(-(0.08 + 0.003)), float3((0.08 + 0.003), min(0.0 + 0.003, (0.08 + 0.003)), (0.08 + 0.003)));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b9 = b8.moved(float3(0.0, 1.95, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.03));
        Aabb b11 = b10.moved(float3(0.0, 1.92, 0.0));
        Aabb b12 = Aabb.around(float3(0.08, 0.0, 0.0), float3(0.16, -0.01, 0.0), length(float2(0.015, 0.004)));
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.23, 0.004, 0.065));
        Aabb b14 = b13.turned(rotationAbout(float3(1.0, 0.0, 0.0), 10.0));
        Aabb b15 = b14.moved(float3(0.38, -0.015, 0.0));
        Aabb b16 = b12.join(b15);
        Aabb b17 = b16.aroundY();
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), (120 * prm.time)));
        Aabb b19 = b18.moved(float3(0.0, 2.0, 0.0));
        Aabb b20 = b6.join(b9);
        Aabb b21 = b20.join(b11);
        Aabb b22 = b21.join(b19);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.02, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.2, 0.02, 0.01, 1u);
        R v2 = sdfCylinder<R>(p, float3(0.0, 0.04, 0.0), float3(0.0, 2.2, 0.0), 0.015, 0.0, 1u);
        float3 p3 = p - float3(0.0, 2.0, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.1, 0.05, 0.03, 1u);
        R v5 = R.opUnion(v1, v2);
        R v6 = R.opUnion(v5, v4);
        float3 p7 = p - float3(0.0, 1.95, 0.0);
        Frame f8 = rotated(p7, float3(1.0, 0.0, 0.0), 180.0);
        R v9 = sdfBowl<R>(f8.p, 0.08, 0.0, 0.003, 2u);
        R v10 = f8.apply(v9);
        float3 p11 = p - float3(0.0, 1.92, 0.0);
        R v12 = sdfSphere<R>(p11, 0.03, 3u);
        float3 p13 = p - float3(0.0, 2.0, 0.0);
        Frame f14 = rotated(p13, float3(0.0, 1.0, 0.0), (120 * prm.time));
        Frame f15 = repeatedPolar(f14.p, 5);
        R v16 = sdfBeam<R>(f15.p, float3(0.08, 0.0, 0.0), float3(0.16, -0.01, 0.0), float2(0.015, 0.004), 0.0, 1u);
        float3 p17 = f15.p - float3(0.38, -0.015, 0.0);
        Frame f18 = rotated(p17, float3(1.0, 0.0, 0.0), 10.0);
        R v19 = sdfBox<R>(f18.p, float3(0.23, 0.004, 0.065), 0.003, 4u);
        R v20 = f18.apply(v19);
        R v21 = R.opUnion(v16, v20);
        R v22 = f15.apply(v21);
        R v23 = f14.apply(v22);
        R v24 = R.opUnion(v6, v10);
        R v25 = R.opUnion(v24, v12);
        R v26 = R.opUnion(v25, v23);
        return v26;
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
