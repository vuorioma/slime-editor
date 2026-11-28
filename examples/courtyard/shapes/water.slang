// Still water with a few ripples: a thin disc of the given radius and thickness, its middle at height above the
// origin. Slot 0.
import sdf;

public struct Water : IShape {
    public struct Params {
        public float radius;
        public float thickness;
        public float height;
        public float ripple;     // how far the ripples rise and fall
        public float frequency;  // of the ripples, in radians per meter
    }

    public static Aabb bounds(Params prm) {
        return Aabb.centered(float3(0, prm.height, 0), float3(prm.radius, prm.thickness * 0.5, prm.radius)).grown(prm.ripple);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R disc = sdfCylinder<R>(p - float3(0, prm.height, 0), prm.radius, prm.thickness * 0.5, 0, 0);
        return displaced(disc, p, prm.ripple, prm.frequency);
    }
}
