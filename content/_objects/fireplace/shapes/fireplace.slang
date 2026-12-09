// Generated from fireplace.slime by the Slime compiler (slime/src/slime/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "brick" 2 "soot" 3 "stone" 4 "wood" 5 "wax" 6 "flame" 7 "iron" 8 "log" 9 "fire" (0 unused).
import sdf;

public struct SlimeFireplace : IShape {
    public struct Params {
    }

    public static Aabb bounds(Params prm) {
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.8, 0.6, 0.225));
        Aabb b1 = b0.moved(float3(0.0, 0.6, 0.0));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.39, 0.4, 0.01));
        Aabb b3 = b2.moved(float3(0.0, 0.4, -0.05));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.9, 0.03, 0.2));
        Aabb b5 = b4.moved(float3(0.0, 0.03, 0.28));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.9, 0.03, 0.275));
        Aabb b7 = b6.moved(float3(0.0, 1.22, 0.03));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.025, 0.07, 0.025));
        Aabb b9 = b8.moved(float3(0.7, 1.32, 0.05));
        Aabb b10 = b9.mirrored(true, false, false);
        Aabb b11 = Aabb(float3(-0.008, -0.008, 0.0), float3(0.008, 1.7320508 * (0.008 - 0.0015) + 0.0015, 0.0));
        float r12 = max(abs(b11.lo.x + 0.0), abs(b11.hi.x + 0.0));
        Aabb b13 = Aabb(float3(-r12, b11.lo.y, -r12), float3(r12, b11.hi.y, r12));
        Aabb b14 = b13.moved(float3(0.7, 1.405, 0.05));
        Aabb b15 = b14.mirrored(true, false, false);
        Aabb b16 = Aabb.centered(float3(0.0), float3(0.3, 0.015, 0.125));
        Aabb b17 = b16.moved(float3(0.0, 0.06, 0.1));
        Aabb b18 = Aabb.around(float3(-0.25, 0.1, 0.15), float3(0.25, 0.12, 0.05), 0.05);
        Aabb b19 = Aabb.around(float3(-0.25, 0.12, 0.03), float3(0.25, 0.1, 0.17), 0.045);
        Aabb b20 = b18.join(b19);
        Aabb b21 = Aabb(float3(-0.1, -0.1, 0.0), float3(0.1, 1.7320508 * (0.1 - 0.02) + 0.02, 0.0));
        float r22 = max(abs(b21.lo.x + 0.0), abs(b21.hi.x + 0.0));
        Aabb b23 = Aabb(float3(-r22, b21.lo.y, -r22), float3(r22, b21.hi.y, r22));
        Aabb b24 = Aabb(min(b23.lo * float3(1.0, 2.4, 1.0), b23.hi * float3(1.0, 2.4, 1.0)), max(b23.lo * float3(1.0, 2.4, 1.0), b23.hi * float3(1.0, 2.4, 1.0)));
        Aabb b25 = b24.moved(float3(0.0, 0.22, 0.1));
        Aabb b26 = Aabb(float3(-0.06, -0.06, 0.0), float3(0.06, 1.7320508 * (0.06 - 0.012) + 0.012, 0.0));
        float r27 = max(abs(b26.lo.x + 0.0), abs(b26.hi.x + 0.0));
        Aabb b28 = Aabb(float3(-r27, b26.lo.y, -r27), float3(r27, b26.hi.y, r27));
        Aabb b29 = Aabb(min(b28.lo * float3(1.0, 2.0, 1.0), b28.hi * float3(1.0, 2.0, 1.0)), max(b28.lo * float3(1.0, 2.0, 1.0), b28.hi * float3(1.0, 2.0, 1.0)));
        Aabb b30 = b29.moved(float3(0.12, 0.18, 0.12));
        Aabb b31 = Aabb(float3(-0.06, -0.06, 0.0), float3(0.06, 1.7320508 * (0.06 - 0.012) + 0.012, 0.0));
        float r32 = max(abs(b31.lo.x + 0.0), abs(b31.hi.x + 0.0));
        Aabb b33 = Aabb(float3(-r32, b31.lo.y, -r32), float3(r32, b31.hi.y, r32));
        Aabb b34 = Aabb(min(b33.lo * float3(1.0, 2.2, 1.0), b33.hi * float3(1.0, 2.2, 1.0)), max(b33.lo * float3(1.0, 2.2, 1.0), b33.hi * float3(1.0, 2.2, 1.0)));
        Aabb b35 = b34.moved(float3(-0.12, 0.18, 0.08));
        Aabb b36 = b25.join(b30);
        Aabb b37 = b36.join(b35);
        Aabb b38 = b1.join(b3);
        Aabb b39 = b38.join(b5);
        Aabb b40 = b39.join(b7);
        Aabb b41 = b40.join(b10);
        Aabb b42 = b41.join(b15);
        Aabb b43 = b42.join(b17);
        Aabb b44 = b43.join(b20);
        Aabb b45 = b44.join(b37);
        return b45;
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 p0 = p - float3(0.0, 0.6, 0.0);
        R v1 = sdfBox<R>(p0, float3(0.8, 0.6, 0.225), 0.01, 1u);
        float3 p2 = p - float3(0.0, 0.3, 0.12);
        R v3 = sdfBox<R>(p2, float3(0.4, 0.3, 0.2), 0.02, 1u);
        float3 p4 = p - float3(0.0, 0.6, 0.12);
        R v5 = sdfCylinder<R>(p4, float3(0.0, 0.0, -0.2), float3(0.0, 0.0, 0.2), 0.4, 0.0, 1u);
        float3 p6 = p - float3(0.0, 0.6, 0.225);
        float3 p7 = repeatCentered(p6, float3(0.0, 0.075, 0.0), float3(1.0, 16.0, 1.0));
        R v8 = sdfBox<R>(p7, float3(0.85, 0.004, 0.005), 0.0, 1u);
        R v9 = R.opSubtract(v1, v3);
        R v10 = R.opSubtract(v9, v5);
        R v11 = R.opSubtract(v10, v8);
        float3 p12 = p - float3(0.0, 0.4, -0.05);
        R v13 = sdfBox<R>(p12, float3(0.39, 0.4, 0.01), 0.0, 2u);
        float3 p14 = p - float3(0.0, 0.03, 0.28);
        R v15 = sdfBox<R>(p14, float3(0.9, 0.03, 0.2), 0.01, 3u);
        float3 p16 = p - float3(0.0, 1.22, 0.03);
        R v17 = sdfBox<R>(p16, float3(0.9, 0.03, 0.275), 0.012, 4u);
        Frame f18 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p19 = f18.p - float3(0.7, 1.32, 0.05);
        R v20 = sdfCylinder<R>(p19, 0.025, 0.07, 0.004, 5u);
        R v21 = f18.apply(v20);
        Frame f22 = mirrorAcross(p, float3(1.0, 0.0, 0.0));
        float3 p23 = f22.p - float3(0.7, 1.405, 0.05);
        Frame f24 = revolved(p23, 0.0);
        R v25 = sdfEgg<R>(f24.p, 0.008, 0.0015, 6u);
        R v26 = f24.apply(v25);
        R v27 = f22.apply(v26);
        float3 p28 = p - float3(0.0, 0.06, 0.1);
        R v29 = sdfBox<R>(p28, float3(0.3, 0.015, 0.125), 0.005, 7u);
        R v30 = sdfCylinder<R>(p, float3(-0.25, 0.1, 0.15), float3(0.25, 0.12, 0.05), 0.05, 0.015, 8u);
        R v31 = sdfCylinder<R>(p, float3(-0.25, 0.12, 0.03), float3(0.25, 0.1, 0.17), 0.045, 0.015, 8u);
        R v32 = R.opUnion(v30, v31);
        float3 p33 = p - float3(0.0, 0.22, 0.1);
        Frame f34 = scaledUneven(p33, float3(1.0, 2.4, 1.0));
        Frame f35 = revolved(f34.p, 0.0);
        R v36 = sdfEgg<R>(f35.p, 0.1, 0.02, 9u);
        R v37 = f35.apply(v36);
        R v38 = f34.apply(v37);
        float3 p39 = p - float3(0.12, 0.18, 0.12);
        Frame f40 = scaledUneven(p39, float3(1.0, 2.0, 1.0));
        Frame f41 = revolved(f40.p, 0.0);
        R v42 = sdfEgg<R>(f41.p, 0.06, 0.012, 9u);
        R v43 = f41.apply(v42);
        R v44 = f40.apply(v43);
        float3 p45 = p - float3(-0.12, 0.18, 0.08);
        Frame f46 = scaledUneven(p45, float3(1.0, 2.2, 1.0));
        Frame f47 = revolved(f46.p, 0.0);
        R v48 = sdfEgg<R>(f47.p, 0.06, 0.012, 9u);
        R v49 = f47.apply(v48);
        R v50 = f46.apply(v49);
        R v51 = R.opUnion(v38, v44);
        R v52 = R.opUnion(v51, v50);
        R v53 = R.opUnion(v11, v13);
        R v54 = R.opUnion(v53, v15);
        R v55 = R.opUnion(v54, v17);
        R v56 = R.opUnion(v55, v21);
        R v57 = R.opUnion(v56, v27);
        R v58 = R.opUnion(v57, v29);
        R v59 = R.opUnion(v58, v32);
        R v60 = R.opUnion(v59, v52);
        return v60;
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
