// A bowl: a block with a half sphere of radius hollowed out of its top, margin of the block left around it and under
// it. Origin at the middle of the top, which is level with the floor. Slot 0.
import sdf;

public struct Bowl : IShape {
    public struct Params {
        public float radius;  // of the half sphere
        public float margin;
    }

    public static Aabb bounds(Params prm) {
        float half = prm.radius + prm.margin;
        return Aabb(float3(-half, -half, -half), float3(half, 0, half));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float half = prm.radius + prm.margin;
        R block = sdfBox<R>(p - float3(0, -half * 0.5, 0), float3(half, half * 0.5, half), 0, 0);
        return R.opSubtract(block, sdfSphere<R>(p, prm.radius, 0));
    }
}
