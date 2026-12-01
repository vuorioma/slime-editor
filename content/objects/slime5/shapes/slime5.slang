// Five slimes hanging around close together, 1 m to 0.4 m tall, in a group about 3.2 m across and 2 m deep, each
// wobbling and blinking on its own clock. Origin on the floor under the largest one's middle. Slot 0 the slime, slot 1
// the eyes. A part per slime.
import sdf;
import slime;

public struct Slime5 : IShapeParts, IShadowShape {
    public struct Params {
        public float time;  // seconds: each slime runs its own clock from it
    }

    public static const uint kParts = 5;

    // Where each slime stands: x, z on the floor, its turn about Y in degrees, its scale of the slime (2 m tall).
    static const float4 kPlaces[kParts] = {
        float4(0.000, 0.000, 0.0, 0.5),
        float4(0.875, -0.450, -35.0, 0.4),
        float4(-0.775, -0.325, 40.0, 0.32),
        float4(-0.425, 0.525, 15.0, 0.26),
        float4(0.475, 0.525, -20.0, 0.2),
    };
    // Each slime's clock: its time is prm.time * rate + offset, so smaller ones wobble faster and none keep step.
    static const float2 kClocks[kParts] = {
        float2(1.0, 0.0),
        float2(1.1, 1.7),
        float2(1.2, 3.1),
        float2(1.3, 4.6),
        float2(1.45, 0.9),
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

    // Each slime's own shadow shape, placed as the slime is.
    public static float shadow(float3 p, Params prm) {
        float d = 1e10;
        for (uint part = 0; part < kParts; ++part) {
            float k = kPlaces[part].w;
            float3 q = mul(transpose(turn(part)), p - position(part)) / k;
            d = min(d, Slime.shadow(q, slimeParams(part, prm)) * k);
        }
        return d;
    }

    public static Aabb shadowBounds(Params prm) { return bounds(prm); }
}
