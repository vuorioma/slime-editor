// Generated from slippers.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "sole" 2 "plush" (0 unused).
import sdf;

public struct SlimeSlippers : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(0.05, 0.135), 0.0));
        Aabb b1 = Aabb(float3(b0.lo.xy, -0.008), float3(b0.hi.xy, 0.008));
        Aabb b2 = b1.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b3 = b2.moved(float3(0.0, 0.008, 0.0));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b5 = b4.grown(float3(0.005));
        Aabb b6 = Aabb(min(b5.lo * float3(1.0, 0.6, 1.4), b5.hi * float3(1.0, 0.6, 1.4)), max(b5.lo * float3(1.0, 0.6, 1.4), b5.hi * float3(1.0, 0.6, 1.4)));
        Aabb b7 = b6.moved(float3(0.0, 0.016, 0.045));
        Aabb b8 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b9 = overlap(b7, b8);
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.048 + 0.006, 0.006, 0.048 + 0.006));
        Aabb b11 = Aabb(min(b10.lo * float3(1.0, 1.0, 0.5), b10.hi * float3(1.0, 1.0, 0.5)), max(b10.lo * float3(1.0, 1.0, 0.5), b10.hi * float3(1.0, 1.0, 0.5)));
        Aabb b12 = b11.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b13 = b12.moved(float3(0.0, 0.045, -0.03));
        Aabb b14 = b9.join(b13);
        Aabb b15 = b3.join(b14);
        Aabb b16 = b15.turned(rotationAbout(float3(0.0, 1.0, 0.0), -6.0));
        Aabb b17 = b16.moved(float3(-0.065, 0.0, 0.0));
        Aabb b18 = Aabb.centered(float3(0.0), float3(float2(0.05, 0.135), 0.0));
        Aabb b19 = Aabb(float3(b18.lo.xy, -0.008), float3(b18.hi.xy, 0.008));
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.008, 0.0));
        Aabb b22 = Aabb.centered(float3(0.0), float3(0.055));
        Aabb b23 = b22.grown(float3(0.005));
        Aabb b24 = Aabb(min(b23.lo * float3(1.0, 0.6, 1.4), b23.hi * float3(1.0, 0.6, 1.4)), max(b23.lo * float3(1.0, 0.6, 1.4), b23.hi * float3(1.0, 0.6, 1.4)));
        Aabb b25 = b24.moved(float3(0.0, 0.016, 0.045));
        Aabb b26 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b27 = overlap(b25, b26);
        Aabb b28 = Aabb.centered(float3(0.0), float3(0.048 + 0.006, 0.006, 0.048 + 0.006));
        Aabb b29 = Aabb(min(b28.lo * float3(1.0, 1.0, 0.5), b28.hi * float3(1.0, 1.0, 0.5)), max(b28.lo * float3(1.0, 1.0, 0.5), b28.hi * float3(1.0, 1.0, 0.5)));
        Aabb b30 = b29.turned(rotationAbout(float3(1.0, 0.0, 0.0), -20.0));
        Aabb b31 = b30.moved(float3(0.0, 0.045, -0.03));
        Aabb b32 = b27.join(b31);
        Aabb b33 = b21.join(b32);
        Aabb b34 = b33.turned(rotationAbout(float3(0.0, 1.0, 0.0), 6.0));
        Aabb b35 = b34.moved(float3(0.065, 0.0, 0.0));
        Aabb b36 = b17.join(b35);
        return b36;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(-0.065, 0.0, 0.0);
        Frame f1 = rotated(p0, float3(0.0, 1.0, 0.0), -6.0);
        float3 p2 = f1.p - float3(0.0, 0.008, 0.0);
        Frame f3 = rotated(p2, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e4 = extruded(f3.p, 0.008);
        R v5 = sdfSquircle<R>(e4.p, float2(0.05, 0.135), 3.0, 1u);
        R v6 = e4.apply(v5);
        R v7 = f3.apply(v6);
        float3 p8 = f1.p - float3(0.0, 0.016, 0.045);
        Frame f9 = scaledUneven(p8, float3(1.0, 0.6, 1.4));
        R v10 = sdfSphere<R>(f9.p, 0.055, 2u);
        R v11 = onion(v10, 0.005);
        R v12 = f9.apply(v11);
        R v13 = sdfPlane<R>(f1.p, float3(0.0, -1.0, 0.0), -0.016, 2u);
        R v14 = R.opIntersect(v12, v13);
        float3 p15 = f1.p - float3(0.0, 0.045, -0.03);
        Frame f16 = rotated(p15, float3(1.0, 0.0, 0.0), -20.0);
        Frame f17 = scaledUneven(f16.p, float3(1.0, 1.0, 0.5));
        R v18 = sdfTorus<R>(f17.p, 0.048, 0.006, 2u);
        R v19 = f17.apply(v18);
        R v20 = f16.apply(v19);
        R v21 = R.opUnion(v14, v20);
        R v22 = R.opUnion(v7, v21);
        R v23 = f1.apply(v22);
        float3 p24 = p - float3(0.065, 0.0, 0.0);
        Frame f25 = rotated(p24, float3(0.0, 1.0, 0.0), 6.0);
        float3 p26 = f25.p - float3(0.0, 0.008, 0.0);
        Frame f27 = rotated(p26, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e28 = extruded(f27.p, 0.008);
        R v29 = sdfSquircle<R>(e28.p, float2(0.05, 0.135), 3.0, 1u);
        R v30 = e28.apply(v29);
        R v31 = f27.apply(v30);
        float3 p32 = f25.p - float3(0.0, 0.016, 0.045);
        Frame f33 = scaledUneven(p32, float3(1.0, 0.6, 1.4));
        R v34 = sdfSphere<R>(f33.p, 0.055, 2u);
        R v35 = onion(v34, 0.005);
        R v36 = f33.apply(v35);
        R v37 = sdfPlane<R>(f25.p, float3(0.0, -1.0, 0.0), -0.016, 2u);
        R v38 = R.opIntersect(v36, v37);
        float3 p39 = f25.p - float3(0.0, 0.045, -0.03);
        Frame f40 = rotated(p39, float3(1.0, 0.0, 0.0), -20.0);
        Frame f41 = scaledUneven(f40.p, float3(1.0, 1.0, 0.5));
        R v42 = sdfTorus<R>(f41.p, 0.048, 0.006, 2u);
        R v43 = f41.apply(v42);
        R v44 = f40.apply(v43);
        R v45 = R.opUnion(v38, v44);
        R v46 = R.opUnion(v31, v45);
        R v47 = f25.apply(v46);
        R v48 = R.opUnion(v23, v47);
        return v48;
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
