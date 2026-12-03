// Curves: lines, 2D in the XY plane or 3D, made of three kinds of segment with a cheap nearest point: straight
// lines, circular arcs and quadratic Bezier curves. A curve has no inside and is never drawn on its own: fill, stroke
// and wire make profiles and shapes of it. A sample visits every segment in order, with a CurveHit carrying what it
// has learned so far: the nearest point, how far along the curve it is, the tangent there, the length so far, and
// for a 2D curve how many segments a ray from the sample toward +X crosses, which tells fill its inside.
//
// None of this is differentiated: a sample finds the nearest point first, then measures its distance to it, whose
// gradient does not depend on how the nearest point moves.

import sdf.core;
import sdf.primitives;
import sdf.modifiers;

public struct CurveHit {
    public float3 nearest;     // the nearest point found so far
    public float3 tangent;     // the curve's direction there, normalized
    public float along;        // the length from the curve's start to it
    public float distanceSq;   // its squared distance from the sample
    public float length;       // the length of the segments visited, all of the curve once all are
    public int crossings;      // segments the ray from the sample toward +X crosses, for a 2D curve

    public static CurveHit start() {
        CurveHit h;
        h.nearest = float3(0.0);
        h.tangent = float3(0.0, 1.0, 0.0);
        h.along = 0.0;
        h.distanceSq = 1e30;
        h.length = 0.0;
        h.crossings = 0;
        return h;
    }

    // The fraction of the curve's length its nearest point is at: 0 at the start, 1 at the end.
    public float fraction() { return along / max(length, 1e-9); }

    // Whether the sample is inside the closed 2D curve: an odd number of crossings.
    public bool inside() { return (crossings & 1) == 1; }

    [mutating]
    void consider(float3 q, float3 direction, float alongHere, float3 p) {
        float3 d = p - q;
        float dd = dot(d, d);
        if (dd < distanceSq) {
            distanceSq = dd;
            nearest = q;
            tangent = normalize(direction + float3(1e-12, 0.0, 0.0));
            along = alongHere;
        }
    }
}

// A straight segment from a to b.
public CurveHit curveLine(CurveHit hit, float3 p, float3 a, float3 b) {
    CurveHit h = hit;
    float3 ab = b - a;
    float abab = max(dot(ab, ab), 1e-12);
    float t = clamp(dot(p - a, ab) / abab, 0.0, 1.0);
    float segment = sqrt(abab);
    h.consider(a + ab * t, ab, h.length + segment * t, p);
    // The ray from p toward +X crosses the segment where it passes p's height, to p's right; the end at the lower
    // height counts and the other not, so a ray through a corner crosses once.
    if ((a.y > p.y) != (b.y > p.y)) {
        float x = a.x + (p.y - a.y) / (b.y - a.y) * (b.x - a.x);
        if (x > p.x) h.crossings++;
    }
    h.length += segment;
    return h;
}

// The length of the quadratic Bezier curve from a by way of control to b, from its start to t: the integral of its
// speed, in closed form (a square root and a log). Straight when the control point is on the chord.
float quadraticLength(float3 a, float3 control, float3 b, float t) {
    float3 u = control - a;
    float3 v = a - 2.0 * control + b;
    float A = 4.0 * dot(v, v);
    float B = 8.0 * dot(u, v);
    float C = 4.0 * dot(u, u);
    if (A < 1e-12) return t * sqrt(C);
    float sA = sqrt(A);
    float F1 = (2.0 * A * t + B) * sqrt(max(A * t * t + B * t + C, 0.0)) / (4.0 * A);
    float F0 = B * sqrt(C) / (4.0 * A);
    float k = (4.0 * A * C - B * B) / (8.0 * A * sA);
    float L1 = log(max(2.0 * sA * sqrt(max(A * t * t + B * t + C, 0.0)) + 2.0 * A * t + B, 1e-12));
    float L0 = log(max(2.0 * sA * sqrt(C) + B, 1e-12));
    return F1 - F0 + k * (L1 - L0);
}

// A quadratic Bezier segment from a by way of control to b.
public CurveHit curveQuadratic(CurveHit hit, float3 p, float3 a, float3 control, float3 b) {
    CurveHit h = hit;
    float t = bezierNearest(p, a, control, b);
    float3 u = control - a;
    float3 v = a - 2.0 * control + b;
    float3 q = a + (2.0 * u + v * t) * t;
    h.consider(q, u + v * t, h.length + quadraticLength(a, control, b, t), p);
    // Where the curve passes p's height: y(s) = a.y + 2 u.y s + v.y s^2, for s in [0, 1).
    float c0 = a.y - p.y, c1 = 2.0 * u.y, c2 = v.y;
    if (abs(c2) < 1e-9) {
        if (abs(c1) > 1e-12) {
            float s = -c0 / c1;
            if (s >= 0.0 && s < 1.0 && a.x + (2.0 * u.x + v.x * s) * s > p.x) h.crossings++;
        }
    } else {
        float disc = c1 * c1 - 4.0 * c2 * c0;
        if (disc > 0.0) {
            float r = sqrt(disc);
            float s0 = (-c1 - r) / (2.0 * c2), s1 = (-c1 + r) / (2.0 * c2);
            if (s0 >= 0.0 && s0 < 1.0 && a.x + (2.0 * u.x + v.x * s0) * s0 > p.x) h.crossings++;
            if (s1 >= 0.0 && s1 < 1.0 && a.x + (2.0 * u.x + v.x * s1) * s1 > p.x) h.crossings++;
        }
    }
    h.length += quadraticLength(a, control, b, 1.0);
    return h;
}

// Part of a circle of radius r about center, in the XY plane, counterclockwise from fromDeg to toDeg (measured from
// +X), or clockwise when toDeg is the smaller.
public CurveHit curveArc(CurveHit hit, float3 p, float3 center, float r, float fromDeg, float toDeg) {
    CurveHit h = hit;
    float from = radians(fromDeg), to = radians(toDeg);
    float sweep = to - from;
    float span = abs(sweep);
    float turn = sweep >= 0.0 ? 1.0 : -1.0;
    float2 d = p.xy - center.xy;
    // How far around from the start p is, in the arc's own direction, from 0 to a full turn.
    float around = atan2(d.y, d.x) - from;
    around = turn > 0.0 ? around : -around;
    around = around - 6.28318531 * floor(around / 6.28318531);
    // Past the end, the nearer end.
    float s = around <= span ? around : (around - span < 6.28318531 - around ? span : 0.0);
    float angle = from + turn * s;
    float3 q = float3(center.xy + r * float2(cos(angle), sin(angle)), center.z);
    h.consider(q, turn * float3(-sin(angle), cos(angle), 0.0), h.length + r * s, p);
    // The circle's crossings at p's height, to p's right, where they are on the arc.
    float dy = p.y - center.y;
    if (abs(dy) < r) {
        float w = sqrt(r * r - dy * dy);
        for (int k = 0; k < 2; k++) {
            float x = k == 0 ? w : -w;
            if (center.x + x <= p.x) continue;
            float a = atan2(dy, x) - from;
            a = turn > 0.0 ? a : -a;
            a = a - 6.28318531 * floor(a / 6.28318531);
            if (a < span) h.crossings++;
        }
    }
    h.length += r * span;
    return h;
}

// Where a polyline rounded by r leaves the straight on the way into corner, from previous: r back along the segment,
// at most half of it. The corner is rounded by a quadratic from there by way of the corner to cornerOut's point.
public float3 cornerIn(float3 previous, float3 corner, float r) {
    float3 d = corner - previous;
    float l = length(d);
    return corner - d / max(l, 1e-9) * min(r, 0.5 * l);
}

// Where it rejoins the straight on the way out of corner, toward next.
public float3 cornerOut(float3 corner, float3 next, float r) {
    float3 d = next - corner;
    float l = length(d);
    return corner + d / max(l, 1e-9) * min(r, 0.5 * l);
}

// The inside of the closed 2D curves a sample has visited, q its point in the XY plane: exact.
[Differentiable]
public R sdfFill<R : ISdfValue>(float3 q, CurveHit h, uint slot) {
    float d = length(q - h.nearest);
    return R.leafUv(h.inside() ? -d : d, slot, SurfaceUv.planar(q.xy));
}

// A band along a 2D curve, halfStart thick each side at its start and halfEnd at its end, evenly between, its ends
// round. Exact for an even thickness, close while it changes gently. UV: u along the curve, v across.
[Differentiable]
public R sdfStroke<R : ISdfValue>(float3 q, CurveHit h, no_diff float halfStart, no_diff float halfEnd, uint slot) {
    float d = length(q - h.nearest) - lerp(halfStart, halfEnd, h.fraction());
    return R.leafUv(d, slot, SurfaceUv.planar(float2(h.along, dot(q - h.nearest, float3(-h.tangent.y, h.tangent.x, 0.0)))));
}

// A round tube along a curve, radiusStart at its start and radiusEnd at its end, evenly between, its ends round. Exact
// for an even radius, close while it tapers gently. UV: u along the curve, v round it.
[Differentiable]
public R sdfWire<R : ISdfValue>(float3 p, CurveHit h, no_diff float radiusStart, no_diff float radiusEnd, uint slot) {
    float radius = lerp(radiusStart, radiusEnd, h.fraction());
    float d = length(p - h.nearest) - radius;
    float3 side = abs(h.tangent.y) < 0.99 ? float3(0.0, 1.0, 0.0) : float3(1.0, 0.0, 0.0);
    float3 u = normalize(cross(h.tangent, side));
    float3 v = cross(h.tangent, u);
    float3 off = p - h.nearest;
    float around = atan2(dot(off, v), dot(off, u)) * max(radius, 1e-6);
    return R.leafUv(d, slot, SurfaceUv.wrapped(float2(h.along, around), float2(0.0, 6.28318531 * max(radius, 1e-6))));
}

// A profile swept along a curve: evaluate the profile at the Sweep's point, then apply.
//
//     Sweep s = swept(p, h, float3(0, 1, 0), 0.0, float2(1.0), false);
//     R r = s.apply(sdfCircle<R>(s.p, 0.1, 0));
//
// The point is the sample in the profile's plane at the curve's nearest point: the profile's X to the curve's side
// and its Y as near up as the curve allows, turned by twistDegrees and scaled from scale.x to scale.y from the
// curve's start to its end. Past an open curve's ends the ends are flat. Exact for one profile while the curve bends
// more gently than the profile is wide, and away from where the curve runs along up.
public struct Sweep : IDifferentiable {
    public float3 p;
    no_diff float w;      // how far past an end the sample is; far below 0 when it is beside the curve
    no_diff float scale;  // the profile's scale here

    [Differentiable]
    public R apply<R : ISdfValue>(R r) {
        float d = r.distance() * scale;
        return r.withDistance(min(max(d, w), 0.0) + length(max(float2(d, w), 0.0)));
    }
}
[Differentiable]
public Sweep swept(float3 p, no_diff CurveHit h, no_diff float3 up, no_diff float twistDegrees, no_diff float2 scale, no_diff bool closed) {
    float3 t = h.tangent;
    float3 x = cross(up, t);
    if (dot(x, x) < 1e-8) x = cross(abs(t.x) < 0.9 ? float3(1, 0, 0) : float3(0, 1, 0), t);
    x = normalize(x);
    float3 y = cross(t, x);
    float f = h.fraction();
    float k = max(lerp(scale.x, scale.y, f), 1e-6);
    float a = radians(twistDegrees * f);
    float s, c;
    sincos(a, s, c);
    float3 d = p - h.nearest;
    float2 q = float2(dot(d, x), dot(d, y));
    Sweep result;
    result.p = float3(c * q.x + s * q.y, -s * q.x + c * q.y, 0.0) / k;
    result.scale = detach(k);
    bool atEnd = !closed && (h.along <= 1e-6 * h.length || h.along >= h.length * (1.0 - 1e-6));
    result.w = detach(atEnd ? abs(dot(d, t)) : -1e30);
    return result;
}

// What a pass over a curve's segments finds at a length along it: the point there and the curve's direction. Start
// with CurveAt.at(length) and visit the segments in order, as for CurveHit; a length past the end gives the end.
// Along a quadratic the point is placed by the curve's own parameter: close to evenly by length while its control
// point sits near the middle.
public struct CurveAt {
    public float3 point;
    public float3 tangent;
    float target;
    float length;  // of the segments visited before the one the length falls in
    bool found;

    public static CurveAt at(float target) {
        CurveAt c;
        c.point = float3(0.0);
        c.tangent = float3(0.0, 0.0, 1.0);
        c.target = target;
        c.length = 0.0;
        c.found = false;
        return c;
    }

    // Where in a segment this long the length falls, 0 to 1; the segment is then passed.
    [mutating]
    float enter(float segment) {
        float t = saturate((target - length) / max(segment, 1e-9));
        found = target <= length + segment;
        length += segment;
        return t;
    }
}

public CurveAt curveLineAt(CurveAt at, float3 a, float3 b) {
    CurveAt c = at;
    if (c.found) return c;
    float t = c.enter(length(b - a));
    c.point = lerp(a, b, t);
    c.tangent = normalize(b - a + float3(1e-12, 0.0, 0.0));
    return c;
}

public CurveAt curveQuadraticAt(CurveAt at, float3 a, float3 control, float3 b) {
    CurveAt c = at;
    if (c.found) return c;
    float t = c.enter(quadraticLength(a, control, b, 1.0));
    float3 u = control - a;
    float3 v = a - 2.0 * control + b;
    c.point = a + (2.0 * u + v * t) * t;
    c.tangent = normalize(u + v * t + float3(1e-12, 0.0, 0.0));
    return c;
}

public CurveAt curveArcAt(CurveAt at, float3 center, float r, float fromDeg, float toDeg) {
    CurveAt c = at;
    if (c.found) return c;
    float from = radians(fromDeg), sweep = radians(toDeg) - from;
    float t = c.enter(r * abs(sweep));
    float angle = from + sweep * t;
    float turn = sweep >= 0.0 ? 1.0 : -1.0;
    c.point = float3(center.xy + r * float2(cos(angle), sin(angle)), center.z);
    c.tangent = turn * float3(-sin(angle), cos(angle), 0.0);
    return c;
}

// Where along a curve the copy nearest the sample is, for count copies spaced evenly along it by length: from end to
// end along an open curve, and all round a closed one.
public float nearestCopy(CurveHit h, float count, bool closed) {
    float step = h.length / max(closed ? count : count - 1.0, 1.0);
    float k = round(h.along / max(step, 1e-9));
    k = closed ? k - count * floor(k / count) : clamp(k, 0.0, count - 1.0);
    return k * step;
}

// The frame of a part placed on a curve at c, its +Z along the curve and its Y as near up as the curve allows: model
// it at the origin, facing +Z.
[Differentiable]
public Frame onCurve(float3 p, no_diff CurveAt c, no_diff float3 up) {
    float3 t = c.tangent;
    float3 x = cross(up, t);
    if (dot(x, x) < 1e-8) x = cross(abs(t.x) < 0.9 ? float3(1, 0, 0) : float3(0, 1, 0), t);
    x = normalize(x);
    float3 y = cross(t, x);
    float3 d = p - c.point;
    // Its columns are the part's axes in the outer frame.
    float3x3 turn = float3x3(x.x, y.x, t.x, x.y, y.y, t.y, x.z, y.z, t.z);
    return Frame(float3(dot(d, x), dot(d, y), dot(d, t)), turn, 1.0);
}
