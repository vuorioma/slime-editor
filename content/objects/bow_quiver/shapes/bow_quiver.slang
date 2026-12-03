// Generated from bow_quiver.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "leather" 3 "string" 4 "red" (0 unused).
import sdf;

public struct SealBowQuiver : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(float2(1.0 + 0.015), 0.0));
        Aabb b1 = b0.moved(float3(float2(0.0, -0.9), 0.0));
        Aabb b2 = Aabb(float3(b1.lo.xy, -0.0125), float3(b1.hi.xy, 0.0125));
        Aabb b3 = b2.turned(rotationAbout(float3(1.0, 0.0, 0.0), 90.0));
        Aabb b4 = b3.moved(float3(0.0, 0.015, 0.0));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.04, 0.0175, 0.02));
        Aabb b6 = b5.moved(float3(0.0, 0.015, 0.1));
        Aabb b7 = Aabb.around(float3(-0.72, 0.015, -0.207), float3(0.72, 0.015, -0.207), 0.0015);
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.05, 0.3, 0.05));
        Aabb b9 = Aabb.centered(float3(0.0), float3(1e5));
        Aabb b10 = overlap(b8, b9);
        Aabb b11 = b10.grown(float3(0.003));
        Aabb b12 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b13 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b14 = b13.moved(float3(0.006, 0.7, 0.0));
        Aabb b15 = b14.aroundY();
        Aabb b16 = b12.join(b15);
        Aabb b17 = b16.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b18 = b17.turned(rotationAbout(float3(0.0, 1.0, 0.0), 0.0));
        Aabb b19 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b20 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b21 = b20.moved(float3(0.006, 0.7, 0.0));
        Aabb b22 = b21.aroundY();
        Aabb b23 = b19.join(b22);
        Aabb b24 = b23.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b25 = b24.turned(rotationAbout(float3(0.0, 1.0, 0.0), 72.0));
        Aabb b26 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b27 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b28 = b27.moved(float3(0.006, 0.7, 0.0));
        Aabb b29 = b28.aroundY();
        Aabb b30 = b26.join(b29);
        Aabb b31 = b30.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b32 = b31.turned(rotationAbout(float3(0.0, 1.0, 0.0), 144.0));
        Aabb b33 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b34 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b35 = b34.moved(float3(0.006, 0.7, 0.0));
        Aabb b36 = b35.aroundY();
        Aabb b37 = b33.join(b36);
        Aabb b38 = b37.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b39 = b38.turned(rotationAbout(float3(0.0, 1.0, 0.0), 216.0));
        Aabb b40 = Aabb.around(float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004);
        Aabb b41 = Aabb.centered(float3(0.0), float3(0.006, 0.04, 5e-04));
        Aabb b42 = b41.moved(float3(0.006, 0.7, 0.0));
        Aabb b43 = b42.aroundY();
        Aabb b44 = b40.join(b43);
        Aabb b45 = b44.turned(rotationAbout(float3(0.0, 0.0, 1.0), -6.0));
        Aabb b46 = b45.turned(rotationAbout(float3(0.0, 1.0, 0.0), 288.0));
        Aabb b47 = b18.join(b25);
        Aabb b48 = b47.join(b32);
        Aabb b49 = b48.join(b39);
        Aabb b50 = b49.join(b46);
        Aabb b51 = b50.moved(float3(0.0, -0.3, 0.0));
        Aabb b52 = b11.join(b51);
        Aabb b53 = b52.turned(rotationAbout(float3(0.0, 0.0, 1.0), 80.0));
        Aabb b54 = b53.moved(float3(0.1, 0.06, 0.35));
        Aabb b55 = b4.join(b6);
        Aabb b56 = b55.join(b7);
        Aabb b57 = b56.join(b54);
        return b57;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.015, 0.0);
        Frame f1 = rotated(p0, float3(1.0, 0.0, 0.0), 90.0);
        Extrusion e2 = extruded(f1.p, 0.0125);
        float3 p3 = e2.p - float3(float2(0.0, -0.9), 0.0);
        R v4 = sdfArc<R>(p3, 1.0, 92.0, 0.015, 1u);
        R v5 = e2.apply(v4);
        R v6 = f1.apply(v5);
        float3 p7 = p - float3(0.0, 0.015, 0.1);
        R v8 = sdfBox<R>(p7, float3(0.04, 0.0175, 0.02), 0.012, 2u);
        R v9 = sdfCylinder<R>(p, float3(-0.72, 0.015, -0.207), float3(0.72, 0.015, -0.207), 0.0015, 0.0, 3u);
        float3 p10 = p - float3(0.1, 0.06, 0.35);
        Frame f11 = rotated(p10, float3(0.0, 0.0, 1.0), 80.0);
        R v12 = sdfCylinder<R>(f11.p, 0.05, 0.3, 0.01, 2u);
        R v13 = sdfPlane<R>(f11.p, float3(0.0, -1.0, 0.0), -0.29, 2u);
        R v14 = R.opIntersect(v12, v13);
        R v15 = onion(v14, 0.003);
        float3 p16 = f11.p - float3(0.0, -0.3, 0.0);
        Frame f17 = rotated(p16, float3(0.0, 1.0, 0.0), 0.0);
        Frame f18 = rotated(f17.p, float3(0.0, 0.0, 1.0), -6.0);
        R v19 = sdfCylinder<R>(f18.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f20 = repeatedPolar(f18.p, 3);
        float3 p21 = f20.p - float3(0.006, 0.7, 0.0);
        R v22 = sdfBox<R>(p21, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v23 = f20.apply(v22);
        R v24 = R.opUnion(v19, v23);
        R v25 = f18.apply(v24);
        R v26 = f17.apply(v25);
        Frame f27 = rotated(p16, float3(0.0, 1.0, 0.0), 72.0);
        Frame f28 = rotated(f27.p, float3(0.0, 0.0, 1.0), -6.0);
        R v29 = sdfCylinder<R>(f28.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f30 = repeatedPolar(f28.p, 3);
        float3 p31 = f30.p - float3(0.006, 0.7, 0.0);
        R v32 = sdfBox<R>(p31, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v33 = f30.apply(v32);
        R v34 = R.opUnion(v29, v33);
        R v35 = f28.apply(v34);
        R v36 = f27.apply(v35);
        Frame f37 = rotated(p16, float3(0.0, 1.0, 0.0), 144.0);
        Frame f38 = rotated(f37.p, float3(0.0, 0.0, 1.0), -6.0);
        R v39 = sdfCylinder<R>(f38.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f40 = repeatedPolar(f38.p, 3);
        float3 p41 = f40.p - float3(0.006, 0.7, 0.0);
        R v42 = sdfBox<R>(p41, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v43 = f40.apply(v42);
        R v44 = R.opUnion(v39, v43);
        R v45 = f38.apply(v44);
        R v46 = f37.apply(v45);
        Frame f47 = rotated(p16, float3(0.0, 1.0, 0.0), 216.0);
        Frame f48 = rotated(f47.p, float3(0.0, 0.0, 1.0), -6.0);
        R v49 = sdfCylinder<R>(f48.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f50 = repeatedPolar(f48.p, 3);
        float3 p51 = f50.p - float3(0.006, 0.7, 0.0);
        R v52 = sdfBox<R>(p51, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v53 = f50.apply(v52);
        R v54 = R.opUnion(v49, v53);
        R v55 = f48.apply(v54);
        R v56 = f47.apply(v55);
        Frame f57 = rotated(p16, float3(0.0, 1.0, 0.0), 288.0);
        Frame f58 = rotated(f57.p, float3(0.0, 0.0, 1.0), -6.0);
        R v59 = sdfCylinder<R>(f58.p, float3(0.0, 0.05, 0.0), float3(0.0, 0.75, 0.0), 0.004, 0.0, 1u);
        Frame f60 = repeatedPolar(f58.p, 3);
        float3 p61 = f60.p - float3(0.006, 0.7, 0.0);
        R v62 = sdfBox<R>(p61, float3(0.006, 0.04, 5e-04), 0.0, 4u);
        R v63 = f60.apply(v62);
        R v64 = R.opUnion(v59, v63);
        R v65 = f58.apply(v64);
        R v66 = f57.apply(v65);
        R v67 = R.opUnion(v26, v36);
        R v68 = R.opUnion(v67, v46);
        R v69 = R.opUnion(v68, v56);
        R v70 = R.opUnion(v69, v66);
        R v71 = R.opUnion(v15, v70);
        R v72 = f11.apply(v71);
        R v73 = R.opUnion(v6, v8);
        R v74 = R.opUnion(v73, v9);
        R v75 = R.opUnion(v74, v72);
        return v75;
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
