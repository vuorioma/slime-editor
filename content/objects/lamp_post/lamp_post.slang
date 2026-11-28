// A 2.6 m lamp post with the bulb at (0, 2.55, 0). Origin on the floor. Slot 0 the metal, slot 1 the bulb. The
// bulb's radius and height are kLampPostBulbRadius and kLampPostBulbHeight in content/objects/Objects.h.
import sdf;

public struct LampPost : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.2, 0, -0.2), float3(0.2, 2.67, 0.2)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R r = sdfBox<R>(p - float3(0, 0.05, 0), float3(0.2, 0.05, 0.2), 0.01, 0);
        r = R.opUnion(r, sdfCylinder<R>(p - float3(0, 1.25, 0), 0.05, 1.2, 0, 0));
        r = R.opUnion(r, sdfTorus<R>(p - float3(0, 2.42, 0), 0.07, 0.025, 0));
        return R.opUnion(r, sdfSphere<R>(p - float3(0, 2.55, 0), 0.12, 1));
    }
}
