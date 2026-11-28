// One part of the hedge around a lawn, 1.1 m tall and 0.9 m thick: one of its four sides (parts 0 to 3), or one half
// of its curve along the plaza (parts 4 and 5), which overlap so that each half's box stays small. Every part is its
// own compact Object: one spanning the garden would be marched across all of it. Modeled in the courtyard's
// coordinates (garden.slang); origin is where the part's Object stands there. Slot 0.
import sdf;
import garden;

public struct Hedge : IShape {
    public struct Params {
        public float3 origin;
        public float side;  // 1 or -1: which side of X the lawn is on
        public uint part;
    }

    static const float kHeight = 1.1;
    static const float kThickness = 0.9;
    static const float kRounding = 0.3;
    // Bumpy, like clipped leaves.
    static const float kBumps = 0.04;
    static const float kBumpFrequency = 11.0;

    // A side runs from (x0, z0) to (x1, z1), x on the +X side. The plaza cuts the near sides from about 6.4 m out,
    // the stairs the west and south ones at 12.4 and 5.6 m. The sides overlap at the corners.
    [Differentiable]
    static float4 sideSpan(uint part) {
        static const float kNear = kLawnFrom + kThickness;
        static const float kFar = kLawnTo - kThickness;
        switch (part) {
        case 0: return float4(kLawnFrom, 6.0, kNear, 12.6);       // along the cross path's north-south arm
        case 1: return float4(kFar, kLawnFrom, kLawnTo, kLawnTo);  // along the border, by the east or west wing
        case 2: return float4(6.0, kLawnFrom, kLawnTo, kNear);     // along the cross path's east-west arm
        default: return float4(5.4, kFar, kLawnTo, kLawnTo);       // along the border, by the gatehouse's wing
        }
    }

    // Every point of the curve has x or z under 5.6 m, so these two boxes take it all between them.
    [Differentiable]
    static float3 curveBoxCenter(uint part, float side) { return part == 4 ? float3(side * 3.8, 0, 6.2) : float3(side * 6.2, 0, 3.8); }

    public static Aabb bounds(Params prm) {
        Aabb box;
        if (prm.part < 4) {
            float4 span = sideSpan(prm.part);
            box = Aabb(float3(min(prm.side * span.x, prm.side * span.z), 0, span.y), float3(max(prm.side * span.x, prm.side * span.z), kHeight, span.w));
        } else {
            box = Aabb.centered(curveBoxCenter(prm.part, prm.side), float3(1.8, 1, 1.8));
            box = Aabb(float3(box.lo.x, 0, box.lo.z), float3(box.hi.x, kHeight, box.hi.z));
        }
        return box.grown(kBumps).moved(-prm.origin);
    }

    [Differentiable]
    public static R eval<R : ISdfValue>(float3 local, Params prm) {
        float3 p = local + prm.origin;
        R r;
        if (prm.part < 4) {
            float4 span = sideSpan(prm.part);
            float3 center = float3(prm.side * (span.x + span.z) * 0.5, kHeight * 0.5, (span.y + span.w) * 0.5);
            r = sdfBox<R>(p - center, float3(span.z - span.x, kHeight, span.w - span.y) * 0.5, kRounding, 0);
            // The boxes stop a little past the cuts: a cut does not shrink a shape's bounds.
            r = R.opSubtract(r, gardenCuts<R>(p, prm.side, 3));
        } else {
            float3 q = p - float3(0, kHeight * 0.5, 0);
            r = R.opSubtract(sdfCylinder<R>(q, kPlazaRadius + kThickness, kHeight * 0.5, kRounding, 0), sdfCylinder<R>(q, kPlazaRadius, 1, 0, 0));
            r = R.opIntersect(r, sdfBox<R>(p - curveBoxCenter(prm.part, prm.side), float3(1.8, 1, 1.8), 0, 0));
        }
        return displaced(r, p, kBumps, kBumpFrequency);
    }
}
