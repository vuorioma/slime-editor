// A boulder about size meters across: a squat rock with flattened faces and a lumpy surface, turned and shaped by
// seed. Its base is at y = 0, sunk a little.
import sdf;

public struct Boulder : IShape {
    public struct Params {
        public float size;
        public float seed;
    }

    public static Aabb bounds(Params prm) {
        float r = 0.75 * prm.size;
        return Aabb(float3(-r, -0.2 * prm.size, -r), float3(r, 0.7 * prm.size, r));
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        float s = prm.size;
        Frame turn = rotatedY(p - float3(0, 0.22 * s, 0), prm.seed * 360.0);
        float3 q = turn.p;
        float lean = no_diff(frac(prm.seed * 13.7)) - 0.5;
        R body = sdfEllipsoid<R>(q, float3(0.5, 0.36, 0.42) * s * float3(1.0 + 0.3 * lean, 1.0, 1.0 - 0.3 * lean), 0);
        // Faces cut by a box turned against the body, rounded into it.
        Frame tilt = rotatedZ(q, 20.0 * lean);
        R faces = sdfBox<R>(tilt.p, float3(0.44, 0.3, 0.37) * s, 0.04 * s, 0);
        R rock = R.opSmoothIntersect(body, tilt.apply(faces), 0.1 * s);
        return turn.apply(displaced(rock, q + prm.seed * 17.0, 0.035 * s, 7.0 / s));
    }
}
