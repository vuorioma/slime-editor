// Generated from bookshelf.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "wood" 2 "book-green" 3 "book-white" 4 "book-tan" 5 "book-red" 6 "book-purple" 7 "book-blue" (0 unused).
import sdf;

public struct SealBookshelf : IShapeParts {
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
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.18160471, 0.025115147));
            Aabb b1 = b0.moved(float3(0.02, 0.22160472, -0.6436463));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.15022977, 0.020228159));
            Aabb b3 = b2.moved(float3(0.02, 0.19022977, -0.59330297));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.1767998, 0.022612523));
            Aabb b5 = b4.moved(float3(0.02, 0.21679981, -0.5454623));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.18208112, 0.029963853));
            Aabb b7 = b6.moved(float3(0.02, 0.22208112, -0.18788593));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.13789622, 0.029112525));
            Aabb b9 = b8.moved(float3(0.02, 0.17789623, -0.12380954));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.15200399, 0.024302924));
            Aabb b11 = b10.moved(float3(0.02, 0.192004, -0.06539409));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        if (part == 2) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.13480459, 0.038651746));
            Aabb b1 = b0.moved(float3(0.02, 0.6648046, -0.6978849));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.17589828, 0.028369715));
            Aabb b3 = b2.moved(float3(0.02, 0.7058983, -0.6258635));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.15631442, 0.026740938));
            Aabb b5 = b4.moved(float3(0.02, 0.6863144, -0.56575286));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.122315146, 0.039473582));
            Aabb b7 = b6.moved(float3(0.02, 0.65231514, -0.19453831));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.16978452, 0.032598242));
            Aabb b9 = b8.moved(float3(0.02, 0.6997845, -0.11746648));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.16175131, 0.03226241));
            Aabb b11 = b10.moved(float3(0.02, 0.6917513, -0.047605824));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        if (part == 3) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.16343564, 0.036448456));
            Aabb b1 = b0.moved(float3(0.02, 1.1834357, -0.6449795));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.18501434, 0.03169851));
            Aabb b3 = b2.moved(float3(0.02, 1.2050143, -0.57183254));
            Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.12931944, 0.026000163));
            Aabb b5 = b4.moved(float3(0.02, 1.1493194, -0.5091339));
            Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.15289195, 0.03768164));
            Aabb b7 = b6.moved(float3(0.02, 1.172892, -0.14045206));
            Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.15759033, 0.03771039));
            Aabb b9 = b8.moved(float3(0.02, 1.1775904, -0.060060024));
            Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.17738838, 0.03890524));
            Aabb b11 = b10.moved(float3(0.02, 1.1973884, 0.021555608));
            Aabb b12 = b1.join(b3);
            Aabb b13 = b12.join(b5);
            Aabb b14 = b13.join(b7);
            Aabb b15 = b14.join(b9);
            Aabb b16 = b15.join(b11);
            return b16;
        }
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.11, 0.16182728, 0.030336158));
        Aabb b1 = b0.moved(float3(0.02, 1.6718273, -0.57363933));
        Aabb b2 = Aabb.centered(float3(0.0), float3(0.11, 0.1675889, 0.038719647));
        Aabb b3 = b2.moved(float3(0.02, 1.6775889, -0.49958348));
        Aabb b4 = Aabb.centered(float3(0.0), float3(0.11, 0.13216111, 0.0203843));
        Aabb b5 = b4.moved(float3(0.02, 1.6421611, -0.43547952));
        Aabb b6 = Aabb.centered(float3(0.0), float3(0.11, 0.18109782, 0.020395799));
        Aabb b7 = b6.moved(float3(0.02, 1.6910979, -0.08969943));
        Aabb b8 = Aabb.centered(float3(0.0), float3(0.11, 0.16789551, 0.021828683));
        Aabb b9 = b8.moved(float3(0.02, 1.6778955, -0.042474955));
        Aabb b10 = Aabb.centered(float3(0.0), float3(0.11, 0.148099, 0.029972052));
        Aabb b11 = b10.moved(float3(0.02, 1.658099, 0.014325783));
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
            float3 p0 = p - float3(0.02, 0.22160472, -0.6436463);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.18160471, 0.025115147), 0.004, 2u);
            float3 p2 = p - float3(0.02, 0.19022977, -0.59330297);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.15022977, 0.020228159), 0.004, 3u);
            float3 p4 = p - float3(0.02, 0.21679981, -0.5454623);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.1767998, 0.022612523), 0.004, 3u);
            float3 p6 = p - float3(0.02, 0.22208112, -0.18788593);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.18208112, 0.029963853), 0.004, 4u);
            float3 p8 = p - float3(0.02, 0.17789623, -0.12380954);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.13789622, 0.029112525), 0.004, 2u);
            float3 p10 = p - float3(0.02, 0.192004, -0.06539409);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.15200399, 0.024302924), 0.004, 5u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        if (part == 2) {
            float3 p0 = p - float3(0.02, 0.6648046, -0.6978849);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.13480459, 0.038651746), 0.004, 5u);
            float3 p2 = p - float3(0.02, 0.7058983, -0.6258635);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.17589828, 0.028369715), 0.004, 3u);
            float3 p4 = p - float3(0.02, 0.6863144, -0.56575286);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.15631442, 0.026740938), 0.004, 6u);
            float3 p6 = p - float3(0.02, 0.65231514, -0.19453831);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.122315146, 0.039473582), 0.004, 6u);
            float3 p8 = p - float3(0.02, 0.6997845, -0.11746648);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.16978452, 0.032598242), 0.004, 7u);
            float3 p10 = p - float3(0.02, 0.6917513, -0.047605824);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.16175131, 0.03226241), 0.004, 4u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        if (part == 3) {
            float3 p0 = p - float3(0.02, 1.1834357, -0.6449795);
            R v1 = sdfBox<R>(p0, float3(0.11, 0.16343564, 0.036448456), 0.004, 7u);
            float3 p2 = p - float3(0.02, 1.2050143, -0.57183254);
            R v3 = sdfBox<R>(p2, float3(0.11, 0.18501434, 0.03169851), 0.004, 4u);
            float3 p4 = p - float3(0.02, 1.1493194, -0.5091339);
            R v5 = sdfBox<R>(p4, float3(0.11, 0.12931944, 0.026000163), 0.004, 6u);
            float3 p6 = p - float3(0.02, 1.172892, -0.14045206);
            R v7 = sdfBox<R>(p6, float3(0.11, 0.15289195, 0.03768164), 0.004, 3u);
            float3 p8 = p - float3(0.02, 1.1775904, -0.060060024);
            R v9 = sdfBox<R>(p8, float3(0.11, 0.15759033, 0.03771039), 0.004, 2u);
            float3 p10 = p - float3(0.02, 1.1973884, 0.021555608);
            R v11 = sdfBox<R>(p10, float3(0.11, 0.17738838, 0.03890524), 0.004, 2u);
            R v12 = R.opUnion(v1, v3);
            R v13 = R.opUnion(v12, v5);
            R v14 = R.opUnion(v13, v7);
            R v15 = R.opUnion(v14, v9);
            R v16 = R.opUnion(v15, v11);
            return v16;
        }
        float3 p0 = p - float3(0.02, 1.6718273, -0.57363933);
        R v1 = sdfBox<R>(p0, float3(0.11, 0.16182728, 0.030336158), 0.004, 7u);
        float3 p2 = p - float3(0.02, 1.6775889, -0.49958348);
        R v3 = sdfBox<R>(p2, float3(0.11, 0.1675889, 0.038719647), 0.004, 6u);
        float3 p4 = p - float3(0.02, 1.6421611, -0.43547952);
        R v5 = sdfBox<R>(p4, float3(0.11, 0.13216111, 0.0203843), 0.004, 3u);
        float3 p6 = p - float3(0.02, 1.6910979, -0.08969943);
        R v7 = sdfBox<R>(p6, float3(0.11, 0.18109782, 0.020395799), 0.004, 5u);
        float3 p8 = p - float3(0.02, 1.6778955, -0.042474955);
        R v9 = sdfBox<R>(p8, float3(0.11, 0.16789551, 0.021828683), 0.004, 3u);
        float3 p10 = p - float3(0.02, 1.658099, 0.014325783);
        R v11 = sdfBox<R>(p10, float3(0.11, 0.148099, 0.029972052), 0.004, 6u);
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
