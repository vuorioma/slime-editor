// A banner on a pole 5.1 m tall: an iron socket on the floor, a wooden pole with an iron finial, a crossbar 4.7 m up
// and a cloth 1.1 m wide and 2.3 m long hanging from it, rippling a little, a swallowtail cut into its foot and a
// diamond on both faces. Origin on the floor at the pole's foot; the cloth hangs in front of the pole, facing +Z.
// Slot 0 the wood, 1 the iron, 2 the cloth, 3 the diamond.
// It is in three parts, each culled by its own box: the pole, the crossbar and the cloth.
import sdf;

public struct Banner : IShapeParts {
    public struct Params {}

    public static const uint kParts = 3;
    static const uint kPole = 0;
    static const uint kCrossbar = 1;

    static const float kBar = 4.7;               // the crossbar's height
    static const float3 kCloth = float3(0, kBar - 1.15, 0.04);  // the cloth's middle
    static const float kRipple = 0.04;           // how far the cloth ripples in and out
    static const float kRippleFactor = 0.85;     // 1 / (1 + kRipple * |(4, 2)|), so the distance stays an underestimate

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kPole) return Aabb(float3(-0.09, 0, -0.09), float3(0.09, 5.12, 0.09));
        if (part == kCrossbar) return Aabb(float3(-0.63, kBar - 0.03, 0.01), float3(0.63, kBar + 0.03, 0.07));
        return Aabb(float3(-0.55, kBar - 2.3, -0.015), float3(0.55, kBar, 0.095));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kPole) {
            R iron = sdfBox<R>(p - float3(0, 0.12, 0), float3(0.09, 0.12, 0.09), 0.01, 1);
            iron = R.opUnion(iron, sdfSphere<R>(p - float3(0, 5.06, 0), 0.06, 1));
            return R.opUnion(iron, sdfCylinder<R>(p - float3(0, 2.5, 0), 0.03, 2.5, 0, 0));
        }
        if (part == kCrossbar) {
            Frame ends = mirrored(p, true, false, false);
            R bar = sdfCylinder<R>(p, float3(-0.58, kBar, 0.04), float3(0.58, kBar, 0.04), 0.018, 0, 0);
            return R.opUnion(bar, ends.apply(sdfSphere<R>(ends.p - float3(0.6, kBar, 0.04), 0.03, 1)));
        }

        // The cloth, rippled along its width and length, with a notch cut out of its foot.
        float3 c = p - kCloth;
        c.z -= kRipple * sin(4.0 * p.x + 2.0 * p.y);
        Frame notch = rotatedZ(c - float3(0, -1.15, 0), 45);
        R cloth = R.opSubtract(sdfBox<R>(c, float3(0.55, 1.15, 0.01), 0, 2), notch.apply(sdfBox<R>(notch.p, float3(0.32, 0.32, 0.05), 0, 2)));
        cloth = cloth.withDistance(cloth.distance() * kRippleFactor);
        // The diamond, painted a hair proud of the cloth.
        float diamond = (abs(c.x) + abs(c.y - 0.15) - 0.32) * 0.7071068;
        return R.opUnion(cloth, R.leaf(max(cloth.distance() - 0.002, diamond), 3));
    }
}
