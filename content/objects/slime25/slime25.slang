// Twenty-five slimes milling about on a jittered 5 x 5 grid, 0.36 m to 0.82 m tall, in a crowd about 5.5 m across and
// 5 m deep, each turned its own way and wobbling and blinking on its own clock. Origin on the floor at the crowd's
// middle. Slot 0 the slime, slot 1 the eyes. A part per slime.
import sdf;
import slime;

public struct Slime25 : IShapeParts, IShadowShape {
    public struct Params {
        public float time;  // seconds: each slime runs its own clock from it
    }

    public static const uint kParts = 25;

    // Where each slime stands: x, z on the floor, its turn about Y in degrees, its scale of the slime (2 m tall). A grid
    // 0.9 m apart, each moved up to 0.18 m off it, scales from 0.18 to 0.41 (generated with a fixed seed).
    static const float4 kPlaces[kParts] = {
        float4(-1.845, -1.650, -34.0, 0.38),
        float4(-0.850, -1.960, -29.0, 0.41),
        float4(-0.025, -1.770, 22.0, 0.18),
        float4(0.905, -1.695, 39.0, 0.32),
        float4(1.750, -1.810, 57.0, 0.18),
        float4(-1.940, -0.870, -37.0, 0.26),
        float4(-0.915, -1.050, 2.0, 0.3),
        float4(0.130, -1.060, 38.0, 0.2),
        float4(0.875, -0.880, -1.0, 0.27),
        float4(1.795, -1.055, -26.0, 0.37),
        float4(-1.830, 0.110, -5.0, 0.32),
        float4(-1.000, 0.040, -52.0, 0.24),
        float4(-0.145, 0.065, 31.0, 0.39),
        float4(0.775, 0.160, -40.0, 0.25),
        float4(1.840, 0.015, -24.0, 0.27),
        float4(-1.815, 0.965, -17.0, 0.27),
        float4(-1.035, 0.990, 37.0, 0.26),
        float4(0.025, 0.940, -58.0, 0.21),
        float4(0.815, 0.765, 11.0, 0.37),
        float4(1.805, 0.780, -27.0, 0.38),
        float4(-1.760, 1.650, 56.0, 0.26),
        float4(-1.020, 1.755, -49.0, 0.22),
        float4(0.070, 1.700, 43.0, 0.3),
        float4(0.785, 1.650, -21.0, 0.4),
        float4(1.905, 1.715, 23.0, 0.34),
    };
    // Each slime's clock: its time is prm.time * rate + offset, so smaller ones wobble faster and none keep step.
    static const float2 kClocks[kParts] = {
        float2(1.03, 5.47), float2(1.0, 1.92),  float2(1.36, 5.23), float2(1.1, 1.14),  float2(1.36, 3.99),
        float2(1.18, 1.01), float2(1.12, 0.8),  float2(1.31, 1.39), float2(1.17, 3.17), float2(1.04, 0.3),
        float2(1.1, 3.0),   float2(1.22, 0.82), float2(1.02, 1.38), float2(1.2, 3.59),  float2(1.17, 3.11),
        float2(1.17, 6.19), float2(1.18, 4.45), float2(1.28, 4.69), float2(1.04, 0.2),  float2(1.03, 5.9),
        float2(1.18, 4.4),  float2(1.26, 3.73), float2(1.12, 5.6),  float2(1.01, 1.04), float2(1.07, 1.84),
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

    // Each slime's own shadow shape, placed as the slime is. A slime whose box is no nearer than the nearest so far is
    // skipped: its shadow shape is inside its box.
    public static float shadow(float3 p, Params prm) {
        float d = 1e10;
        for (uint part = 0; part < kParts; ++part) {
            Aabb box = partBounds(part, prm);
            if (sdBox(p - box.center(), box.halfSize()) >= d) continue;
            float k = kPlaces[part].w;
            float3 q = mul(transpose(turn(part)), p - position(part)) / k;
            d = min(d, Slime.shadow(q, slimeParams(part, prm)) * k);
        }
        return d;
    }

    public static Aabb shadowBounds(Params prm) { return bounds(prm); }
}
