// A barrel 0.9 m tall with three hoops. Origin on the floor at its center. Slot 0 wood, slot 1 hoops.
import sdf;

public struct Barrel : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.39, 0, -0.39), float3(0.39, 0.9, 0.39)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.45, 0);
        R body = R.opSmoothIntersect(sdfCylinder<R>(q, 0.36, 0.45, 0, 0), sdfEllipsoid<R>(q, float3(0.42, 0.62, 0.42), 0), 0.02);
        // Hoops sit on the surface: the body is 0.36 m in radius from y = -0.3 to 0.3.
        Frame ends = mirrored(q, false, true, false);
        R hoops = ends.apply(sdfTorus<R>(ends.p - float3(0, 0.3, 0), 0.355, 0.018, 1));
        hoops = R.opUnion(hoops, sdfTorus<R>(q, 0.362, 0.018, 1));
        return R.opUnion(body, hoops);
    }
}
