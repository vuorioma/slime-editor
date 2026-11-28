// An ellipsoid centered on the origin. Slot 0.
import sdf;

public struct Ellipsoid : IShape {
    public struct Params {
        public float3 radii;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.radii); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfEllipsoid<R>(p, prm.radii, 0); }
}
