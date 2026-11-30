// A 28.4 m stretch of curtain wall along X, between two towers (its ends go 0.2 m into them): a battered stone body
// 11 m thick at its foot and 8 m at its top, a walkway 6 m wide on top at y = 15, a crenellated parapet with arrow
// slits along the outer side (-Z) over a row of corbels, and a low coped parapet along the inner side (+Z). Origin on
// the ground under the middle of the walkway. Slot 0 the stone, 1 the walkway's paving.
// It is in three parts, each culled by its own box: the body with the walkway, the outer parapet, the inner parapet.
import sdf;

public struct WallSegment : IShapeParts {
    public struct Params {}

    public static const uint kParts = 3;
    static const uint kBody = 0;
    static const uint kOuter = 1;
    static const uint kInner = 2;

    static const float kHalfLength = 14.2;
    static const float kTop = 15.0;    // the walkway's surface
    static const float kWalk = 3.0;    // half the walkway's width: the parapets' faces
    static const float kCrest = 4.0;   // half the body's thickness at its top: the parapets' backs
    static const float kFoot = 5.5;    // and at the ground
    static const float kCrenel = 16.2; // the parapet's top between the merlons

    public static Aabb partBounds(uint part, Params prm) {
        if (part == kBody) return Aabb(float3(-kHalfLength, 0, -kFoot - 0.3), float3(kHalfLength, kTop, kFoot + 0.3));
        if (part == kOuter) return Aabb(float3(-kHalfLength, 13.85, -kCrest - 0.35), float3(kHalfLength, 17.6, -kWalk));
        return Aabb(float3(-kHalfLength, kTop - 0.1, kWalk - 0.08), float3(kHalfLength, 16.08, kCrest + 0.08));
    }

    [Differentiable]
    public static R evalPart<R : ISdfValue>(uint part, float3 p, Params prm) {
        if (part == kBody) return body<R>(p);
        if (part == kOuter) return outerParapet<R>(p);
        return innerParapet<R>(p);
    }

    // The body, its section narrowing from the foot to the top, on a plinth, under the walkway's paving.
    [Differentiable]
    static R body<R : ISdfValue>(float3 p) {
        const float top = kTop - 0.1;
        Extrusion e = extruded(float3(p.z, p.y - top * 0.5, p.x), kHalfLength);
        R r = e.apply(sdfIsoscelesTrapezoid<R>(e.p, kFoot, kCrest, top * 0.5, 0));
        r = R.opUnion(r, sdfBox<R>(p - float3(0, 0.6, 0), float3(kHalfLength, 0.6, kFoot + 0.3), 0.08, 0));
        return R.opUnion(r, sdfBox<R>(p - float3(0, kTop - 0.05, 0), float3(kHalfLength, 0.05, kWalk), 0, 1));
    }

    // The outer parapet: a breastwork to kCrenel, merlons 1.2 m wide every 2 m with a slit through each, and a moulding
    // on corbels along the outer face below it.
    [Differentiable]
    static R outerParapet<R : ISdfValue>(float3 p) {
        const float z = -(kWalk + kCrest) * 0.5;
        const float depth = (kCrest - kWalk) * 0.5;
        R r = sdfBox<R>(p - float3(0, (kTop - 0.1 + kCrenel) * 0.5, z), float3(kHalfLength, (kCrenel - kTop + 0.1) * 0.5, depth), 0, 0);

        float3 m = repeated(p, float3(2, 0, 0), float3(6, 0, 0));
        R merlon = sdfBox<R>(m - float3(0, kCrenel + 0.7, z), float3(0.6, 0.7, depth), 0.03, 0);
        merlon = R.opSubtract(merlon, sdfBox<R>(m - float3(0, kCrenel + 0.6, z), float3(0.05, 0.45, depth + 0.1), 0, 0));
        r = R.opUnion(r, merlon);

        r = R.opUnion(r, sdfBox<R>(p - float3(0, 14.75, -kCrest - 0.15), float3(kHalfLength, 0.15, 0.2), 0.02, 0));
        float3 c = repeated(p, float3(1, 0, 0), float3(14, 0, 0));
        return R.opUnion(r, sdfBox<R>(c - float3(0, 14.3, -kCrest - 0.12), float3(0.15, 0.3, 0.15), 0.02, 0));
    }

    // The inner parapet: waist high, under a coping stone.
    [Differentiable]
    static R innerParapet<R : ISdfValue>(float3 p) {
        const float z = (kWalk + kCrest) * 0.5;
        R r = sdfBox<R>(p - float3(0, 15.45, z), float3(kHalfLength, 0.55, (kCrest - kWalk) * 0.5), 0.03, 0);
        return R.opUnion(r, sdfBox<R>(p - float3(0, 16.0, z), float3(kHalfLength, 0.08, (kCrest - kWalk) * 0.5 + 0.08), 0.03, 0));
    }
}
