// Generated from pumpkin.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "pumpkin" 2 "stem" (0 unused).
import sdf;

public struct SlimePumpkin : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.15, 0.1, 0.065));
        Aabb b1 = b0.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.15, 0.1, 0.065));
        Aabb b3 = b2.turned(rotationAbout(float3(0.0, 1.0, 0.0), 36.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.15, 0.1, 0.065));
        Aabb b5 = b4.turned(rotationAbout(float3(0.0, 1.0, 0.0), 72.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.15, 0.1, 0.065));
        Aabb b7 = b6.turned(rotationAbout(float3(0.0, 1.0, 0.0), 108.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.15, 0.1, 0.065));
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 1.0, 0.0), 144.0));
        Aabb b10 = b1.join(b3);
        Aabb b11 = b10.join(b5);
        Aabb b12 = b11.join(b7);
        Aabb b13 = b12.join(b9);
        Aabb b14 = b13.moved(float3(0.0, 0.1, 0.0));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.013 * 1.15470054, 0.035, 0.013));
        Aabb b16 = b15.aroundY();
        Aabb b17 = b16.moved(float3(0.0, 0.215, 0.0));
        Aabb b18 = b14.join(b17);
        return b18;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.1, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), 0.0);
        R v2 = sdfEllipsoid<R>(f1.p, float3(0.15, 0.1, 0.065), 1u);
        R v3 = f1.apply(v2);
        Frame f4 = rotated(p0, float3(0.0, 1.0, 0.0), 36.0);
        R v5 = sdfEllipsoid<R>(f4.p, float3(0.15, 0.1, 0.065), 1u);
        R v6 = f4.apply(v5);
        Frame f7 = rotated(p0, float3(0.0, 1.0, 0.0), 72.0);
        R v8 = sdfEllipsoid<R>(f7.p, float3(0.15, 0.1, 0.065), 1u);
        R v9 = f7.apply(v8);
        Frame f10 = rotated(p0, float3(0.0, 1.0, 0.0), 108.0);
        R v11 = sdfEllipsoid<R>(f10.p, float3(0.15, 0.1, 0.065), 1u);
        R v12 = f10.apply(v11);
        Frame f13 = rotated(p0, float3(0.0, 1.0, 0.0), 144.0);
        R v14 = sdfEllipsoid<R>(f13.p, float3(0.15, 0.1, 0.065), 1u);
        R v15 = f13.apply(v14);
        R v16 = R.opUnion(v3, v6);
        R v17 = R.opUnion(v16, v9);
        R v18 = R.opUnion(v17, v12);
        R v19 = R.opUnion(v18, v15);
        float3 p20 = p - float3(0.0, 0.215, 0.0);
        Aabb b21 = Aabb.centered(float3(0.0), float3(0.013 * 1.15470054, 0.035, 0.013));
        Frame f22 = twisted(p20, 400.0, no_diff(twistFactor(400.0, length(max(abs(b21.lo.xz), abs(b21.hi.xz))))));
        R v23 = sdfHexPrism<R>(f22.p, 0.013, 0.035, 2u);
        R v24 = f22.apply(v23);
        R v25 = R.opUnion(v19, v24);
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
