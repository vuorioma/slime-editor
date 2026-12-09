// Generated from pineapple.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "skin" 2 "leaf" (0 unused).
import sdf;

public struct SlimePineapple : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.065, 0.09, 0.065));
        Aabb b1 = b0.grown(float3(abs(0.003)));
        Aabb b2 = b1.moved(float3(0.0, 0.09, 0.0));
        float3 c3 = float3(0.0, 0.0, 0.0);
        float3 c4 = float3(0.03, 0.05, 0.0);
        float3 c5 = float3(0.07, 0.09, 0.0);
        Aabb b6 = Aabb.around(c3, c5, 0.0).join(Aabb.around(c4, c4, 0.0));
        Aabb b7 = b6.grown(float3((0.008 * max(1.0, 0.0))));
        Aabb b8 = b7.aroundY();
        Aabb b9 = b8.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        float3 c10 = float3(0.0, 0.0, 0.0);
        float3 c11 = float3(0.03, 0.07, 0.0);
        float3 c12 = float3(0.05, 0.125, 0.0);
        Aabb b13 = Aabb.around(c10, c12, 0.0).join(Aabb.around(c11, c11, 0.0));
        Aabb b14 = b13.grown(float3((0.008 * max(1.0, 0.0))));
        Aabb b15 = b14.aroundY();
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), 20.0));
        float3 c17 = float3(0.0, 0.0, 0.0);
        float3 c18 = float3(0.03, 0.09, 0.0);
        float3 c19 = float3(0.03, 0.16, 0.0);
        Aabb b20 = Aabb.around(c17, c19, 0.0).join(Aabb.around(c18, c18, 0.0));
        Aabb b21 = b20.grown(float3((0.008 * max(1.0, 0.0))));
        Aabb b22 = b21.aroundY();
        Aabb b23 = b22.turned(rotationAbout(float3(0.0, 1.0, 0.0), 40.0));
        Aabb b24 = b9.join(b16);
        Aabb b25 = b24.join(b23);
        Aabb b26 = b25.moved(float3(0.0, 0.17, 0.0));
        Aabb b27 = b2.join(b26);
        return b27;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.09, 0.0);
        R v1 = sdfEllipsoid<R>(p0, float3(0.065, 0.09, 0.065), 1u);
        R v2 = displaced(v1, p0, 0.003, 70.0);
        float3 p3 = p - float3(0.0, 0.17, 0.0);
        Frame f4 = rotated(p3, float3(0.0, 1.0, 0.0), 0.0);
        Frame f5 = repeatedPolar(f4.p, 6);
        float3 q6 = f5.p;
        float3 c7 = float3(0.0, 0.0, 0.0);
        float3 c8 = float3(0.03, 0.05, 0.0);
        float3 c9 = float3(0.07, 0.09, 0.0);
        CurveHit h10 = CurveHit.start();
        h10 = no_diff(curveQuadratic(h10, q6, c7, c8, c9));
        R v11 = sdfWire<R>(q6, h10, 0.008, 0.008 * 0.0, 2u);
        R v12 = f5.apply(v11);
        R v13 = f4.apply(v12);
        Frame f14 = rotated(p3, float3(0.0, 1.0, 0.0), 20.0);
        Frame f15 = repeatedPolar(f14.p, 6);
        float3 q16 = f15.p;
        float3 c17 = float3(0.0, 0.0, 0.0);
        float3 c18 = float3(0.03, 0.07, 0.0);
        float3 c19 = float3(0.05, 0.125, 0.0);
        CurveHit h20 = CurveHit.start();
        h20 = no_diff(curveQuadratic(h20, q16, c17, c18, c19));
        R v21 = sdfWire<R>(q16, h20, 0.008, 0.008 * 0.0, 2u);
        R v22 = f15.apply(v21);
        R v23 = f14.apply(v22);
        Frame f24 = rotated(p3, float3(0.0, 1.0, 0.0), 40.0);
        Frame f25 = repeatedPolar(f24.p, 6);
        float3 q26 = f25.p;
        float3 c27 = float3(0.0, 0.0, 0.0);
        float3 c28 = float3(0.03, 0.09, 0.0);
        float3 c29 = float3(0.03, 0.16, 0.0);
        CurveHit h30 = CurveHit.start();
        h30 = no_diff(curveQuadratic(h30, q26, c27, c28, c29));
        R v31 = sdfWire<R>(q26, h30, 0.008, 0.008 * 0.0, 2u);
        R v32 = f25.apply(v31);
        R v33 = f24.apply(v32);
        R v34 = R.opUnion(v13, v23);
        R v35 = R.opUnion(v34, v33);
        R v36 = R.opUnion(v2, v35);
        return v36;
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
