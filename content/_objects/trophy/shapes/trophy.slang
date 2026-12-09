// Generated from trophy.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "black" 2 "gold" (0 unused).
import sdf;

public struct SlimeTrophy : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.08, 0.025, 0.08));
        Aabb b1 = b0.moved(float3(0.0, 0.025, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.06, 0.02, 0.06));
        Aabb b3 = b2.moved(float3(0.0, 0.07, 0.0));
        Aabb b4 = b1.join(b3);
        Aabb b5 = Aabb.centered(float3(0.0), float3(float2(0.015), 0.0));
        Aabb b6 = Aabb(float3(b5.lo.xy, -0.002), float3(b5.hi.xy, 0.002));
        Aabb b7 = b6.moved(float3(0.0, 0.07, 0.0605));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.035, 0.01, 0.035));
        Aabb b9 = b8.moved(float3(0.0, 0.1, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(max(0.025, 0.012), 0.05, max(0.025, 0.012)));
        Aabb b11 = b10.moved(float3(0.0, 0.16, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b13 = b12.moved(float3(0.0, 0.21, 0.0));
        Aabb b14 = Aabb(float3(-(0.08 + 0.003)), float3((0.08 + 0.003), min(0.03 + 0.003, (0.08 + 0.003)), (0.08 + 0.003)));
        Aabb b15 = b14.moved(float3(0.0, 0.3, 0.0));
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.074 + 0.005, 0.005, 0.074 + 0.005));
        Aabb b17 = b16.moved(float3(0.0, 0.33, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(0.04 + 0.005, 0.005, 0.04 + 0.005));
        Aabb b19 = b18.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b20 = b19.turned(rotationAbout(float3(0.0, 0.0, 1.0), -90.0));
        Aabb b21 = b20.moved(float3(0.085, 0.29, 0.0));
        Aabb b22 = b21.mirrored(true, false, false);
        Aabb b23 = b7.join(b9);
        Aabb b24 = b23.join(b11);
        Aabb b25 = b24.join(b13);
        Aabb b26 = b25.join(b15);
        Aabb b27 = b26.join(b17);
        Aabb b28 = b27.join(b22);
        Aabb b29 = b4.join(b28);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.08, 0.025, 0.08), 0.006, 1u);
        float3 p2 = p - float3(0.0, 0.07, 0.0);
        R v3 = sdfBox<R>(p2, float3(0.06, 0.02, 0.06), 0.006, 1u);
        R v4 = R.opUnion(v1, v3);
        float3 p5 = p - float3(0.0, 0.07, 0.0605);
        Extrusion e6 = extruded(p5, 0.002);
        R v7 = sdfStar<R>(e6.p, 0.015, 0.006, uint(5), 2u);
        R v8 = e6.apply(v7);
        float3 p9 = p - float3(0.0, 0.1, 0.0);
        R v10 = sdfCylinder<R>(p9, 0.035, 0.01, 0.006, 2u);
        float3 p11 = p - float3(0.0, 0.16, 0.0);
        R v12 = sdfCone<R>(p11, 0.05, 0.025, 0.012, 2u);
        Frame f13 = repeatedPolar(p11, 8);
        float3 p14 = f13.p - float3(0.026, 0.0, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.004, 0.06, 0.0, 2u);
        R v16 = f13.apply(v15);
        R v17 = R.opSubtract(v12, v16);
        float3 p18 = p - float3(0.0, 0.21, 0.0);
        R v19 = sdfSphere<R>(p18, 0.02, 2u);
        float3 p20 = p - float3(0.0, 0.3, 0.0);
        R v21 = sdfBowl<R>(p20, 0.08, 0.03, 0.003, 2u);
        float3 p22 = p - float3(0.0, 0.33, 0.0);
        R v23 = sdfTorus<R>(p22, 0.074, 0.005, 2u);
        Frame f24 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p25 = f24.p - float3(0.085, 0.29, 0.0);
        Frame f26 = rotated(p25, float3(0.0, 0.0, 1.0), -90.0);
        Frame f27 = rotated(f26.p, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfCappedTorus<R>(f27.p, 0.04, 0.005, 100.0, 2u);
        R v29 = f27.apply(v28);
        R v30 = f26.apply(v29);
        R v31 = f24.apply(v30);
        R v32 = R.opUnion(v8, v10);
        R v33 = R.opUnion(v32, v17);
        R v34 = R.opUnion(v33, v19);
        R v35 = R.opUnion(v34, v21);
        R v36 = R.opUnion(v35, v23);
        R v37 = R.opUnion(v36, v31);
        R v38 = R.opUnion(v4, v37);
        return v38;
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
