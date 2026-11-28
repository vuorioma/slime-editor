// A two-tier marble fountain: a wide basin with a rounded rim on a step, and a bowl on a fluted pedestal, with a
// plinth rising out of the bowl to 2.95 m. Origin on the ground at its center. Slot 0.
import sdf;
import fluted_column;

public struct Fountain : IShape {
    public struct Params {}

    static const float kPlinthTop = 2.95;

    public static Aabb bounds(Params prm) { return Aabb(float3(-3.6, 0, -3.6), float3(3.6, kPlinthTop, 3.6)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        // Around the edge: the step, the basin and its rim.
        R r = sdfCylinder<R>(p - float3(0, 0.075, 0), 3.6, 0.075, 0.04, 0);
        R basin = R.opSubtract(sdfCylinder<R>(p - float3(0, 0.35, 0), 3.2, 0.35, 0, 0), sdfCylinder<R>(p - float3(0, 0.85, 0), 2.9, 0.5, 0, 0));
        r = R.opUnion(r, basin);
        r = R.opUnion(r, sdfTorus<R>(p - float3(0, 0.7, 0), 3.05, 0.18, 0));

        // In the middle: the pedestal, the bowl with its rim, and the plinth.
        if (reaches(p, Aabb(float3(-1.35, 0, -1.35), float3(1.35, kPlinthTop, 1.35)), r)) {
            r = R.opUnion(r, flutedColumn<R>(p, 0.35, 2.1, 12, 0));
            R bowl = R.opSubtract(sdfCone<R>(p - float3(0, 2.3, 0), 0.25, 0.35, 1.3, 0), sdfCylinder<R>(p - float3(0, 2.6, 0), 1.15, 0.25, 0, 0));
            r = R.opUnion(r, bowl);
            r = R.opUnion(r, sdfTorus<R>(p - float3(0, 2.55, 0), 1.22, 0.08, 0));
            r = R.opUnion(r, sdfCylinder<R>(p - float3(0, (kPlinthTop + 2.1) * 0.5, 0), 0.45, (kPlinthTop - 2.1) * 0.5, 0, 0));
            r = R.opUnion(r, sdfCylinder<R>(p - float3(0, kPlinthTop - 0.1, 0), 0.85, 0.1, 0.04, 0));
        }
        return r;
    }
}
