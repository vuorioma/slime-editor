// A square wall tower 12 m along the wall (X) and 14 m across it, its roof at y = 24 behind a crenellated parapet
// over a corbelled band, on a plinth, with arrow slits on its faces. The walkway (y = 15, 6 m wide) runs into it
// through an arched passage from tunnelFrom to tunnelTo along X: through the tower, or into a blind chamber at the
// wall's ends. Origin on the ground at its center. Slot 0 the stone, 1 the paving of the passage and the roof.
// It is in two parts, each culled by its own box: the body, and the crown on it.
import sdf;

public struct Tower : IShapeParts {
    public struct Params {
        public float tunnelFrom;
        public float tunnelTo;
    }

    public static const uint kParts = 2;
    static const uint kBody = 0;

    static const float3 kHalf = float3(6, 12, 7);  // the body's half size: its top is the roof
    static const float kWalkway = 15.0;
    static const float kRoof = 24.0;

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBody) return Aabb(float3(-6.3, 0, -7.3), float3(6.3, kRoof - 0.1, 7.3));
        return Aabb(float3(-6.4, kRoof - 1.0, -7.4), float3(6.4, kRoof + 2.6, 7.4));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kBody) return body<R>(p, prm);
        return crown<R>(p);
    }

    // The body on its plinth, with its slits and its passage.
    [Differentiable]
    static R body<R : ISdfValue>(float3 p, Params prm) {
        R r = sdfBox<R>(p - float3(0, (kRoof - 0.1) * 0.5, 0), float3(kHalf.x, (kRoof - 0.1) * 0.5, kHalf.z), 0, 0);
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.75, 0), float3(6.3, 0.75, 7.3), 0.08, 0));

        // Slits through the long faces on three levels, and through the short faces above the walls.
        Frame faces = mirrored(p, true, false, true);
        float3 f = faces.p;
        float level = f.y < 10.0 ? 7.0 : (f.y < 15.5 ? 12.5 : 20.5);
        R slits = sdfBox<R>(f - float3(3, level, kHalf.z), float3(0.12, 0.9, 0.5), 0, 0);
        slits = R.opUnion(slits, sdfBox<R>(f - float3(kHalf.x, 21.5, 4.8), float3(0.5, 0.9, 0.12), 0, 0));
        r = R.opSubtract(r, faces.apply(slits));

        // The passage: walls up to 17.5 m under a half-round vault, floored with paving at the walkway's height.
        float from = prm.tunnelFrom;
        float to = prm.tunnelTo;
        R passage = sdfBox<R>(p - float3((from + to) * 0.5, 16.2, 0), float3((to - from) * 0.5, 1.3, 3), 0, 0);
        passage = R.opUnion(passage, sdfCylinder<R>(p, float3(from, 17.5, 0), float3(to, 17.5, 0), 3, 0, 0));
        r = R.opSubtract(r, passage);
        float lo = max(from, -kHalf.x);
        float hi = min(to, kHalf.x);
        return R.opUnion(r, sdfBox<R>(p - float3((lo + hi) * 0.5, kWalkway - 0.05, 0), float3((hi - lo) * 0.5, 0.05, 3), 0, 1));
    }

    // The crown: a corbelled band, the roof's paving, and a parapet with merlons 1.1 m wide every 2.2 m, the corners'
    // shared.
    [Differentiable]
    static R crown<R : ISdfValue>(float3 p) {
        R r = sdfBox<R>(p - float3(0, kRoof - 0.5, 0), float3(6.4, 0.5, 7.4), 0.05, 0);
        r = R.opUnion(r, sdfBox<R>(p - float3(0, kRoof - 0.05, 0), float3(5.6, 0.05, 6.6), 0, 1));
        R wall = R.opSubtract(sdfBox<R>(p - float3(0, kRoof + 0.6, 0), float3(6.4, 0.6, 7.4), 0, 0),
                              sdfBox<R>(p - float3(0, kRoof + 0.6, 0), float3(5.6, 0.7, 6.6), 0, 0));
        r = R.opUnion(r, wall);
        Frame faces = mirrored(p, true, false, true);
        float3 alongX = repeated(faces.p, float3(2.2, 0, 0), float3(2, 0, 0));
        float3 alongZ = repeated(faces.p, float3(0, 0, 2.2), float3(0, 0, 3));
        R merlons = sdfBox<R>(alongX - float3(0, kRoof + 1.9, 7.0), float3(0.55, 0.7, 0.4), 0.03, 0);
        merlons = R.opUnion(merlons, sdfBox<R>(alongZ - float3(6.0, kRoof + 1.9, 0), float3(0.4, 0.7, 0.55), 0.03, 0));
        return R.opUnion(r, faces.apply(merlons));
    }
}
