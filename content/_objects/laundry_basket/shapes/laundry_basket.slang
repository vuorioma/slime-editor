// Generated from laundry_basket.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wicker" (0 unused).
import sdf;

public struct SlimeLaundryBasket : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.21 + 0.009, 0.25, 0.21 + 0.009));
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.006, 0.25, 0.006));
        Aabb b2 = b1.moved(float3(0.222, 0.0, 0.0));
        Aabb b3 = b2.aroundY();
        Aabb b4 = b3.aroundY();
        Aabb b5 = b0.join(b4);
        Aabb b6 = Aabb(float3(b5.lo.x * max(0.85, 1.0), b5.lo.y, b5.lo.z * max(0.85, 1.0)), float3(b5.hi.x * max(0.85, 1.0), b5.hi.y, b5.hi.z * max(0.85, 1.0)));
        Aabb b7 = b6.moved(float3(0.0, 0.25, 0.0));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.18, 0.006, 0.18));
        Aabb b9 = b8.moved(float3(0.0, 0.006, 0.0));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.215 + 0.015, 0.015, 0.215 + 0.015));
        Aabb b11 = b10.moved(float3(0.0, 0.5, 0.0));
        Aabb b12 = Aabb.centered(float3(0.0), float3(0.04 + 0.006, 0.006, 0.04 + 0.006));
        Aabb b13 = b12.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b14 = b13.turned(rotationAbout(float3(0.0, 0.0, 1.0), 90.0));
        Aabb b15 = b14.moved(float3(0.215, 0.43, 0.0));
        Aabb b16 = b15.mirrored(true, false, false);
        Aabb b17 = b7.join(b9);
        Aabb b18 = b17.join(b11);
        Aabb b19 = b18.join(b16);
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.3));
        Aabb b21 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b22 = overlap(b20, b21);
        Aabb b23 = b22.moved(float3(0.0, -0.21, 0.0));
        Aabb b24 = Aabb.centered(float3(0.0), float3(0.02));
        Aabb b25 = b24.moved(float3(0.0, 0.1, 0.0));
        Aabb b26 = b23.join(b25);
        Aabb b27 = b26.turned(rotationAbout(float3(0.0, 0.0, 1.0), 4.0));
        Aabb b28 = b27.moved(float3(0.02, 0.52, 0.01));
        Aabb b29 = b19.join(b28);
        return b29;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.25, 0.0);
        Aabb b1 = Aabb.centered(float3(0.0), float3(0.21 + 0.009, 0.25, 0.21 + 0.009));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.006, 0.25, 0.006));
        Aabb b3 = b2.moved(float3(0.222, 0.0, 0.0));
        Aabb b4 = b3.aroundY();
        Aabb b5 = b4.aroundY();
        Aabb b6 = b1.join(b5);
        Frame f7 = tapered(p0, 0.85, 1.0, 0.25, no_diff(taperFactor(0.85, 1.0, 0.25, length(max(abs(b6.lo.xz), abs(b6.hi.xz))))));
        R v8 = sdfTube<R>(f7.p, 0.21, 0.009, 0.25, 1u);
        Aabb b9 = Aabb.centered(float3(0.0), float3(0.006, 0.25, 0.006));
        Aabb b10 = b9.moved(float3(0.222, 0.0, 0.0));
        Aabb b11 = b10.aroundY();
        Frame f12 = twisted(f7.p, 120.0, no_diff(twistFactor(120.0, length(max(abs(b11.lo.xz), abs(b11.hi.xz))))));
        Frame f13 = repeatedPolar(f12.p, 36);
        float3 p14 = f13.p - float3(0.222, 0.0, 0.0);
        R v15 = sdfCylinder<R>(p14, 0.006, 0.25, 0.0, 1u);
        R v16 = f13.apply(v15);
        R v17 = f12.apply(v16);
        R v18 = R.opUnion(v8, v17);
        R v19 = f7.apply(v18);
        float3 p20 = p - float3(0.0, 0.006, 0.0);
        R v21 = sdfCylinder<R>(p20, 0.18, 0.006, 0.0, 1u);
        float3 p22 = p - float3(0.0, 0.5, 0.0);
        R v23 = sdfTorus<R>(p22, 0.215, 0.015, 1u);
        Frame f24 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p25 = f24.p - float3(0.215, 0.43, 0.0);
        Frame f26 = rotated(p25, float3(0.0, 0.0, 1.0), 90.0);
        Frame f27 = rotated(f26.p, float3(1.0, 0.0, 0.0), 90.0);
        R v28 = sdfCappedTorus<R>(f27.p, 0.04, 0.006, 110.0, 1u);
        R v29 = f27.apply(v28);
        R v30 = f26.apply(v29);
        R v31 = f24.apply(v30);
        R v32 = R.opUnion(v19, v21);
        R v33 = R.opUnion(v32, v23);
        R v34 = R.opUnion(v33, v31);
        float3 p35 = p - float3(0.02, 0.52, 0.01);
        Frame f36 = rotated(p35, float3(0.0, 0.0, 1.0), 4.0);
        float3 p37 = f36.p - float3(0.0, -0.21, 0.0);
        R v38 = sdfSphere<R>(p37, 0.3, 1u);
        R v39 = sdfPlane<R>(p37, float3(0.0, -1.0, 0.0), -0.215, 1u);
        R v40 = R.opIntersect(v38, v39);
        float3 p41 = f36.p - float3(0.0, 0.1, 0.0);
        R v42 = sdfSphere<R>(p41, 0.02, 1u);
        R v43 = R.opUnion(v40, v42);
        R v44 = f36.apply(v43);
        R v45 = R.opUnion(v34, v44);
        return v45;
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
