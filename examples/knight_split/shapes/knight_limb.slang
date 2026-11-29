// One of the knight's parts on one side: part 0 the tassets, 1 the pauldron, 2 the arm, 3 the leg, each in the box
// the knight culls it by (Knight.side), but for the arm's and the leg's, which their padding rises out of.
import sdf;
import knight;
import knight_side;

public struct KnightLimb : IShape {
    public struct Params {
        public float side;
        public uint part;
    }

    public static Aabb bounds(Params prm) {
        Aabb box = Aabb(float3(0.01, -0.01, -0.19), float3(0.29, 1.10, 0.29));
        if (prm.part == 0) box = Aabb(float3(0.10, 0.80, -0.20), float3(0.27, 1.15, 0.20));
        if (prm.part == 1) box = Aabb(float3(0.11, 1.34, -0.18), float3(0.35, 1.65, 0.14));
        if (prm.part == 2) box = Aabb(float3(0.14, 0.76, -0.11), float3(0.36, 1.50, 0.11));
        return onSide(box, prm.side);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 m = onSide(p, prm.side);
        if (prm.part == 0) return Knight.tassets<R>(m);
        if (prm.part == 1) return Knight.pauldron<R>(m);
        if (prm.part == 2) return Knight.arm<R>(m);
        return Knight.leg<R>(m);
    }
}
