// The blob from the file's own math, with the gradients Slang's automatic differentiation works out: each distance
// is a [Differentiable] function of the point, and bwd_diff gives its gradient in one backward pass.
import sdf;

public struct AdBlob : IShape {
    public struct Params {
        public float radius;
        public float blend;
    }

    public static Aabb bounds(Params prm) {
        float r = max(0.5, prm.radius);
        return Aabb(float3(-r, 0, -r), float3(r, max(1.0, 1.1 + prm.radius), r)).grown(0.25 * prm.blend);
    }

    [Differentiable]
    static float roundedBox(float3 p, no_diff float3 halfSize, no_diff float rounding) {
        float3 q = abs(p) - (halfSize - rounding);
        return length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
    }

    [Differentiable]
    static float ball(float3 p, no_diff float radius) { return length(p) - radius; }

    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float3 q = p - float3(0, 0.5, 0);
        float3 c = q - float3(0, 0.6, 0);

        DifferentialPair<float3> dq = diffPair(q);
        bwd_diff(roundedBox)(dq, 0.5, 0.1, 1.0);
        DifferentialPair<float3> dc = diffPair(c);
        bwd_diff(ball)(dc, prm.radius, 1.0);

        R box = R.leafGrad(roundedBox(q, 0.5, 0.1), dq.d, 0, SurfaceUv.none());
        R sphere = R.leafGrad(ball(c, prm.radius), dc.d, 1, SurfaceUv.none());
        return R.opSmoothUnion(box, sphere, prm.blend);
    }
}
