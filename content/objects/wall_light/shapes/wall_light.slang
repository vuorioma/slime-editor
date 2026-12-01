// A bracket with a bulb, for a wall facing +X. Origin on the wall face; the bulb's center is at (0.26, 0, 0). Slot 0
// the bracket, slot 1 the bulb. The bulb's radius and offset are kWallLightBulbRadius and kWallLightBulbOffset in
// content/objects/Objects.h.
import sdf;

public struct WallLight : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(0, -0.08, -0.08), float3(0.34, 0.08, 0.08)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R bracket = sdfBox<R>(p - float3(0.09, 0, 0), float3(0.09, 0.025, 0.025), 0.005, 0);
        return R.opUnion(bracket, sdfSphere<R>(p - float3(0.26, 0, 0), 0.08, 1));
    }
}
