// A capped cone along Y, centered on the origin: bottomRadius at the bottom, topRadius at the top. Slot 0.
import sdf;

public struct Cone : IShape {
    public struct Params {
        public float height;
        public float bottomRadius;
        public float topRadius;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(max(prm.bottomRadius, prm.topRadius), prm.height * 0.5, max(prm.bottomRadius, prm.topRadius))); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCone<R>(p, prm.height * 0.5, prm.bottomRadius, prm.topRadius, 0); }
}
