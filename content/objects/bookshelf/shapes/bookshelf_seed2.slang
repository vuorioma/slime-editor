// Generated from bookshelf.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "book-blue" 3 "book-purple" 4 "book-tan" 5 "book-white" 6 "book-red" 7 "book-green" (0 unused).
import sdf;

public struct SealBookshelf_seed2 : IShapeParts {
    public struct Params {
    }

    public static const uint kParts = 5;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == 0) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.025, 1.0, 0.8));
            Aabb b1 = b0.moved(float3(-0.15, 1.0, 0.0));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.175, 1.0, 0.02));
            Aabb b3 = b2.moved(float3(0.0, 1.0, 0.78));
            Aabb b4 = b3.mirrored(false, false, true);
            Aabb b5 = Aabb.centered(float3(0.0), float3(0.175, 0.02, 0.76));
            Aabb b6 = b5.grown(float3(0.0, 0.49, 0.0) * (float3(1.0, 5.0, 1.0) - 1.0) * 0.5);
            Aabb b7 = b6.moved(float3(0.0, 1.0, 0.0));
            Aabb b8 = b1.join(b4);
            Aabb b9 = b8.join(b7);
            return b9;
        }
        if (part == 1) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.16700536, 0.02278942));
            Aabb b1 = b0.moved(float3(0.02, 0.20700537, -0.69972813));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.16464649, 0.022917127));
            Aabb b3 = b2.moved(float3(0.02, 0.2046465, -0.64902157));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.121149644, 0.02761678));
            Aabb b5 = b4.moved(float3(0.02, 0.16114965, -0.5934877));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.14295854, 0.0398396));
            Aabb b7 = b6.moved(float3(0.02, 0.18295854, -0.22103131));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.13553873, 0.028383935));
            Aabb b9 = b8.moved(float3(0.02, 0.17553873, -0.14780776));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.14779755, 0.02629461));
            Aabb b11 = b10.moved(float3(0.02, 0.18779756, -0.08812922));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        if (part == 2) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.14496979, 0.030975727));
            Aabb b1 = b0.moved(float3(0.02, 0.6749698, -0.6505831));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.14951926, 0.021594392));
            Aabb b3 = b2.moved(float3(0.02, 0.67951924, -0.5930129));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.1650188, 0.03917495));
            Aabb b5 = b4.moved(float3(0.02, 0.69501877, -0.52724355));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.18850796, 0.03399848));
            Aabb b7 = b6.moved(float3(0.02, 0.71850795, -0.14907014));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.12118717, 0.025973681));
            Aabb b9 = b8.moved(float3(0.02, 0.6511872, -0.084097974));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.15288225, 0.02489498));
            Aabb b11 = b10.moved(float3(0.02, 0.68288225, -0.028229317));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        if (part == 3) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.12908573, 0.024625374));
            Aabb b1 = b0.moved(float3(0.02, 1.1490858, -0.6947841));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.1481618, 0.024834549));
            Aabb b3 = b2.moved(float3(0.02, 1.1681617, -0.6403241));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.1703019, 0.022301134));
            Aabb b5 = b4.moved(float3(0.02, 1.1903019, -0.58818847));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.14796762, 0.024708606));
            Aabb b7 = b6.moved(float3(0.02, 1.1679677, -0.23617873));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.17921735, 0.03788113));
            Aabb b9 = b8.moved(float3(0.02, 1.1992173, -0.168589));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.13400953, 0.028431555));
            Aabb b11 = b10.moved(float3(0.02, 1.1540096, -0.09727631));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.13751268, 0.028117036));
        Aabb b1 = b0.moved(float3(0.02, 1.6475127, -0.56630033));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.14179632, 0.026222307));
        Aabb b3 = b2.moved(float3(0.02, 1.6517963, -0.50696105));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.17222916, 0.03711675));
        Aabb b5 = b4.moved(float3(0.02, 1.6822292, -0.438622));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.1264098, 0.039248712));
        Aabb b7 = b6.moved(float3(0.02, 1.6364098, -0.05725652));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.14299402, 0.033925664));
        Aabb b9 = b8.moved(float3(0.02, 1.652994, 0.020917857));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.15147957, 0.03881909));
        Aabb b11 = b10.moved(float3(0.02, 1.6614796, 0.098662615));
        Aabb b12 = b1.join(b3);
        Aabb b13 = b12.join(b5);
        Aabb b14 = b13.join(b7);
        Aabb b15 = b14.join(b9);
        Aabb b16 = b15.join(b11);
        return b16;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == 0) {
            float3 p0 = p - float3(-0.15, 1.0, 0.0);
            R v1 = sdfBox<R>(p0, float3(0.025, 1.0, 0.8), 0.0, 1u);
            Frame f2 = mirrorAcross(p, float3(0.0, 0.0, 1.0));
            float3 p3 = f2.p - float3(0.0, 1.0, 0.78);
            R v4 = sdfBox<R>(p3, float3(0.175, 1.0, 0.02), 0.005, 1u);
            R v5 = f2.apply(v4);
            float3 p6 = p - float3(0.0, 1.0, 0.0);
            float3 p7 = repeatCentered(p6, float3(0.0, 0.49, 0.0), float3(1.0, 5.0, 1.0));
            R v8 = sdfBox<R>(p7, float3(0.175, 0.02, 0.76), 0.005, 1u);
            R v9 = R.opUnion(v1, v5);
            R v10 = R.opUnion(v9, v8);
            return v10;
        }
        if (part == 1) {
            float3 p0 = p - float3(0.02, 0.20700537, -0.69972813);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.16700536, 0.02278942), 0.004, 2u);
            float3 p2 = p - float3(0.02, 0.2046465, -0.64902157);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.16464649, 0.022917127), 0.004, 3u);
            float3 p4 = p - float3(0.02, 0.16114965, -0.5934877);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.121149644, 0.02761678), 0.004, 4u);
            float3 p6 = p - float3(0.02, 0.18295854, -0.22103131);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.14295854, 0.0398396), 0.004, 5u);
            float3 p8 = p - float3(0.02, 0.17553873, -0.14780776);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.13553873, 0.028383935), 0.004, 3u);
            float3 p10 = p - float3(0.02, 0.18779756, -0.08812922);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.14779755, 0.02629461), 0.004, 4u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        if (part == 2) {
            float3 p0 = p - float3(0.02, 0.6749698, -0.6505831);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.14496979, 0.030975727), 0.004, 4u);
            float3 p2 = p - float3(0.02, 0.67951924, -0.5930129);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.14951926, 0.021594392), 0.004, 5u);
            float3 p4 = p - float3(0.02, 0.69501877, -0.52724355);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.1650188, 0.03917495), 0.004, 5u);
            float3 p6 = p - float3(0.02, 0.71850795, -0.14907014);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.18850796, 0.03399848), 0.004, 6u);
            float3 p8 = p - float3(0.02, 0.6511872, -0.084097974);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.12118717, 0.025973681), 0.004, 2u);
            float3 p10 = p - float3(0.02, 0.68288225, -0.028229317);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.15288225, 0.02489498), 0.004, 7u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        if (part == 3) {
            float3 p0 = p - float3(0.02, 1.1490858, -0.6947841);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.12908573, 0.024625374), 0.004, 3u);
            float3 p2 = p - float3(0.02, 1.1681617, -0.6403241);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.1481618, 0.024834549), 0.004, 2u);
            float3 p4 = p - float3(0.02, 1.1903019, -0.58818847);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.1703019, 0.022301134), 0.004, 2u);
            float3 p6 = p - float3(0.02, 1.1679677, -0.23617873);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.14796762, 0.024708606), 0.004, 6u);
            float3 p8 = p - float3(0.02, 1.1992173, -0.168589);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.17921735, 0.03788113), 0.004, 2u);
            float3 p10 = p - float3(0.02, 1.1540096, -0.09727631);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.13400953, 0.028431555), 0.004, 3u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        float3 p0 = p - float3(0.02, 1.6475127, -0.56630033);
        R v1 = sdfBox<R>(p0, float3(0.11, 0.13751268, 0.028117036), 0.004, 6u);
        float3 p2 = p - float3(0.02, 1.6517963, -0.50696105);
        R v3 = sdfBox<R>(p2, float3(0.11, 0.14179632, 0.026222307), 0.004, 5u);
        float3 p4 = p - float3(0.02, 1.6822292, -0.438622);
        R v5 = sdfBox<R>(p4, float3(0.11, 0.17222916, 0.03711675), 0.004, 3u);
        float3 p6 = p - float3(0.02, 1.6364098, -0.05725652);
        R v7 = sdfBox<R>(p6, float3(0.11, 0.1264098, 0.039248712), 0.004, 3u);
        float3 p8 = p - float3(0.02, 1.652994, 0.020917857);
        R v9 = sdfBox<R>(p8, float3(0.11, 0.14299402, 0.033925664), 0.004, 3u);
        float3 p10 = p - float3(0.02, 1.6614796, 0.098662615);
        R v11 = sdfBox<R>(p10, float3(0.11, 0.15147957, 0.03881909), 0.004, 5u);
        R v12 = R.opUnion(v1, v3);
        R v13 = R.opUnion(v12, v5);
        R v14 = R.opUnion(v13, v7);
        R v15 = R.opUnion(v14, v9);
        R v16 = R.opUnion(v15, v11);
        return v16;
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
