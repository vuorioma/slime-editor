// One of the garden's four lawns: a raised square of grass with the plaza and the stairs' room cut out of it. It is
// modeled in the courtyard's coordinates (garden.slang); origin is where its Object stands there. Slot 0.
import sdf;
import garden;

public struct Lawn : IShape {
    public struct Params {
        public float3 origin;
        public float side;  // 1 or -1: which side of X the lawn is on
    }

    static const float kSize = kLawnTo - kLawnFrom;
    static const float kCenter = (kLawnFrom + kLawnTo) * 0.5;

    public static Aabb bounds(Params prm) {
        return Aabb.centered(float3(prm.side * kCenter, 0, kCenter), float3(kSize * 0.5, 0.05, kSize * 0.5)).moved(-prm.origin);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 local, Params prm) {
        float3 p = local + prm.origin;
        R grass = sdfBox<R>(p - float3(prm.side * kCenter, 0, kCenter), float3(kSize * 0.5, 0.05, kSize * 0.5), 0, 0);
        return R.opSubtract(grass, gardenCuts<R>(p, prm.side, 1));
    }
}
