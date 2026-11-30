// A torch in an iron wall bracket, for a wall facing +Z, 0.8 m tall: a wooden shaft leaning 20 degrees out of the
// wall through a ring, an iron cup at its top and a flame rising out of the cup. Origin on the wall face at the ring's
// height. Slot 0 the wood, slot 1 the iron, slot 2 the flame. The flame's center and size are kWallTorchFlame and
// kWallTorchFlameRadius in content/objects/Objects.h.
// It is in four parts, each culled by its own box: the bracket, the shaft, the cup and the flame.
import sdf;

public struct WallTorch : IShapeParts {
    public struct Params {}

    public static const uint kParts = 4;
    static const uint kBracket = 0;
    static const uint kShaft = 1;
    static const uint kCup = 2;

    // Where the shaft goes through the ring, and which way it runs: 20 degrees out from straight up.
    static const float3 kRing = float3(0, 0, 0.18);
    static const float3 kAxis = float3(0, 0.9396926, 0.3420201);
    // The shaft's top, the cup's rim, and the flame's base inside the cup.
    static const float3 kTop = kRing + kAxis * 0.3;
    static const float3 kRim = kTop + kAxis * 0.09;
    static const float3 kBase = kRim - kAxis * 0.03;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBracket) return Aabb(float3(-0.045, -0.15, 0), float3(0.045, 0.07, kRing.z + 0.041));
        if (part == kShaft) return Aabb.around(kRing - kAxis * 0.25, kTop, 0.027);
        if (part == kCup) return Aabb.around(kTop - kAxis * 0.02, kRim, 0.065);
        return Aabb.around(kBase + float3(0, 0.04, 0), kBase + float3(0, 0.19, 0), 0.042);
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kBracket) {
            // A plate on the wall, a bar out to the ring and a strut under it, and the ring around the shaft.
            R iron = sdfBox<R>(p - float3(0, -0.04, 0.012), float3(0.045, 0.11, 0.012), 0.004, 1);
            iron = R.opUnion(iron, sdfCapsule<R>(p, float3(0, 0, 0.02), kRing - float3(0, 0, 0.03), 0.01, 1));
            iron = R.opUnion(iron, sdfCapsule<R>(p, float3(0, -0.13, 0.02), kRing - float3(0, 0.02, 0.025), 0.009, 1));
            Frame ring = rotatedX(p - kRing, 20);
            return R.opUnion(iron, ring.apply(sdfTorus<R>(ring.p, 0.033, 0.008, 1)));
        }
        // The shaft, from 0.25 m below the ring to the cup, thickening a little toward the top.
        if (part == kShaft) return sdfCone<R>(p, kRing - kAxis * 0.25, kTop, 0.02, 0.027, 0);
        if (part == kCup) {
            // A cone opening upward along the shaft, hollowed, with a band around its rim.
            R cup = R.opSubtract(sdfCone<R>(p, kTop - kAxis * 0.02, kRim, 0.03, 0.058, 1), sdfCone<R>(p, kTop + kAxis * 0.02, kRim + kAxis * 0.01, 0.022, 0.05, 1));
            Frame band = rotatedX(p - (kRim - kAxis * 0.01), 20);
            return R.opUnion(cup, band.apply(sdfTorus<R>(band.p, 0.056, 0.007, 1)));
        }
        // The flame rises straight up from inside the cup, whatever the shaft's lean.
        return sdfRoundCone<R>(p, kBase + float3(0, 0.04, 0), kBase + float3(0, 0.19, 0), 0.042, 0.006, 2);
    }
}
