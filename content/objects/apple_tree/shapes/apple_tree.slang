// Generated from apple_tree.seal by the SEAL compiler (seal/src/seal/SlangShape.cpp): edit that file.
// Material slots: 0 "default" 1 "grass" 2 "bark" 3 "leaves" 4 "apple" 5 "stem" (0 unused).
import sdf;

// The numbers of 2 parts alike, a row each.
static const float kSealAppleTreeRows3[] = {
    4.877342, 7.9691095, 0.17991039, 0.24, 1.84, 1.28, 1.84, 57.043262, 1.44, -0.672,
    6.6754937, 7.6570673, 0.28969547, 0.3, 2.3, 1.6, 2.3, 346.9774, 1.8, -0.84,
};
float kSealAppleTreeRows3At(uint i) { return kSealAppleTreeRows3[i]; }

public struct SealAppleTree : IShapeParts {
    public struct Params {
    }

    public static const uint kParts = 7;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == 0) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(10.0, 0.25, 10.0));
            Aabb b1 = b0.moved(-((b0.lo + b0.hi) * 0.5 + float3(0.0, 1.0, 0.0) * (b0.hi - b0.lo) * 0.5));
            return b1;
        }
        if (part == 1) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(max(1.2, 0.3), 0.7, max(1.2, 0.3)));
            Aabb b1 = b0.moved(-((b0.lo + b0.hi) * 0.5 + float3(0.0, -1.0, 0.0) * (b0.hi - b0.lo) * 0.5));
            float3 c2 = float3(0.0, 0.0, 0.0);
            float3 c3 = float3(0.4, 1.4, 0.2);
            float3 c4 = float3(0.15, 2.6, -0.05);
            float3 c5 = float3(-0.2, 3.4, -0.2);
            float3 c6 = float3(0.1, 4.4, 0.1);
            Aabb b7 = Aabb.around(c2, c4, 0.0).join(Aabb.around(c3, c3, 0.0)).join(Aabb.around(c4, c6, 0.0).join(Aabb.around(c5, c5, 0.0)));
            Aabb b8 = b7.grown(float3((0.75 * max(1.0, 0.55))));
            float3 c9 = float3(0.4, 0.0, 0.3);
            float3 c10 = float3(-0.4, 1.2, 0.4);
            float3 c11 = float3(-0.25, 2.4, -0.4);
            float3 c12 = float3(0.3, 3.2, -0.3);
            float3 c13 = float3(0.2, 4.1, 0.2);
            Aabb b14 = Aabb.around(c9, c11, 0.0).join(Aabb.around(c10, c10, 0.0)).join(Aabb.around(c11, c13, 0.0).join(Aabb.around(c12, c12, 0.0)));
            Aabb b15 = b14.grown(float3((0.4 * max(1.0, 0.6))));
            float3 c16 = float3(0.3, 0.8, 0.0);
            float3 c17 = float3(1.4, 0.15, 0.15);
            float3 c18 = float3(3.6, -0.12, 0.3);
            Aabb b19 = Aabb.around(c16, c18, 0.0).join(Aabb.around(c17, c17, 0.0));
            Aabb b20 = b19.grown(float3((0.32 * max(1.0, 0.25))));
            Aabb b21 = b20.aroundY();
            float3 c22 = float3(0.2, 3.9, 0.0);
            float3 c23 = float3(0.9742601, 4.464274, -0.06096156);
            Aabb b24 = Aabb.around(c22, c23, 0.0);
            Aabb b25 = b24.grown(float3((0.33 * max(1.0, 0.85))));
            Aabb b26 = b25.aroundY();
            float3 c27 = float3(0.1, 4.3, 0.1);
            float3 c28 = float3(0.43608364, 6.696449, 0.121938124);
            float3 c29 = float3(1.0426039, 8.57954, 0.041327313);
            float3 c30 = cornerIn(c27, c28, 0.5);
            float3 c31 = cornerOut(c28, c29, 0.5);
            Aabb b32 = Aabb.around(c27, c30, 0.0).join(Aabb.around(c30, c31, 0.0).join(Aabb.around(c28, c28, 0.0))).join(Aabb.around(c31, c29, 0.0));
            Aabb b33 = b32.grown(float3((0.22 * max(1.0, 0.4))));
            float3 c34 = float3(0.43608364, 6.696449, 0.121938124);
            float3 c35 = float3(0.6413756, 7.0485525, 0.7568776);
            float3 c36 = float3(0.9958083, 7.400656, 1.3222716);
            float3 c37 = cornerIn(c34, c35, 0.2);
            float3 c38 = cornerOut(c35, c36, 0.2);
            Aabb b39 = Aabb.around(c34, c37, 0.0).join(Aabb.around(c37, c38, 0.0).join(Aabb.around(c35, c35, 0.0))).join(Aabb.around(c38, c36, 0.0));
            Aabb b40 = b39.grown(float3((0.05 * max(1.0, 0.5))));
            Aabb b41 = b33.join(b40);
            Aabb b42 = b41.grown(float3(0.06 * 0.25));
            Aabb b43 = b1.join(b8);
            Aabb b44 = b43.join(b15);
            Aabb b45 = b44.join(b21);
            Aabb b46 = b45.join(b26);
            Aabb b47 = b46.join(b42);
            Aabb b48 = b47.grown(float3(0.3 * 0.25));
            Aabb b49 = b48.grown(float3(abs(0.02)));
            return b49;
        }
        if (part == 2) {
            float3 c0 = float3(0.2, 3.9, 0.0);
            float3 c1 = float3(1.7485203, 5.028548, -0.12192312);
            float3 c2 = float3(3.3210535, 5.6031413, 0.017291857);
            float3 c3 = float3(4.315841, 6.274173, 0.027992142);
            float3 c4 = cornerIn(c0, c1, 1.0);
            float3 c5 = cornerOut(c1, c2, 1.0);
            float3 c6 = cornerIn(c1, c2, 1.0);
            float3 c7 = cornerOut(c2, c3, 1.0);
            Aabb b8 = Aabb.around(c0, c4, 0.0).join(Aabb.around(c4, c5, 0.0).join(Aabb.around(c1, c1, 0.0))).join(Aabb.around(c5, c6, 0.0)).join(Aabb.around(c6, c7, 0.0).join(Aabb.around(c2, c2, 0.0))).join(Aabb.around(c7, c3, 0.0));
            Aabb b9 = b8.grown(float3((0.33 * max(1.0, 0.4))));
            float3 c10 = float3(3.8184474, 5.9386573, 0.022642);
            float3 c11 = float3(4.329471, 6.9098997, 0.09709229);
            float3 c12 = float3(4.877342, 7.619109, 0.17991039);
            float3 c13 = cornerIn(c10, c11, 0.5);
            float3 c14 = cornerOut(c11, c12, 0.5);
            Aabb b15 = Aabb.around(c10, c13, 0.0).join(Aabb.around(c13, c14, 0.0).join(Aabb.around(c11, c11, 0.0))).join(Aabb.around(c14, c12, 0.0));
            Aabb b16 = b15.grown(float3((0.1 * max(1.0, 0.4))));
            float3 c17 = float3(4.329471, 6.9098997, 0.09709229);
            float3 c18 = float3(4.4317923, 7.2620034, 0.75524646);
            float3 c19 = float3(4.672257, 7.614107, 1.3763851);
            float3 c20 = cornerIn(c17, c18, 0.2);
            float3 c21 = cornerOut(c18, c19, 0.2);
            Aabb b22 = Aabb.around(c17, c20, 0.0).join(Aabb.around(c20, c21, 0.0).join(Aabb.around(c18, c18, 0.0))).join(Aabb.around(c21, c19, 0.0));
            Aabb b23 = b22.grown(float3((0.05 * max(1.0, 0.5))));
            Aabb b24 = b16.join(b23);
            Aabb b25 = b24.grown(float3(0.06 * 0.25));
            float3 c26 = float3(4.315841, 6.274173, 0.027992142);
            float3 c27 = float3(5.574394, 6.9455175, 0.12919171);
            float3 c28 = float3(6.6754937, 7.3070674, 0.28969547);
            float3 c29 = cornerIn(c26, c27, 0.5);
            float3 c30 = cornerOut(c27, c28, 0.5);
            Aabb b31 = Aabb.around(c26, c29, 0.0).join(Aabb.around(c29, c30, 0.0).join(Aabb.around(c27, c27, 0.0))).join(Aabb.around(c30, c28, 0.0));
            Aabb b32 = b31.grown(float3((0.12 * max(1.0, 0.4))));
            float3 c33 = float3(5.574394, 6.9455175, 0.12919171);
            float3 c34 = float3(5.7555056, 7.2976213, 0.77540666);
            float3 c35 = float3(6.1341186, 7.6497245, 1.3295251);
            float3 c36 = cornerIn(c33, c34, 0.2);
            float3 c37 = cornerOut(c34, c35, 0.2);
            Aabb b38 = Aabb.around(c33, c36, 0.0).join(Aabb.around(c36, c37, 0.0).join(Aabb.around(c34, c34, 0.0))).join(Aabb.around(c37, c35, 0.0));
            Aabb b39 = b38.grown(float3((0.05 * max(1.0, 0.5))));
            Aabb b40 = b32.join(b39);
            Aabb b41 = b40.grown(float3(0.06 * 0.25));
            Aabb b42 = b9.join(b25);
            Aabb b43 = b42.join(b41);
            Aabb b44 = b43.grown(float3(0.15 * 0.25));
            Aabb b45 = b44.aroundY();
            return b45;
        }
        if (part < 5) {
            uint row = part - 3;
            Aabb b0 = Aabb.centered(float3(0.0), float3(kSealAppleTreeRows3At(row * 10 + 4), kSealAppleTreeRows3At(row * 10 + 5), kSealAppleTreeRows3At(row * 10 + 6)));
            Aabb b1 = b0.grown(float3(abs(kSealAppleTreeRows3At(row * 10 + 3))));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.065, 0.058, 0.065));
            Aabb b3 = b2.moved(float3(0.0, -0.075, 0.0));
            Aabb b4 = Aabb.around(float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006);
            Aabb b5 = b3.join(b4);
            Aabb b6 = b5.moved(float3(kSealAppleTreeRows3At(row * 10 + 8), kSealAppleTreeRows3At(row * 10 + 9), 0.0));
            Aabb b7 = b6.aroundY();
            Aabb b8 = b7.turned(rotationAbout(float3(0.0, 1.0, 0.0), kSealAppleTreeRows3At(row * 10 + 7)));
            Aabb b9 = b1.join(b8);
            Aabb b10 = b9.moved(float3(kSealAppleTreeRows3At(row * 10 + 0), kSealAppleTreeRows3At(row * 10 + 1), kSealAppleTreeRows3At(row * 10 + 2)));
            Aabb b11 = b10.aroundY();
            return b11;
        }
        if (part == 5) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(2.99, 2.08, 2.99));
            Aabb b1 = b0.grown(float3(abs(0.39)));
            Aabb b2 = Aabb.centered(float3(0.0), float3(0.065, 0.058, 0.065));
            Aabb b3 = b2.moved(float3(0.0, -0.075, 0.0));
            Aabb b4 = Aabb.around(float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006);
            Aabb b5 = b3.join(b4);
            Aabb b6 = b5.moved(float3(2.34, -1.092, 0.0));
            Aabb b7 = b6.aroundY();
            Aabb b8 = b7.turned(rotationAbout(float3(0.0, 1.0, 0.0), 31.190596));
            Aabb b9 = b1.join(b8);
            Aabb b10 = b9.moved(float3(1.0426039, 8.929541, 0.041327313));
            return b10;
        }
        Aabb b0 = Aabb.centered(float3(0.0), float3(0.065, 0.058, 0.065));
        Aabb b1 = b0.moved(float3(0.0, -0.075, 0.0));
        Aabb b2 = Aabb.around(float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006);
        Aabb b3 = b1.join(b2);
        Aabb b4 = b3.moved(float3(3.0, 0.1, 0.8));
        Aabb b5 = Aabb.centered(float3(0.0), float3(0.065, 0.058, 0.065));
        Aabb b6 = b5.moved(float3(0.0, -0.075, 0.0));
        Aabb b7 = Aabb.around(float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006);
        Aabb b8 = b6.join(b7);
        Aabb b9 = b8.moved(float3(5.6, 0.1, -1.2));
        Aabb b10 = b4.join(b9);
        Aabb b11 = b10.aroundY();
        return b11;
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == 0) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(10.0, 0.25, 10.0));
            float3 p1 = p + (b0.lo + b0.hi) * 0.5 + float3(0.0, 1.0, 0.0) * (b0.hi - b0.lo) * 0.5;
            R v2 = sdfCylinder<R>(p1, 10.0, 0.25, 0.2, 1u);
            return v2;
        }
        if (part == 1) {
            Aabb b0 = Aabb.centered(float3(0.0), float3(max(1.2, 0.3), 0.7, max(1.2, 0.3)));
            float3 p1 = p + (b0.lo + b0.hi) * 0.5 + float3(0.0, -1.0, 0.0) * (b0.hi - b0.lo) * 0.5;
            R v2 = sdfCone<R>(p1, 0.7, 1.2, 0.3, 2u);
            float3 q3 = p;
            float3 c4 = float3(0.0, 0.0, 0.0);
            float3 c5 = float3(0.4, 1.4, 0.2);
            float3 c6 = float3(0.15, 2.6, -0.05);
            float3 c7 = float3(-0.2, 3.4, -0.2);
            float3 c8 = float3(0.1, 4.4, 0.1);
            CurveHit h9 = CurveHit.start();
            h9 = no_diff(curveQuadratic(h9, q3, c4, c5, c6));
            h9 = no_diff(curveQuadratic(h9, q3, c6, c7, c8));
            R v10 = sdfWire<R>(q3, h9, 0.75, 0.75 * 0.55, 2u);
            float3 q11 = p;
            float3 c12 = float3(0.4, 0.0, 0.3);
            float3 c13 = float3(-0.4, 1.2, 0.4);
            float3 c14 = float3(-0.25, 2.4, -0.4);
            float3 c15 = float3(0.3, 3.2, -0.3);
            float3 c16 = float3(0.2, 4.1, 0.2);
            CurveHit h17 = CurveHit.start();
            h17 = no_diff(curveQuadratic(h17, q11, c12, c13, c14));
            h17 = no_diff(curveQuadratic(h17, q11, c14, c15, c16));
            R v18 = sdfWire<R>(q11, h17, 0.4, 0.4 * 0.6, 2u);
            Frame f19 = repeatedPolar(p, 7);
            float3 q20 = f19.p;
            float3 c21 = float3(0.3, 0.8, 0.0);
            float3 c22 = float3(1.4, 0.15, 0.15);
            float3 c23 = float3(3.6, -0.12, 0.3);
            CurveHit h24 = CurveHit.start();
            h24 = no_diff(curveQuadratic(h24, q20, c21, c22, c23));
            R v25 = sdfWire<R>(q20, h24, 0.32, 0.32 * 0.25, 2u);
            R v26 = f19.apply(v25);
            Frame f27 = repeatedPolar(p, 6);
            float3 q28 = f27.p;
            float3 c29 = float3(0.2, 3.9, 0.0);
            float3 c30 = float3(0.9742601, 4.464274, -0.06096156);
            CurveHit h31 = CurveHit.start();
            h31 = no_diff(curveLine(h31, q28, c29, c30));
            R v32 = sdfWire<R>(q28, h31, 0.33, 0.33 * 0.85, 2u);
            R v33 = f27.apply(v32);
            float3 q34 = p;
            float3 c35 = float3(0.1, 4.3, 0.1);
            float3 c36 = float3(0.43608364, 6.696449, 0.121938124);
            float3 c37 = float3(1.0426039, 8.57954, 0.041327313);
            float3 c38 = cornerIn(c35, c36, 0.5);
            float3 c39 = cornerOut(c36, c37, 0.5);
            CurveHit h40 = CurveHit.start();
            h40 = no_diff(curveLine(h40, q34, c35, c38));
            h40 = no_diff(curveQuadratic(h40, q34, c38, c36, c39));
            h40 = no_diff(curveLine(h40, q34, c39, c37));
            R v41 = sdfWire<R>(q34, h40, 0.22, 0.22 * 0.4, 2u);
            float3 q42 = p;
            float3 c43 = float3(0.43608364, 6.696449, 0.121938124);
            float3 c44 = float3(0.6413756, 7.0485525, 0.7568776);
            float3 c45 = float3(0.9958083, 7.400656, 1.3222716);
            float3 c46 = cornerIn(c43, c44, 0.2);
            float3 c47 = cornerOut(c44, c45, 0.2);
            CurveHit h48 = CurveHit.start();
            h48 = no_diff(curveLine(h48, q42, c43, c46));
            h48 = no_diff(curveQuadratic(h48, q42, c46, c44, c47));
            h48 = no_diff(curveLine(h48, q42, c47, c45));
            R v49 = sdfWire<R>(q42, h48, 0.05, 0.05 * 0.5, 2u);
            R v50 = R.opSmoothUnion(v41, v49, 0.06);
            R v51 = R.opSmoothUnion(v2, v10, 0.3);
            R v52 = R.opSmoothUnion(v51, v18, 0.3);
            R v53 = R.opSmoothUnion(v52, v26, 0.3);
            R v54 = R.opSmoothUnion(v53, v33, 0.3);
            R v55 = R.opSmoothUnion(v54, v50, 0.3);
            R v56 = withNoise3(v55, p, 0.02, 1.5, 2, noise3Factor(0.02, 1.5, 2));
            return v56;
        }
        if (part == 2) {
            Frame f0 = repeatedPolar(p, 6);
            float3 q1 = f0.p;
            float3 c2 = float3(0.2, 3.9, 0.0);
            float3 c3 = float3(1.7485203, 5.028548, -0.12192312);
            float3 c4 = float3(3.3210535, 5.6031413, 0.017291857);
            float3 c5 = float3(4.315841, 6.274173, 0.027992142);
            float3 c6 = cornerIn(c2, c3, 1.0);
            float3 c7 = cornerOut(c3, c4, 1.0);
            float3 c8 = cornerIn(c3, c4, 1.0);
            float3 c9 = cornerOut(c4, c5, 1.0);
            CurveHit h10 = CurveHit.start();
            h10 = no_diff(curveLine(h10, q1, c2, c6));
            h10 = no_diff(curveQuadratic(h10, q1, c6, c3, c7));
            h10 = no_diff(curveLine(h10, q1, c7, c8));
            h10 = no_diff(curveQuadratic(h10, q1, c8, c4, c9));
            h10 = no_diff(curveLine(h10, q1, c9, c5));
            R v11 = sdfWire<R>(q1, h10, 0.33, 0.33 * 0.4, 2u);
            float3 q12 = f0.p;
            float3 c13 = float3(3.8184474, 5.9386573, 0.022642);
            float3 c14 = float3(4.329471, 6.9098997, 0.09709229);
            float3 c15 = float3(4.877342, 7.619109, 0.17991039);
            float3 c16 = cornerIn(c13, c14, 0.5);
            float3 c17 = cornerOut(c14, c15, 0.5);
            CurveHit h18 = CurveHit.start();
            h18 = no_diff(curveLine(h18, q12, c13, c16));
            h18 = no_diff(curveQuadratic(h18, q12, c16, c14, c17));
            h18 = no_diff(curveLine(h18, q12, c17, c15));
            R v19 = sdfWire<R>(q12, h18, 0.1, 0.1 * 0.4, 2u);
            float3 q20 = f0.p;
            float3 c21 = float3(4.329471, 6.9098997, 0.09709229);
            float3 c22 = float3(4.4317923, 7.2620034, 0.75524646);
            float3 c23 = float3(4.672257, 7.614107, 1.3763851);
            float3 c24 = cornerIn(c21, c22, 0.2);
            float3 c25 = cornerOut(c22, c23, 0.2);
            CurveHit h26 = CurveHit.start();
            h26 = no_diff(curveLine(h26, q20, c21, c24));
            h26 = no_diff(curveQuadratic(h26, q20, c24, c22, c25));
            h26 = no_diff(curveLine(h26, q20, c25, c23));
            R v27 = sdfWire<R>(q20, h26, 0.05, 0.05 * 0.5, 2u);
            R v28 = R.opSmoothUnion(v19, v27, 0.06);
            float3 q29 = f0.p;
            float3 c30 = float3(4.315841, 6.274173, 0.027992142);
            float3 c31 = float3(5.574394, 6.9455175, 0.12919171);
            float3 c32 = float3(6.6754937, 7.3070674, 0.28969547);
            float3 c33 = cornerIn(c30, c31, 0.5);
            float3 c34 = cornerOut(c31, c32, 0.5);
            CurveHit h35 = CurveHit.start();
            h35 = no_diff(curveLine(h35, q29, c30, c33));
            h35 = no_diff(curveQuadratic(h35, q29, c33, c31, c34));
            h35 = no_diff(curveLine(h35, q29, c34, c32));
            R v36 = sdfWire<R>(q29, h35, 0.12, 0.12 * 0.4, 2u);
            float3 q37 = f0.p;
            float3 c38 = float3(5.574394, 6.9455175, 0.12919171);
            float3 c39 = float3(5.7555056, 7.2976213, 0.77540666);
            float3 c40 = float3(6.1341186, 7.6497245, 1.3295251);
            float3 c41 = cornerIn(c38, c39, 0.2);
            float3 c42 = cornerOut(c39, c40, 0.2);
            CurveHit h43 = CurveHit.start();
            h43 = no_diff(curveLine(h43, q37, c38, c41));
            h43 = no_diff(curveQuadratic(h43, q37, c41, c39, c42));
            h43 = no_diff(curveLine(h43, q37, c42, c40));
            R v44 = sdfWire<R>(q37, h43, 0.05, 0.05 * 0.5, 2u);
            R v45 = R.opSmoothUnion(v36, v44, 0.06);
            R v46 = R.opSmoothUnion(v11, v28, 0.15);
            R v47 = R.opSmoothUnion(v46, v45, 0.15);
            R v48 = f0.apply(v47);
            return v48;
        }
        if (part < 5) {
            uint row = part - 3;
            Frame f0 = repeatedPolar(p, 6);
            float3 p1 = f0.p - float3(no_diff(kSealAppleTreeRows3At(row * 10 + 0)), no_diff(kSealAppleTreeRows3At(row * 10 + 1)), no_diff(kSealAppleTreeRows3At(row * 10 + 2)));
            R v2 = sdfEllipsoid<R>(p1, float3(no_diff(kSealAppleTreeRows3At(row * 10 + 4)), no_diff(kSealAppleTreeRows3At(row * 10 + 5)), no_diff(kSealAppleTreeRows3At(row * 10 + 6))), 3u);
            R v3 = withNoise3(v2, p1, no_diff(kSealAppleTreeRows3At(row * 10 + 3)), 1.8, 2, noise3Factor(no_diff(kSealAppleTreeRows3At(row * 10 + 3)), 1.8, 2));
            Frame f4 = rotated(p1, float3(0.0, 1.0, 0.0), no_diff(kSealAppleTreeRows3At(row * 10 + 7)));
            Frame f5 = repeatedPolar(f4.p, 5);
            float3 p6 = f5.p - float3(no_diff(kSealAppleTreeRows3At(row * 10 + 8)), no_diff(kSealAppleTreeRows3At(row * 10 + 9)), 0.0);
            float3 p7 = p6 - float3(0.0, -0.075, 0.0);
            R v8 = sdfEllipsoid<R>(p7, float3(0.065, 0.058, 0.065), 4u);
            R v9 = sdfCapsule<R>(p6, float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006, 5u);
            R v10 = R.opUnion(v8, v9);
            R v11 = f5.apply(v10);
            R v12 = f4.apply(v11);
            R v13 = R.opUnion(v3, v12);
            R v14 = f0.apply(v13);
            return v14;
        }
        if (part == 5) {
            float3 p0 = p - float3(1.0426039, 8.929541, 0.041327313);
            R v1 = sdfEllipsoid<R>(p0, float3(2.99, 2.08, 2.99), 3u);
            R v2 = withNoise3(v1, p0, 0.39, 1.8, 2, noise3Factor(0.39, 1.8, 2));
            Frame f3 = rotated(p0, float3(0.0, 1.0, 0.0), 31.190596);
            Frame f4 = repeatedPolar(f3.p, 5);
            float3 p5 = f4.p - float3(2.34, -1.092, 0.0);
            float3 p6 = p5 - float3(0.0, -0.075, 0.0);
            R v7 = sdfEllipsoid<R>(p6, float3(0.065, 0.058, 0.065), 4u);
            R v8 = sdfCapsule<R>(p5, float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006, 5u);
            R v9 = R.opUnion(v7, v8);
            R v10 = f4.apply(v9);
            R v11 = f3.apply(v10);
            R v12 = R.opUnion(v2, v11);
            return v12;
        }
        Frame f0 = repeatedPolar(p, 5);
        float3 p1 = f0.p - float3(3.0, 0.1, 0.8);
        float3 p2 = p1 - float3(0.0, -0.075, 0.0);
        R v3 = sdfEllipsoid<R>(p2, float3(0.065, 0.058, 0.065), 4u);
        R v4 = sdfCapsule<R>(p1, float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006, 5u);
        R v5 = R.opUnion(v3, v4);
        float3 p6 = f0.p - float3(5.6, 0.1, -1.2);
        float3 p7 = p6 - float3(0.0, -0.075, 0.0);
        R v8 = sdfEllipsoid<R>(p7, float3(0.065, 0.058, 0.065), 4u);
        R v9 = sdfCapsule<R>(p6, float3(0.0, -0.03, 0.0), float3(0.0, 0.02, 0.0), 0.006, 5u);
        R v10 = R.opUnion(v8, v9);
        R v11 = R.opUnion(v5, v10);
        R v12 = f0.apply(v11);
        return v12;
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
