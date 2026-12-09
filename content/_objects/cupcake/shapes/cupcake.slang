// Generated from cupcake.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "paper" 2 "cake" 3 "frosting" 4 "cherry" (0 unused).
import sdf;

public struct SlimeCupcake : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(max(0.025, 0.032), 0.0175, max(0.025, 0.032)));
        Aabb b1 = b0.moved(float3(0.0, 0.0175, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.032));
        Aabb b3 = Aabb(min(b2.lo * float3(1.0, 0.5, 1.0), b2.hi * float3(1.0, 0.5, 1.0)), max(b2.lo * float3(1.0, 0.5, 1.0), b2.hi * float3(1.0, 0.5, 1.0)));
        Aabb b4 = b3.moved(float3(0.0, 0.035, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.028), 0.0));
        Aabb b6 = b5.grown(float3(0.003));
        Aabb b7 = Aabb(float3(b6.lo.xy, -0.025), float3(b6.hi.xy, 0.025));
        Aabb b8 = b7.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b9 = Aabb(float3(b8.lo.x * max(1.0, 0.15), b8.lo.y, b8.lo.z * max(1.0, 0.15)), float3(b8.hi.x * max(1.0, 0.15), b8.hi.y, b8.hi.z * max(1.0, 0.15)));
        Aabb b10 = b9.aroundY();
        Aabb b11 = b10.moved(float3(0.0, 0.06, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.008));
        Aabb b13 = b12.moved(float3(0.0, 0.09, 0.0));
        float3 c14 = float3(0.0, 0.096, 0.0);
        float3 c15 = float3(0.002, 0.105, 0.0);
        float3 c16 = float3(0.01, 0.11, 0.0);
        Aabb b17 = Aabb.around(c14, c16, 0.0).join(Aabb.around(c15, c15, 0.0));
        Aabb b18 = b17.grown(float3((8e-04 * max(1.0, 1.0))));
        Aabb b19 = b13.join(b18);
        Aabb b20 = b1.join(b4);
        Aabb b21 = b20.join(b11);
        Aabb b22 = b21.join(b19);
        return b22;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.0175, 0.0);
        R v1 = sdfCone<R>(p0, 0.0175, 0.025, 0.032, 1u);
        Frame f2 = repeatedPolar(p, 20);
        float3 p3 = f2.p - float3(0.032, 0.0175, 0.0);
        R v4 = sdfCylinder<R>(p3, 0.002, 0.025, 0.0, 1u);
        R v5 = f2.apply(v4);
        R v6 = R.opSubtract(v1, v5);
        float3 p7 = p - float3(0.0, 0.035, 0.0);
        Frame f8 = scaledUneven(p7, float3(1.0, 0.5, 1.0));
        R v9 = sdfSphere<R>(f8.p, 0.032, 2u);
        R v10 = f8.apply(v9);
        float3 p11 = p - float3(0.0, 0.06, 0.0);
        Aabb b12 = Aabb.centered(float3(0.0), float3(float2(0.028), 0.0));
        Aabb b13 = b12.grown(float3(0.003));
        Aabb b14 = Aabb(float3(b13.lo.xy, -0.025), float3(b13.hi.xy, 0.025));
        Aabb b15 = b14.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b16 = Aabb(float3(b15.lo.x * max(1.0, 0.15), b15.lo.y, b15.lo.z * max(1.0, 0.15)), float3(b15.hi.x * max(1.0, 0.15), b15.hi.y, b15.hi.z * max(1.0, 0.15)));
        Frame f17 = twisted(p11, 700.0, no_diff(twistFactor(700.0, length(max(abs(b16.lo.xz), abs(b16.hi.xz))))));
        Aabb b18 = Aabb.centered(float3(0.0), float3(float2(0.028), 0.0));
        Aabb b19 = b18.grown(float3(0.003));
        Aabb b20 = Aabb(float3(b19.lo.xy, -0.025), float3(b19.hi.xy, 0.025));
        Aabb b21 = b20.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Frame f22 = tapered(f17.p, 1.0, 0.15, 0.025, no_diff(taperFactor(1.0, 0.15, 0.025, length(max(abs(b21.lo.xz), abs(b21.hi.xz))))));
        Frame f23 = rotated(f22.p, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e24 = extruded(f23.p, 0.025);
        R v25 = sdfStar<R>(e24.p, 0.028, 0.02, uint(8), 3u);
        R v26 = rounded(v25, 0.003);
        R v27 = e24.apply(v26);
        R v28 = f23.apply(v27);
        R v29 = f22.apply(v28);
        R v30 = f17.apply(v29);
        float3 p31 = p - float3(0.0, 0.09, 0.0);
        R v32 = sdfSphere<R>(p31, 0.008, 4u);
        float3 q33 = p;
        float3 c34 = float3(0.0, 0.096, 0.0);
        float3 c35 = float3(0.002, 0.105, 0.0);
        float3 c36 = float3(0.01, 0.11, 0.0);
        CurveHit h37 = CurveHit.start();
        h37 = no_diff(curveQuadratic(h37, q33, c34, c35, c36));
        R v38 = sdfWire<R>(q33, h37, 8e-04, 8e-04 * 1.0, 4u);
        R v39 = R.opUnion(v32, v38);
        R v40 = R.opUnion(v6, v10);
        R v41 = R.opUnion(v40, v30);
        R v42 = R.opUnion(v41, v39);
        return v42;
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
