// A bulb on a cord going straight up cordLength meters. Origin at the bulb's center. Slot 0 the cord, slot 1 the
// bulb, whose radius is kHangingLampBulbRadius in content/objects/Objects.h.
import sdf;

public struct HangingLamp : IShape {
    public struct Params {
        public float cordLength;
    }

    static const float kBulbRadius = 0.1;

    public static Aabb bounds(Params prm) {
        return Aabb(float3(-kBulbRadius, -kBulbRadius, -kBulbRadius), float3(kBulbRadius, kBulbRadius + prm.cordLength, kBulbRadius));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        R cord = sdfCylinder<R>(p - float3(0, kBulbRadius + prm.cordLength * 0.5 - 0.02, 0), 0.012, prm.cordLength * 0.5, 0, 0);
        return R.opUnion(cord, sdfSphere<R>(p, kBulbRadius, 1));
    }
}
