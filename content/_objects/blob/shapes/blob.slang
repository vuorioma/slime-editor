// A rounded box with a ball melted into its top, its origin on the floor. Slot 0 is the box, slot 1 the ball.
import sdf;

public struct Blob : IShape {
    public struct Params {
        public float radius;  // of the ball
        public float blend;   // how far the two melt together
    }

    // A smooth union bulges out of its parts by up to a quarter of the blend.
    public static Aabb bounds(Params prm) {
        float r = max(0.5, prm.radius);
        return Aabb(float3(-r, 0, -r), float3(r, max(1.0, 1.1 + prm.radius), r)).grown(0.25 * prm.blend);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = sdfBox<R>(q, 0.5, 0.1, 0);
        R ball = sdfSphere<R>(q - float3(0, 0.6, 0), prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
