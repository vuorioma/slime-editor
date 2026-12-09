// Generated from toy_rocket.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "white" 2 "red" 3 "brass" 4 "glass" 5 "steel" 6 "flame" (0 unused).
import sdf;

public struct SlimeToyRocket : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.07, 0.17, 0.07));
        Aabb b1 = b0.moved(float3(0.0, 0.3, 0.0));
        Aabb b2 = Aabb(min(min(min(min(min(float3(float2(0.0, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.066, 0.04), 0.0)), float3(float2(0.045, 0.09), 0.0)), float3(float2(0.02, 0.12), 0.0)), float3(float2(0.0, 0.13), 0.0)), max(max(max(max(max(float3(float2(0.0, 0.0), 0.0), float3(float2(0.07, 0.0), 0.0)), float3(float2(0.066, 0.04), 0.0)), float3(float2(0.045, 0.09), 0.0)), float3(float2(0.02, 0.12), 0.0)), float3(float2(0.0, 0.13), 0.0)));
        float r3 = max(abs(b2.lo.x + 0.0), abs(b2.hi.x + 0.0));
        Aabb b4 = Aabb(float3(-r3, b2.lo.y, -r3), float3(r3, b2.hi.y, r3));
        Aabb b5 = b4.moved(float3(0.0, 0.47, 0.0));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.072, 0.015, 0.072));
        Aabb b7 = b6.moved(float3(0.0, 0.2, 0.0));
        Aabb b8 = Aabb(min(min(min(float3(float2(0.0, 0.06), 0.0), float3(float2(0.08, 0.0), 0.0)), float3(float2(0.08, 0.06), 0.0)), float3(float2(0.0, 0.22), 0.0)), max(max(max(float3(float2(0.0, 0.06), 0.0), float3(float2(0.08, 0.0), 0.0)), float3(float2(0.08, 0.06), 0.0)), float3(float2(0.0, 0.22), 0.0)));
        Aabb b9 = b8.grown(float3(0.004));
        Aabb b10 = Aabb(float3(b9.lo.xy, -0.006), float3(b9.hi.xy, 0.006));
        Aabb b11 = b10.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b12 = b11.moved(float3(0.06, 0.0, 0.0));
        Aabb b13 = b12.aroundY();
        Aabb b14 = b5.join(b7);
        Aabb b15 = b14.join(b13);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.03 + 0.004, 0.004, 0.03 + 0.004));
        Aabb b17 = b16.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b18 = b17.moved(float3(0.0, 0.36, 0.069));
        Aabb b19 = Aabb.centered(float3(0.0), float3(0.028, 0.005, 0.028));
        Aabb b20 = b19.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b21 = b20.moved(float3(0.0, 0.36, 0.067));
        Aabb b22 = Aabb.centered(float3(0.0), float3(max(0.03, 0.045), 0.02, max(0.03, 0.045)));
        Aabb b23 = b22.moved(float3(0.0, 0.115, 0.0));
        Aabb b24 = Aabb(float3(-0.025, -0.025, 0.0), float3(0.025, 1.7320508 * (0.025 - 0.006) + 0.006, 0.0));
        float r25 = max(abs(b24.lo.x + 0.0), abs(b24.hi.x + 0.0));
        Aabb b26 = Aabb(float3(-r25, b24.lo.y, -r25), float3(r25, b24.hi.y, r25));
        Aabb b27 = Aabb(min(b26.lo * float3(1.0, 1.6, 1.0), b26.hi * float3(1.0, 1.6, 1.0)), max(b26.lo * float3(1.0, 1.6, 1.0), b26.hi * float3(1.0, 1.6, 1.0)));
        Aabb b28 = b27.turned(rotationAbout(float3(1.0, 0.0, 0.0), 180.0));
        Aabb b29 = b28.moved(float3(0.0, 0.07, 0.0));
        Aabb b30 = b1.join(b15);
        Aabb b31 = b30.join(b18);
        Aabb b32 = b31.join(b21);
        Aabb b33 = b32.join(b23);
        Aabb b34 = b33.join(b29);
        return b34;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.3, 0.0);
        R v1 = sdfCylinder<R>(p0, 0.07, 0.17, 0.02, 1u);
        float3 p2 = p - float3(0.0, 0.47, 0.0);
        Frame f3 = revolved(p2, 0.0);
        float2 corners4[6] = { float2(0.0, 0.0), float2(0.07, 0.0), float2(0.066, 0.04), float2(0.045, 0.09), float2(0.02, 0.12), float2(0.0, 0.13) };
        R v5 = sdfPolygon<R, 6>(f3.p, corners4, 2u);
        R v6 = f3.apply(v5);
        float3 p7 = p - float3(0.0, 0.2, 0.0);
        R v8 = sdfCylinder<R>(p7, 0.072, 0.015, 0.0, 2u);
        Frame f9 = repeatedPolar(p, 3);
        float3 p10 = f9.p - float3(0.06, 0.0, 0.0);
        Frame f11 = rotated(p10, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e12 = extruded(f11.p, 0.006);
        float2 corners13[4] = { float2(0.0, 0.06), float2(0.08, 0.0), float2(0.08, 0.06), float2(0.0, 0.22) };
        R v14 = sdfPolygon<R, 4>(e12.p, corners13, 2u);
        R v15 = rounded(v14, 0.004);
        R v16 = e12.apply(v15);
        R v17 = f11.apply(v16);
        R v18 = f9.apply(v17);
        R v19 = R.opUnion(v6, v8);
        R v20 = R.opUnion(v19, v18);
        float3 p21 = p - float3(0.0, 0.36, 0.069);
        Frame f22 = rotated(p21, float3(1.0, 0.0, 0.0), 90.0);
        R v23 = sdfTorus<R>(f22.p, 0.03, 0.004, 3u);
        R v24 = f22.apply(v23);
        float3 p25 = p - float3(0.0, 0.36, 0.067);
        Frame f26 = rotated(p25, float3(1.0, 0.0, 0.0), 90.0);
        R v27 = sdfCylinder<R>(f26.p, 0.028, 0.005, 0.0, 4u);
        R v28 = f26.apply(v27);
        float3 p29 = p - float3(0.0, 0.115, 0.0);
        R v30 = sdfCone<R>(p29, 0.02, 0.03, 0.045, 5u);
        float3 p31 = p - float3(0.0, 0.07, 0.0);
        Frame f32 = rotated(p31, float3(1.0, 0.0, 0.0), 180.0);
        Frame f33 = scaledUneven(f32.p, float3(1.0, 1.6, 1.0));
        Frame f34 = revolved(f33.p, 0.0);
        R v35 = sdfEgg<R>(f34.p, 0.025, 0.006, 6u);
        R v36 = f34.apply(v35);
        R v37 = f33.apply(v36);
        R v38 = f32.apply(v37);
        R v39 = R.opUnion(v1, v20);
        R v40 = R.opUnion(v39, v24);
        R v41 = R.opUnion(v40, v28);
        R v42 = R.opUnion(v41, v30);
        R v43 = R.opUnion(v42, v38);
        return v43;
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
