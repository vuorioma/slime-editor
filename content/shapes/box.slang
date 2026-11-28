// A box of the given full size, centered on the origin, its edges rounded by rounding inside the size. Slot 0.
import sdf;

public struct Box : IShape {
    public struct Params {
        public float3 size;
        public float rounding;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.size * 0.5); }

    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfBox<R>(p, prm.size * 0.5, prm.rounding, 0); }
}
