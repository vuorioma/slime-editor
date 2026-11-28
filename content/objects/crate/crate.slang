// A wooden crate size wide, with plank seams grooved into its sides and top. Origin at its center. Slot 0.
import sdf;

public struct Crate : IShape {
    public struct Params {
        public float size;
    }

    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.size * 0.5)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float size = prm.size;
        float half = size * 0.5;
        float wide = half + 0.01;  // a little bigger than the crate
        R inner = sdfBox<R>(p, float3(half - 0.008), 0, 0);
        // Thin slabs repeated every quarter of the size carve the seams, only as deep as inner allows.
        R seamsAlongY = sdfBox<R>(repeated(p, float3(0, size * 0.25, 0), float3(0, 1, 0)), float3(wide, 0.006, wide), 0, 0);
        R seamsAlongX = sdfBox<R>(repeated(p, float3(size * 0.25, 0, 0), float3(1, 0, 0)), float3(0.006, wide, wide), 0, 0);
        R top = sdfBox<R>(p - float3(0, half, 0), float3(wide, 0.01, wide), 0, 0);

        R r = sdfBox<R>(p, float3(half), 0.02, 0);
        r = R.opSubtract(r, R.opSubtract(seamsAlongY, inner));
        return R.opSubtract(r, R.opSubtract(R.opIntersect(seamsAlongX, top), inner));
    }
}
