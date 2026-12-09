// Generated from chocolate_box.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "red" 2 "chocolate" 3 "gold" (0 unused).
import sdf;

public struct SlimeChocolateBox : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb(float3(-0.61 * 0.22, 0.0, 0.0), float3(0.61 * 0.22, 1.11 * 0.22, 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.025), float3(b0.hi.xy, 0.025));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.025, -0.121));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.022));
        Aabb b5 = Aabb(min(b4.lo * float3(1.0, 0.6, 1.0), b4.hi * float3(1.0, 0.6, 1.0)), max(b4.lo * float3(1.0, 0.6, 1.0), b4.hi * float3(1.0, 0.6, 1.0)));
        Aabb b6 = b5.aroundY().grown(float3(0.004, 0.0, 0.004) + float3(0.06, 0.0, 0.06) * (float3(3.0, 1.0, 2.0) - 1.0) * 0.5);
        Aabb b7 = b6.moved(float3(0.0, 0.018, 0.03));
        Aabb b8 = Aabb(float3(-0.61 * 0.23, 0.0, 0.0), float3(0.61 * 0.23, 1.11 * 0.23, 0.0));
        Aabb b9 = Aabb(float3(b8.lo.xy, -0.012), float3(b8.hi.xy, 0.012));
        Aabb b10 = b9.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b11 = b10.moved(float3(0.0, 0.012, -0.1265));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.025 + 0.007, 0.007, 0.025 + 0.007));
        Aabb b13 = Aabb(min(b12.lo * float3(1.0, 0.4, 0.6), b12.hi * float3(1.0, 0.4, 0.6)), max(b12.lo * float3(1.0, 0.4, 0.6), b12.hi * float3(1.0, 0.4, 0.6)));
        Aabb b14 = b13.moved(float3(0.0, 0.028, 0.03));
        Aabb b15 = Aabb.centered(float3(0.0), float3(0.02 + 0.006, 0.006, 0.02 + 0.006));
        Aabb b16 = Aabb(min(b15.lo * float3(1.0, 0.4, 0.6), b15.hi * float3(1.0, 0.4, 0.6)), max(b15.lo * float3(1.0, 0.4, 0.6), b15.hi * float3(1.0, 0.4, 0.6)));
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 1.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.03, 0.028, 0.03));
        Aabb b19 = b18.mirrored(true, false, false);
        Aabb b20 = b14.join(b19);
        Aabb b21 = b11.join(b20);
        Aabb b22 = b21.moved(float3(0.3, 0.0, 0.0));
        Aabb b23 = b3.join(b7);
        Aabb b24 = b23.join(b22);
        return b24;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.025, -0.121);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.025);
        R v3 = sdfHeart<R>(e2.p, 0.22, 1u);
        R v4 = e2.apply(v3);
        R v5 = f1.apply(v4);
        float3 p6 = p - float3(0.0, 0.01, 0.0);
        float3 p7 = p6 - float3(0.0, 0.025, -0.11);
        Frame f8 = rotated(p7, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e9 = extruded(f8.p, 0.025);
        R v10 = sdfHeart<R>(e9.p, 0.2, 1u);
        R v11 = e9.apply(v10);
        R v12 = f8.apply(v11);
        R v13 = R.opSubtract(v5, v12);
        float3 p14 = p - float3(0.0, 0.018, 0.03);
        Frame f15 = scattered(p14, float3(0.06, 0.0, 0.06), float3(3.0, 1.0, 2.0), float3(0.004, 0.0, 0.004), 30.0, 0.0);
        Frame f16 = scaledUneven(f15.p, float3(1.0, 0.6, 1.0));
        R v17 = sdfSphere<R>(f16.p, 0.022, 2u);
        R v18 = f16.apply(v17);
        R v19 = f15.apply(v18);
        float3 p20 = p - float3(0.3, 0.0, 0.0);
        float3 p21 = p20 - float3(0.0, 0.012, -0.1265);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e23 = extruded(f22.p, 0.012);
        R v24 = sdfHeart<R>(e23.p, 0.23, 1u);
        R v25 = e23.apply(v24);
        R v26 = f22.apply(v25);
        float3 p27 = p20 - float3(0.0, 0.028, 0.03);
        Frame f28 = scaledUneven(p27, float3(1.0, 0.4, 0.6));
        R v29 = sdfTorus<R>(f28.p, 0.025, 0.007, 3u);
        R v30 = f28.apply(v29);
        Frame f31 = mirrorAcross(p20, float3(1.0, 0.0, 0.0));
        float3 p32 = f31.p - float3(0.03, 0.028, 0.03);
        Frame f33 = rotated(p32, float3(0.0, 1.0, 0.0), 90.0);
        Frame f34 = scaledUneven(f33.p, float3(1.0, 0.4, 0.6));
        R v35 = sdfTorus<R>(f34.p, 0.02, 0.006, 3u);
        R v36 = f34.apply(v35);
        R v37 = f33.apply(v36);
        R v38 = f31.apply(v37);
        R v39 = R.opUnion(v30, v38);
        R v40 = R.opUnion(v26, v39);
        R v41 = R.opUnion(v13, v19);
        R v42 = R.opUnion(v41, v40);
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
