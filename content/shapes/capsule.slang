// A capsule along Y, centered on the origin: height is its total height, caps included. Slot 0.
import sdf;

public struct Capsule : IShape {
    public struct Params {
        public float radius;
        public float height;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, max(prm.height * 0.5, prm.radius), prm.radius)); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCapsule<R>(p, prm.radius, max(prm.height * 0.5 - prm.radius, 0.0), 0); }
}
