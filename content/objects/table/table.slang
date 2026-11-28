// A small table, its origin on the floor under its middle. Slot 0 is the top, slot 1 the legs.
import sdf;

public struct Table : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.6, 0, -0.35), float3(0.6, 0.75, 0.35)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R top = sdfBox<R>(p - float3(0, 0.73, 0), float3(0.6, 0.02, 0.35), 0.01, 0);
        // One leg, mirrored into all four corners.
        Frame corner = mirrored(p, true, false, true);
        R legs = corner.apply(sdfCylinder<R>(corner.p - float3(0.52, 0.355, 0.27), 0.035, 0.355, 0, 1));
        return R.opUnion(top, legs);
    }
}
