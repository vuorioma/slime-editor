// A hundred and twenty-five slimes milling about on a jittered 12 x 11 grid, 0.24 m to 0.66 m tall, in a crowd about
// 10 m across and 9 m deep, each turned its own way and wobbling and blinking on its own clock. Origin on the floor at
// the crowd's middle. Slot 0 the slime, slot 1 the eyes. A part per slime.
import sdf;
import slime;

public struct Slime125 : IShapeParts, IShadowShape {
    public struct Params {
        public float time;  // seconds: each slime runs its own clock from it
    }

    public static const uint kParts = 125;

    // The grid: kColumns x kRows cells kSpacing apart, centered on the origin, seven of them empty. Each slime stands
    // within kJitter of its cell's middle, and reaches at most kOverhang past its cell's edge.
    static const uint kColumns = 12;
    static const uint kRows = 11;
    static const float kSpacing = 0.75;
    static const float kOverhang = 0.65;

    // Where each slime stands: x, z on the floor, its turn about Y in degrees, its scale of the slime (2 m tall): up to
    // 0.15 m off its cell's middle, scales from 0.12 to 0.33 (generated with a fixed seed).
    static const float4 kPlaces[kParts] = {
        float4(-4.090, -3.900, -124.0, 0.27),
        float4(-3.275, -3.710, -74.0, 0.28),
        float4(-2.720, -3.755, 153.0, 0.15),
        float4(-1.845, -3.740, 141.0, 0.21),
        float4(-1.045, -3.845, -160.0, 0.15),
        float4(-0.345, -3.875, 8.0, 0.22),
        float4(0.410, -3.610, 51.0, 0.20),
        float4(1.225, -3.770, 84.0, 0.23),
        float4(1.955, -3.730, 37.0, 0.17),
        float4(2.685, -3.765, 88.0, 0.24),
        float4(3.335, -3.870, -113.0, 0.21),
        float4(4.030, -3.795, 157.0, 0.21),
        float4(-4.120, -2.970, 156.0, 0.26),
        float4(-3.520, -3.080, 86.0, 0.16),
        float4(-2.635, -2.980, 68.0, 0.18),
        float4(-1.825, -3.055, 148.0, 0.25),
        float4(-1.050, -3.085, -16.0, 0.24),
        float4(-0.285, -2.855, 9.0, 0.17),
        float4(0.370, -3.010, -154.0, 0.16),
        float4(1.045, -2.920, -14.0, 0.29),
        float4(1.990, -3.005, -54.0, 0.23),
        float4(2.630, -2.915, 22.0, 0.21),
        float4(3.230, -3.105, -62.0, 0.32),
        float4(4.250, -2.870, 138.0, 0.13),
        float4(-4.215, -2.225, 9.0, 0.28),
        float4(-3.510, -2.260, -69.0, 0.14),
        float4(-2.480, -2.105, -9.0, 0.20),
        float4(-1.900, -2.335, -13.0, 0.22),
        float4(-1.150, -2.380, 90.0, 0.19),
        float4(-0.375, -2.330, -137.0, 0.25),
        float4(0.240, -2.305, 119.0, 0.29),
        float4(1.235, -2.225, 58.0, 0.21),
        float4(1.780, -2.195, -99.0, 0.32),
        float4(2.620, -2.390, 165.0, 0.32),
        float4(3.270, -2.175, -95.0, 0.17),
        float4(4.035, -2.335, 160.0, 0.19),
        float4(-4.130, -1.410, 30.0, 0.27),
        float4(-3.375, -1.445, -13.0, 0.19),
        float4(-1.875, -1.445, -159.0, 0.12),
        float4(-1.100, -1.625, -124.0, 0.28),
        float4(-0.425, -1.540, -58.0, 0.26),
        float4(0.430, -1.390, -167.0, 0.16),
        float4(0.980, -1.405, -40.0, 0.19),
        float4(1.795, -1.365, 96.0, 0.28),
        float4(2.535, -1.560, 116.0, 0.22),
        float4(4.160, -1.510, -93.0, 0.27),
        float4(-4.270, -0.660, 141.0, 0.33),
        float4(-3.520, -0.860, 91.0, 0.14),
        float4(-2.490, -0.870, 21.0, 0.22),
        float4(-2.000, -0.890, -48.0, 0.29),
        float4(-1.035, -0.710, 58.0, 0.21),
        float4(-0.305, -0.680, -77.0, 0.25),
        float4(0.510, -0.880, -145.0, 0.28),
        float4(1.185, -0.690, 76.0, 0.28),
        float4(2.585, -0.670, -146.0, 0.29),
        float4(3.505, -0.770, 148.0, 0.17),
        float4(4.115, -0.815, 156.0, 0.24),
        float4(-4.005, -0.135, -25.0, 0.29),
        float4(-3.295, -0.020, 132.0, 0.25),
        float4(-1.770, 0.060, 146.0, 0.23),
        float4(-1.110, 0.145, -111.0, 0.32),
        float4(-0.270, -0.065, -136.0, 0.22),
        float4(0.385, 0.080, 151.0, 0.31),
        float4(0.990, -0.010, 41.0, 0.25),
        float4(1.775, 0.085, -56.0, 0.31),
        float4(2.640, -0.045, -133.0, 0.24),
        float4(3.420, -0.030, 166.0, 0.32),
        float4(4.225, 0.050, -125.0, 0.15),
        float4(-4.000, 0.700, 113.0, 0.23),
        float4(-3.285, 0.610, 171.0, 0.29),
        float4(-2.765, 0.635, 48.0, 0.30),
        float4(-1.895, 0.865, -102.0, 0.14),
        float4(-1.225, 0.650, -126.0, 0.29),
        float4(1.185, 0.870, 26.0, 0.30),
        float4(1.810, 0.855, -33.0, 0.26),
        float4(2.475, 0.855, -60.0, 0.33),
        float4(3.490, 0.880, -63.0, 0.18),
        float4(4.045, 0.600, -39.0, 0.24),
        float4(-4.160, 1.440, -36.0, 0.27),
        float4(-3.270, 1.645, -16.0, 0.18),
        float4(-2.540, 1.500, 14.0, 0.25),
        float4(-1.855, 1.605, 167.0, 0.18),
        float4(-1.215, 1.530, 156.0, 0.14),
        float4(0.230, 1.365, 175.0, 0.32),
        float4(1.110, 1.605, -140.0, 0.30),
        float4(1.765, 1.610, 81.0, 0.23),
        float4(2.515, 1.595, -49.0, 0.31),
        float4(3.370, 1.440, -14.0, 0.21),
        float4(4.170, 1.455, 113.0, 0.13),
        float4(-4.225, 2.340, 94.0, 0.19),
        float4(-3.280, 2.230, -108.0, 0.30),
        float4(-2.720, 2.175, 76.0, 0.28),
        float4(-1.780, 2.290, 45.0, 0.14),
        float4(-1.190, 2.220, -152.0, 0.27),
        float4(-0.495, 2.365, 38.0, 0.22),
        float4(0.430, 2.295, 22.0, 0.19),
        float4(1.180, 2.300, -38.0, 0.15),
        float4(1.990, 2.160, -131.0, 0.19),
        float4(2.535, 2.360, 30.0, 0.14),
        float4(3.285, 2.160, -39.0, 0.18),
        float4(4.190, 2.250, -102.0, 0.16),
        float4(-3.975, 2.965, -98.0, 0.16),
        float4(-3.295, 3.115, -136.0, 0.19),
        float4(-2.595, 3.015, -113.0, 0.21),
        float4(-1.755, 2.895, 80.0, 0.24),
        float4(-1.180, 2.970, 167.0, 0.17),
        float4(-0.310, 3.080, 45.0, 0.28),
        float4(0.375, 3.000, -45.0, 0.17),
        float4(1.195, 2.910, 28.0, 0.29),
        float4(1.730, 3.110, -121.0, 0.16),
        float4(2.555, 2.975, 94.0, 0.33),
        float4(3.285, 3.080, -148.0, 0.20),
        float4(4.185, 3.140, 174.0, 0.19),
        float4(-3.980, 3.825, 5.0, 0.14),
        float4(-3.350, 3.885, 133.0, 0.13),
        float4(-2.625, 3.790, 108.0, 0.14),
        float4(-1.775, 3.730, -154.0, 0.23),
        float4(-1.270, 3.620, -80.0, 0.12),
        float4(-0.405, 3.630, 98.0, 0.30),
        float4(0.290, 3.870, -140.0, 0.25),
        float4(1.040, 3.650, -76.0, 0.21),
        float4(1.805, 3.670, -13.0, 0.21),
        float4(2.570, 3.810, 165.0, 0.22),
        float4(3.305, 3.760, -6.0, 0.31),
        float4(4.115, 3.805, 147.0, 0.22),
    };
    // Each slime's clock: its time is prm.time * rate + offset, so smaller ones wobble faster and none keep step.
    static const float2 kClocks[kParts] = {
        float2(0.92, 3.17), float2(0.91, 3.08), float2(1.10, 1.74), float2(0.99, 4.02), float2(1.09, 4.93),
        float2(0.98, 3.03), float2(1.01, 4.80), float2(0.96, 4.12), float2(1.06, 3.21), float2(0.95, 1.89),
        float2(0.99, 3.86), float2(0.99, 1.83), float2(0.93, 3.68), float2(1.08, 6.02), float2(1.04, 1.59),
        float2(0.94, 5.90), float2(0.95, 3.31), float2(1.05, 6.13), float2(1.09, 3.78), float2(0.90, 0.99),
        float2(0.96, 2.64), float2(0.99, 5.56), float2(0.87, 1.20), float2(1.15, 2.83), float2(0.91, 2.88),
        float2(1.12, 5.95), float2(1.00, 5.50), float2(0.97, 5.94), float2(1.02, 4.86), float2(0.94, 0.30),
        float2(0.90, 0.64), float2(0.99, 1.34), float2(0.88, 3.51), float2(0.88, 5.02), float2(1.06, 4.61),
        float2(1.02, 3.25), float2(0.92, 3.93), float2(1.01, 0.02), float2(1.18, 5.72), float2(0.91, 5.02),
        float2(0.93, 5.14), float2(1.07, 5.09), float2(1.01, 0.73), float2(0.91, 1.61), float2(0.97, 2.62),
        float2(0.92, 5.43), float2(0.87, 5.98), float2(1.12, 5.10), float2(0.98, 4.37), float2(0.90, 0.57),
        float2(0.98, 2.34), float2(0.94, 1.11), float2(0.91, 3.79), float2(0.91, 0.58), float2(0.90, 0.54),
        float2(1.06, 0.92), float2(0.95, 1.60), float2(0.90, 0.40), float2(0.94, 3.72), float2(0.96, 3.55),
        float2(0.88, 5.43), float2(0.98, 5.00), float2(0.88, 0.38), float2(0.94, 3.01), float2(0.89, 3.57),
        float2(0.95, 2.83), float2(0.87, 5.38), float2(1.10, 1.49), float2(0.96, 1.98), float2(0.90, 1.74),
        float2(0.89, 0.09), float2(1.12, 4.05), float2(0.90, 4.43), float2(0.90, 5.75), float2(0.93, 1.40),
        float2(0.87, 1.16), float2(1.04, 2.58), float2(0.95, 2.49), float2(0.92, 4.65), float2(1.03, 1.41),
        float2(0.94, 5.22), float2(1.04, 1.77), float2(1.12, 6.11), float2(0.88, 2.69), float2(0.89, 5.30),
        float2(0.96, 5.50), float2(0.88, 1.21), float2(1.00, 3.41), float2(1.16, 4.06), float2(1.02, 2.61),
        float2(0.90, 3.41), float2(0.91, 0.67), float2(1.12, 5.20), float2(0.92, 2.37), float2(0.97, 5.28),
        float2(1.02, 3.85), float2(1.11, 4.23), float2(1.02, 0.03), float2(1.13, 4.08), float2(1.04, 2.99),
        float2(1.08, 1.36), float2(1.08, 2.02), float2(1.01, 3.53), float2(0.99, 2.30), float2(0.95, 4.69),
        float2(1.06, 5.55), float2(0.91, 6.06), float2(1.06, 1.22), float2(0.90, 1.80), float2(1.07, 0.08),
        float2(0.87, 6.17), float2(1.00, 0.40), float2(1.02, 5.16), float2(1.13, 1.38), float2(1.14, 5.65),
        float2(1.12, 0.88), float2(0.96, 0.00), float2(1.17, 1.87), float2(0.89, 5.60), float2(0.94, 1.05),
        float2(0.99, 5.79), float2(0.99, 2.20), float2(0.97, 5.02), float2(0.89, 2.58), float2(0.97, 4.62),
    };
    // The slime in each cell, row by row from -Z, each row from -X; 255 for an empty cell.
    static const uint kCells[kColumns * kRows] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
        12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
        24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35,
        36, 37, 255, 38, 39, 40, 41, 42, 43, 44, 255, 45,
        46, 47, 48, 49, 50, 51, 52, 53, 255, 54, 55, 56,
        57, 58, 255, 59, 60, 61, 62, 63, 64, 65, 66, 67,
        68, 69, 70, 71, 72, 255, 255, 73, 74, 75, 76, 77,
        78, 79, 80, 81, 82, 255, 83, 84, 85, 86, 87, 88,
        89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100,
        101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112,
        113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124,
    };

    static Slime.Params slimeParams(uint part, Params prm) {
        Slime.Params s;
        s.time = prm.time * kClocks[part].x + kClocks[part].y;
        return s;
    }

    static float3 position(uint part) { return float3(kPlaces[part].x, 0, kPlaces[part].y); }
    static float3x3 turn(uint part) { return rotationAbout(float3(0, 1, 0), kPlaces[part].z); }

    public static Aabb bounds(Params prm) {
        Aabb box = partBounds(0, prm);
        for (uint part = 1; part < kParts; ++part) box = box.join(partBounds(part, prm));
        return box;
    }

    public static Aabb partBounds(uint part, Params prm) {
        return Slime.bounds(slimeParams(part, prm)).scaled(kPlaces[part].w).turned(turn(part)).moved(position(part));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        Frame f = placed(p, position(part), turn(part), kPlaces[part].w);
        return f.apply(Slime.eval<R>(f.p, no_diff(slimeParams(part, prm))));
    }

    // The slimes' own shadow shapes, placed as the slimes are: only those of the 3 x 3 cells around p. A slime of any
    // other cell is at least as far as the edge of those cells less kOverhang, which caps the distance, so it stays an
    // underestimate.
    public static float shadow(float3 p, Params prm) {
        float2 grid = p.xz / kSpacing + float2(kColumns, kRows) * 0.5;
        int2 cell = int2(floor(grid));
        float2 inCell = grid - float2(cell);
        float edge = (1.0 + min(min(inCell.x, inCell.y), min(1.0 - inCell.x, 1.0 - inCell.y))) * kSpacing;
        float d = max(edge - kOverhang, 0.0);
        for (int dz = -1; dz <= 1; ++dz) {
            for (int dx = -1; dx <= 1; ++dx) {
                int2 c = cell + int2(dx, dz);
                if (any(c < 0) || c.x >= int(kColumns) || c.y >= int(kRows)) continue;
                uint part = kCells[c.y * kColumns + c.x];
                if (part == 255) continue;
                float k = kPlaces[part].w;
                float3 q = mul(transpose(turn(part)), p - position(part)) / k;
                d = min(d, Slime.shadow(q, slimeParams(part, prm)) * k);
            }
        }
        return d;
    }

    public static Aabb shadowBounds(Params prm) { return bounds(prm); }
}
