// A cylinder along Y, centered on the origin, its rims rounded by rounding. Slot 0.
import sdf;

public struct Cylinder : IShape {
    public struct Params {
        public float radius;
        public float height;
        public float rounding;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, prm.height * 0.5, prm.radius)); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCylinder<R>(p, prm.radius, prm.height * 0.5, prm.rounding, 0); }
}
