// The knight's helm.
import sdf;
import knight;

public struct KnightHelm : IShape {
    public struct Params {}

    public static Aabb bounds(Params prm) { return Aabb(float3(-0.12, 1.49, -0.14), float3(0.12, 1.87, 0.16)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        Frame f = mirrored(p, true, false, false);
        return f.apply(Knight.helm<R>(f.p));
    }
}
