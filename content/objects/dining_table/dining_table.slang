// A 1.6 x 1.0 m dining table, top surface at 0.78 m. Origin on the floor under its center. Slot 0.
import sdf;

public struct DiningTable : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.8, 0, -0.5), float3(0.8, 0.78, 0.5)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R top = sdfBox<R>(p - float3(0, 0.74, 0), float3(0.8, 0.04, 0.5), 0.02, 0);
        // One leg, mirrored into all four corners.
        Frame corner = mirrored(p, true, false, true);
        R legs = corner.apply(sdfCylinder<R>(corner.p - float3(0.7, 0.35, 0.4), 0.04, 0.35, 0, 0));
        return R.opUnion(top, legs);
    }
}
