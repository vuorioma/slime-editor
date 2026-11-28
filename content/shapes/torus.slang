// A ring in the XZ plane, centered on the origin. Slot 0.
import sdf;

public struct Torus : IShape {
    public struct Params {
        public float majorRadius;
        public float minorRadius;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.majorRadius + prm.minorRadius, prm.minorRadius, prm.majorRadius + prm.minorRadius)); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfTorus<R>(p, prm.majorRadius, prm.minorRadius, 0); }
}
