// A sphere centered on the origin. Slot 0.
import sdf;

public struct Sphere : IShape {
    public struct Params {
        public float radius;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius)); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfSphere<R>(p, prm.radius, 0); }
}
