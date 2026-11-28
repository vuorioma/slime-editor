// The blob from the library's leaves, whose gradients are analytic: what the other two are measured against.
import sdf;

public struct LibBlob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }

    public static Aabb bounds(Params prm) {
        float r = max(0.5, prm.radius);
        return Aabb(float3(-r, 0, -r), float3(r, max(1.0, 1.1 + prm.radius), r)).grown(0.25 * prm.blend);
    }

    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = sdfBox<R>(q, 0.5, 0.1, 0);
        R ball = sdfSphere<R>(q - float3(0, 0.6, 0), prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
