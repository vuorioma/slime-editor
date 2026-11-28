// A round corner tower 10 m across and 20 m to its battlements: arrow slits on two levels, a corbelled crown with 16
// merlons, and a conical roof (slot 1) rising from inside them, with a flagpole on its tip. Origin on the ground at
// its center. Slot 0 is the stone.
import sdf;

public struct Tower : IShape {
    public struct Params {}

    static const float kRadius = 5.0;
    static const float kHeight = 20.0;
    static const float kTip = kHeight + 1.2 + 10.0;

    public static Aabb bounds(Params prm) { return Aabb(float3(-5.7, 0, -5.7), float3(5.7, kTip + 3.7, 5.7)); }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) {
        // Six slits around, on two levels: the nearer level's.
        Frame around = repeatedPolar(p, 6);
        float3 s = around.p - float3(kRadius, p.y < 11.0 ? 8.0 : 14.0, 0);
        R slits = around.apply(sdfBox<R>(s, float3(0.6, 0.8, 0.15), 0, 0));
        R r = R.opSubtract(sdfCylinder<R>(p - float3(0, kHeight * 0.5, 0), kRadius, kHeight * 0.5, 0, 0), slits);

        if (reaches(p, Aabb(float3(-5.7, kHeight, -5.7), float3(5.7, kTip + 3.7, 5.7)), r)) {
            r = R.opUnion(r, sdfCylinder<R>(p - float3(0, kHeight + 0.6, 0), kRadius + 0.6, 0.6, 0, 0));
            Frame merlon = repeatedPolar(p, 16);
            r = R.opUnion(r, merlon.apply(sdfBox<R>(merlon.p - float3(kRadius + 0.15, kHeight + 1.8, 0), float3(0.45, 0.6, 0.55), 0, 0)));
            r = R.opUnion(r, sdfCone<R>(p - float3(0, kHeight + 1.2 + 5, 0), 5, kRadius - 0.2, 0, 1));
            r = R.opUnion(r, sdfCylinder<R>(p - float3(0, kTip + 1.5, 0), 0.06, 2, 0, 0));
            r = R.opUnion(r, sdfSphere<R>(p - float3(0, kTip + 3.55, 0), 0.12, 0));
        }
        return r;
    }
}
