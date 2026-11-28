// Profiles: 2D leaves in the XY plane, centered on the origin, each painted with one material slot. Their distance
// ignores Z and their gradient has no Z component; Extrude and Revolve (modifiers.slang) turn them into solids. UV:
// planar in their own XY. Mirrors the profile nodes in src/core/Sdf.h, and the gradients mirror src/core/Sdf.cpp.

import sdf.core;

public struct Circle : ISdf {
    public float radius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float r = length(p.xy);
        return R.leafGrad(r - radius, unitOr(float3(p.x, p.y, 0.0), float3(0, 1, 0)), slot, SurfaceUv.planar(p.xy));
    }
}

// Edges rounded by rounding, inside the size. The box form of Box (primitives.slang), in two dimensions.
public struct Rectangle : ISdf {
    public float2 halfSize;
    public float rounding;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 q = abs(p.xy) - (halfSize - rounding);
        float2 outside = max(q, 0.0);
        float l = length(outside);
        float2 direction;
        if (l > 0.0) {
            direction = outside / l;
        } else {
            float m = max(q.x, q.y);
            direction = float2(q.x == m ? 1.0 : 0.0, q.y == m ? 1.0 : 0.0);
        }
        float2 turn = float2(signOf(p.x), signOf(p.y));
        float d = l + min(max(q.x, q.y), 0.0) - rounding;
        return R.leafGrad(d, float3(direction * turn, 0.0), slot, SurfaceUv.planar(p.xy));
    }
}

// The segment from a to b. Its gradient is the direction from the segment to p; on the segment it is +Y.
public struct Segment : ISdf {
    public float2 a;
    public float2 b;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 ba = b - a;
        float2 pa = p.xy - a;
        float h = clamp(dot(pa, ba) / max(dot(ba, ba), 1e-9), 0.0, 1.0);
        float2 v = pa - ba * h;
        float l = length(v);
        float2 g = l > 1e-9 ? v / l : float2(0.0, 1.0);
        return R.leafGrad(l, float3(g, 0.0), slot, SurfaceUv.planar(p.xy));
    }
}

// Inigo Quilez's exact triangle: the nearest edge gives the length, and the sign comes from the componentwise minimum
// of the edges' cross products (the winding is folded into each one).
public struct Triangle : ISdf {
    public float2 a;
    public float2 b;
    public float2 c;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 q = p.xy;
        float2 e0 = b - a, e1 = c - b, e2 = a - c;
        float2 v0 = q - a, v1 = q - b, v2 = q - c;
        float2 pq0 = v0 - e0 * clamp(dot(v0, e0) / dot(e0, e0), 0.0, 1.0);
        float2 pq1 = v1 - e1 * clamp(dot(v1, e1) / dot(e1, e1), 0.0, 1.0);
        float2 pq2 = v2 - e2 * clamp(dot(v2, e2) / dot(e2, e2), 0.0, 1.0);
        float s = signOf(e0.x * e2.y - e0.y * e2.x);
        float l0 = dot(pq0, pq0), l1 = dot(pq1, pq1), l2 = dot(pq2, pq2);
        float c0 = s * (v0.x * e0.y - v0.y * e0.x);
        float c1 = s * (v1.x * e1.y - v1.y * e1.x);
        float c2 = s * (v2.x * e2.y - v2.y * e2.x);
        float2 pq = l0 <= min(l1, l2) ? pq0 : (l1 <= l2 ? pq1 : pq2);
        float side = signOf(min(c0, min(c1, c2)));
        float l = length(pq);
        float2 g = (l > 1e-9 ? pq / l : float2(0.0, 1.0)) * -side;
        float d = -sqrt(min(l0, min(l1, l2))) * side;
        return R.leafGrad(d, float3(g, 0.0), slot, SurfaceUv.planar(q));
    }
}

// A stroke of half-width halfWidth along the circle of the given radius, centered on the origin and open to the
// half aperture sc = (sin, cos), so it runs from -aperture/2 to +aperture/2 around +Y, with rounded ends. Inigo
// Quilez's arc, in the half plane x >= 0 (the gradient's X is turned back by the sign of p.x).
public struct Arc : ISdf {
    public float2 sc;
    public float radius;
    public float halfWidth;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 q = float2(abs(p.x), p.y);
        float d;
        float2 g;
        if (sc.y * q.x > sc.x * q.y) {
            // Beyond the aperture: the nearer end is the cap at sc * radius.
            float2 v = q - sc * radius;
            float l = length(v);
            d = l - halfWidth;
            g = l > 1e-9 ? v / l : sc;
        } else {
            // Within it: the distance to the circle.
            float l = length(q);
            d = abs(l - radius) - halfWidth;
            g = (l > 1e-9 ? q / l : float2(0.0, 1.0)) * signOf(l - radius);
        }
        return R.leafGrad(d, float3(g.x * signOf(p.x), g.y, 0.0), slot, SurfaceUv.planar(p.xy));
    }
}

// --- Function forms -------------------------------------------------------------------------------------------
// The profile at p (its Z is ignored), with the fields of its struct above in order and its material slot last.
// A profile is evaluated at the point extruded or revolved gives (modifiers.slang).

public R sdfCircle<R : ISdfValue>(float3 p, float radius, uint slot) {
    Circle n = { radius, slot };
    return n.eval<R>(p);
}

public R sdfRectangle<R : ISdfValue>(float3 p, float2 halfSize, float rounding, uint slot) {
    Rectangle n = { halfSize, rounding, slot };
    return n.eval<R>(p);
}

public R sdfSegment<R : ISdfValue>(float3 p, float2 a, float2 b, uint slot) {
    Segment n = { a, b, slot };
    return n.eval<R>(p);
}

public R sdfTriangle<R : ISdfValue>(float3 p, float2 a, float2 b, float2 c, uint slot) {
    Triangle n = { a, b, c, slot };
    return n.eval<R>(p);
}

// A stroke of the given half width along the circle of radius, open to apertureDegrees around +Y.
public R sdfArc<R : ISdfValue>(float3 p, float radius, float apertureDegrees, float halfWidth, uint slot) {
    float half = radians(apertureDegrees) * 0.5;
    Arc n = { float2(sin(half), cos(half)), radius, halfWidth, slot };
    return n.eval<R>(p);
}
