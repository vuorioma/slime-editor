// Generated from wall_torch.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "iron" 2 "wood" 3 "flame" (0 unused).
import sdf;

public struct SlimeWallTorch : IShapeParts {
    public struct Params {
    }

    public static const uint kParts = 4;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == 0) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.045, 0.11, 0.012));
            Aabb b1 = b0.moved(float3(0.0, -0.04, 0.012));
            Aabb b2 = Aabb.around(float3(0.0, 0.0, 0.02), float3(0.0, 0.0, 0.15), 0.01);
            Aabb b3 = Aabb.around(float3(0.0, -0.13, 0.02), float3(0.0, -0.02, 0.155), 0.009);
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.033 + 0.008, 0.008, 0.033 + 0.008));
            Aabb b5 = b4.turned(rotationAbout(float3(1.0, 0.0, 0.0), 20.0));
            Aabb b6 = b5.moved(float3(0.0, 0.0, 0.18));
            Aabb b7 = b1.join(b2);
            Aabb b8 = b7.join(b3);
            Aabb b9 = b8.join(b6);
            return b9;
        }
        if (part == 1) {
            Aabb b0 = Aabb.around(float3(0.0, -0.23492315, 0.094494976), float3(0.0, 0.28190777, 0.28260604), max(0.02, 0.027));
            return b0;
        }
        if (part == 2) {
            Aabb b0 = Aabb.around(float3(0.0, 0.26311392, 0.27576563), float3(0.0, 0.3664801, 0.31338784), max(0.03, 0.058));
            Aabb b1 = Aabb.centered(float3(0.0), float3(0.056 + 0.007, 0.007, 0.056 + 0.007));
            Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 20.0));
            Aabb b3 = b2.moved(float3(0.0, 0.3570832, 0.30996764));
            Aabb b4 = b0.join(b3);
            return b4;
        }
        Aabb b0 = Aabb.around(float3(0.0, 0.37828934, 0.30312723), float3(0.0, 0.5282893, 0.30312723), max(0.042, 0.006));
        return b0;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == 0) {
            float3 p0 = p - float3(0.0, -0.04, 0.012);
            R v1 = sdfBox<R>(p0, float3(0.045, 0.11, 0.012), 0.004, 1u);
            R v2 = sdfCapsule<R>(p, float3(0.0, 0.0, 0.02), float3(0.0, 0.0, 0.15), 0.01, 1u);
            R v3 = sdfCapsule<R>(p, float3(0.0, -0.13, 0.02), float3(0.0, -0.02, 0.155), 0.009, 1u);
            float3 p4 = p - float3(0.0, 0.0, 0.18);
            Frame f5 = rotated(p4, float3(1.0, 0.0, 0.0), 20.0);
            R v6 = sdfTorus<R>(f5.p, 0.033, 0.008, 1u);
            R v7 = f5.apply(v6);
            R v8 = R.opUnion(v1, v2);
            R v9 = R.opUnion(v8, v3);
            R v10 = R.opUnion(v9, v7);
            return v10;
        }
        if (part == 1) {
            R v0 = sdfCone<R>(p, float3(0.0, -0.23492315, 0.094494976), float3(0.0, 0.28190777, 0.28260604), 0.02, 0.027, 2u);
            return v0;
        }
        if (part == 2) {
            R v0 = sdfCone<R>(p, float3(0.0, 0.26311392, 0.27576563), float3(0.0, 0.3664801, 0.31338784), 0.03, 0.058, 1u);
            R v1 = sdfCone<R>(p, float3(0.0, 0.30070162, 0.28944644), float3(0.0, 0.37587705, 0.31680804), 0.022, 0.05, 1u);
            R v2 = R.opSubtract(v0, v1);
            float3 p3 = p - float3(0.0, 0.3570832, 0.30996764);
            Frame f4 = rotated(p3, float3(1.0, 0.0, 0.0), 20.0);
            R v5 = sdfTorus<R>(f4.p, 0.056, 0.007, 1u);
            R v6 = f4.apply(v5);
            R v7 = R.opUnion(v2, v6);
            return v7;
        }
        R v0 = sdfRoundCone<R>(p, float3(0.0, 0.37828934, 0.30312723), float3(0.0, 0.5282893, 0.30312723), 0.042, 0.006, 3u);
        return v0;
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
