// A dining chair, seat at 0.49 m. Origin on the floor under the seat; the backrest is on +Z. Slot 0.
import sdf;

public struct Chair : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.22, 0, -0.22), float3(0.22, 1.03, 0.22)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R seat = sdfBox<R>(p - float3(0, 0.45, 0), float3(0.22, 0.04, 0.22), 0.01, 0);
        R back = sdfBox<R>(p - float3(0, 0.75, 0.19), float3(0.22, 0.28, 0.03), 0.01, 0);
        Frame corner = mirrored(p, true, false, true);
        R legs = corner.apply(sdfCylinder<R>(corner.p - float3(0.18, 0.21, 0.18), 0.03, 0.21, 0, 0));
        return R.opUnion(R.opUnion(seat, back), legs);
    }
}
