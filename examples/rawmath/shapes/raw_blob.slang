// The blob from the file's own math, with no gradients given: sdfRaw marks them unknown, and the normal is taken by
// finite differences of the distance.
import sdf;

public struct RawBlob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }

    public static Aabb bounds(Params prm) {
        float r = max(0.5, prm.radius);
        return Aabb(float3(-r, 0, -r), float3(r, max(1.0, 1.1 + prm.radius), r)).grown(0.25 * prm.blend);
    }

    static float roundedBox(float3 p, float3 halfSize, float rounding) {
        float3 q = abs(p) - (halfSize - rounding);
        return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
    }

    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        R box = sdfRaw<R>(roundedBox(q, 0.5, 0.1), 0);
        R ball = sdfRaw<R>(length(q - float3(0, 0.6, 0)) - prm.radius, 1);
        return R.opSmoothUnion(box, ball, prm.blend);
    }
}
