// Profiles: 2D leaves in the XY plane, centered on the origin, each painted with one material slot. Their distance
// ignores Z; extruded and revolved (modifiers.slang) turn them into solids. UV: planar in their own XY. A shape file
// calls them through the function forms at the end (sdfCircle<R> and so on).

import sdf.core;

struct Circle {
    float radius;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) { return R.leafUv(length(p.xy) - radius, slot, SurfaceUv.planar(p.xy)); }
}

// Edges rounded by rounding, inside the size. The box form of Box (primitives.slang), in two dimensions.
struct Rectangle {
    float2 halfSize;
    float rounding;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 q = abs(p.xy) - (halfSize - rounding);
        float d = length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - rounding;
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// The segment from a to b.
struct Segment {
    float2 a;
    float2 b;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 ba = b - a;
        float2 pa = p.xy - a;
        float h = clamp(dot(pa, ba) / max(dot(ba, ba), 1e-9), 0.0, 1.0);
        return R.leafUv(length(pa - ba * h), slot, SurfaceUv.planar(p.xy));
    }
}

// Inigo Quilez's exact triangle: the nearest edge gives the length, and the sign comes from the componentwise minimum
// of the edges' cross products (the winding is folded into each one).
struct Triangle {
    float2 a;
    float2 b;
    float2 c;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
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
        // The length of the nearest edge's vector, rather than the square root of its squared length, whose
        // derivative is clamped near zero.
        float2 pq = l0 <= min(l1, l2) ? pq0 : (l1 <= l2 ? pq1 : pq2);
        float d = -length(pq) * signOf(min(c0, min(c1, c2)));
        return R.leafUv(d, slot, SurfaceUv.planar(q));
    }
}

// A stroke of half-width halfWidth along the circle of the given radius, centered on the origin and open to the
// half aperture sc = (sin, cos), so it runs from -aperture/2 to +aperture/2 around +Y, with rounded ends. Inigo
// Quilez's arc, in the half plane x >= 0.
struct Arc {
    float2 sc;
    float radius;
    float halfWidth;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 q = float2(abs(p.x), p.y);
        // Beyond the aperture the nearer end is the cap at sc * radius; within it, the distance is to the circle.
        float d = sc.y * q.x > sc.x * q.y ? length(q - sc * radius) - halfWidth : abs(length(q) - radius) - halfWidth;
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// A regular polygon of sides sides, radius from its center to each corner, a corner on +Y. Inigo Quilez's: the point
// folded into one side's sector, then the distance to that side.
struct RegularPolygon {
    float radius;
    float sides;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float an = 3.14159265 / sides;
        float2 acs = float2(cos(an), sin(an));
        float a = atan2(p.x, p.y);
        float bn = a - 2.0 * an * floor(a / (2.0 * an)) - an;
        float2 q = length(p.xy) * float2(cos(bn), abs(sin(bn)));
        q -= radius * acs;
        q.y += clamp(-q.y, 0.0, radius * acs.y);
        return R.leafUv(length(q) * signOf(q.x), slot, SurfaceUv.planar(p.xy));
    }
}

// A trapezoid symmetric about Y: bottomHalfWidth at -halfHeight, topHalfWidth at +halfHeight. The cross section of
// Cone (primitives.slang).
struct IsoscelesTrapezoid {
    float bottomHalfWidth;
    float topHalfWidth;
    float halfHeight;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 q = float2(abs(p.x), p.y);
        float2 k1 = float2(topHalfWidth, halfHeight);
        float2 k2 = float2(topHalfWidth - bottomHalfWidth, 2.0 * halfHeight);
        float2 ca = float2(q.x - min(q.x, q.y < 0.0 ? bottomHalfWidth : topHalfWidth), abs(q.y) - halfHeight);
        float2 cb = q - k1 + k2 * clamp(dot(k1 - q, k2) / dot(k2, k2), 0.0, 1.0);
        float s = (cb.x < 0.0 && ca.y < 0.0) ? -1.0 : 1.0;
        // The length of the nearer vector, rather than the square root of the smaller squared length, whose derivative
        // is clamped near zero.
        float d = s * length(dot(ca, ca) < dot(cb, cb) ? ca : cb);
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// Along Y: a circle of bottomRadius at -halfHeight and one of topRadius at +halfHeight, and the tangents that join
// them.
struct UnevenCapsule {
    float bottomRadius;
    float topRadius;
    float halfHeight;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float d = sdRoundCone(float2(p.x, p.y + halfHeight), bottomRadius, topRadius, 2.0 * halfHeight);
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// No closed form is cheap, so as Ellipsoid (primitives.slang): outside, the approximation scaled down to stay a
// bound; inside, (k0 - 1) times the smaller radius.
struct Ellipse {
    float2 radii;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float k0 = length(p.xy / radii);
        float k1 = length(p.xy / (radii * radii));
        float d = k0 < 1.0 ? (k0 - 1.0) * min(radii.x, radii.y) : k0 * (k0 - 1.0) / k1 * 0.8;
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// A closed polygon through the N corners, in either winding; it may be concave but not cross itself. Inigo Quilez's:
// the nearest edge gives the length, and a crossing count of the edges gives the sign.
struct Polygon<let N : int> {
    float2 corners[N];
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 q = p.xy;
        float2 nearest = q - corners[0];
        float s = 1.0;
        [ForceUnroll]
        for (int i = 0; i < N; i++) {
            int j = i == 0 ? N - 1 : i - 1;
            float2 e = corners[j] - corners[i];
            float2 w = q - corners[i];
            float2 b = w - e * clamp(dot(w, e) / dot(e, e), 0.0, 1.0);
            if (dot(b, b) < dot(nearest, nearest)) nearest = b;
            bool3 c = bool3(q.y >= corners[i].y, q.y < corners[j].y, e.x * w.y > e.y * w.x);
            if (all(c) || !any(c)) s = -s;
        }
        return R.leafUv(s * length(nearest), slot, SurfaceUv.planar(q));
    }
}

// A star of points points, its tips radius from the center, the corners between them inner from it, a tip on +Y.
// The point folded into one tip's half sector, then the distance to the edge from the tip to the corner.
[Differentiable]
float starDistance(float2 p, float radius, float inner, no_diff uint points) {
    float half = 3.14159265 / float(points);
    float around = atan2(p.x, p.y);
    around -= 2.0 * half * floor(around / (2.0 * half) + 0.5);
    float2 q = length(p) * float2(cos(around), abs(sin(around)));
    float2 tip = float2(radius, 0.0);
    float2 edge = inner * float2(cos(half), sin(half)) - tip;
    float2 w = q - tip;
    float d = length(w - edge * clamp(dot(w, edge) / dot(edge, edge), 0.0, 1.0));
    return edge.x * w.y - edge.y * w.x > 0.0 ? -d : d;
}

// A flight of count steps rising toward +X from the origin, each step.x deep and step.y tall, solid down to y = 0
// and back to x = count * step.x. Inigo Quilez's: the distance to the floor and the back, and to the nearest step,
// found by turning the point onto the flight's slope.
[Differentiable]
float stairsDistance(float2 p, float2 step, float count) {
    float2 total = step * count;
    float2 toFloor = p - float2(clamp(p.x, 0.0, total.x), 0.0);
    float2 toBack = p - float2(total.x, clamp(p.y, 0.0, total.y));
    float d = min(dot(toFloor, toFloor), dot(toBack, toBack));
    float s = signOf(max(-p.y, p.x - total.x));
    float diagonal = length(step);
    p = float2(step.x * p.x + step.y * p.y, -step.y * p.x + step.x * p.y) / diagonal;
    float id = clamp(round(p.x / diagonal), 0.0, count - 1.0);
    p.x -= id * diagonal;
    p = float2(step.x * p.x - step.y * p.y, step.y * p.x + step.x * p.y) / diagonal;
    float half = step.y * 0.5;
    p.y -= half;
    if (p.y > half * signOf(p.x)) s = 1.0;
    p = (id < 0.5 || p.x > 0.0) ? p : -p;
    float2 toRiser = p - float2(0.0, clamp(p.y, -half, half));
    float2 toTread = p - float2(clamp(p.x, 0.0, step.x), half);
    d = min(d, min(dot(toRiser, toRiser), dot(toTread, toTread)));
    return sqrt(d) * s;
}

// A plus sign: two bars halfSize.y * 2 thick crossing at the origin, each halfSize.x * 2 long. Inigo Quilez's cross.
[Differentiable]
float crossDistance(float2 p, float2 halfSize) {
    p = abs(p);
    p = p.y > p.x ? p.yx : p;
    float2 q = p - halfSize;
    float k = max(q.y, q.x);
    float2 w = k > 0.0 ? q : float2(halfSize.y - p.x, -k);
    return signOf(k) * length(max(w, 0.0));
}

// A diamond halfSize.x * 2 wide and halfSize.y * 2 tall, its corners on the axes. Inigo Quilez's rhombus.
[Differentiable]
float rhombusDistance(float2 p, float2 halfSize) {
    p = abs(p);
    float2 a = halfSize - 2.0 * p;
    float h = clamp((a.x * halfSize.x - a.y * halfSize.y) / dot(halfSize, halfSize), -1.0, 1.0);
    float d = length(p - 0.5 * halfSize * float2(1.0 - h, 1.0 + h));
    return d * signOf(p.x * halfSize.y + p.y * halfSize.x - halfSize.x * halfSize.y);
}

// A superellipse halfSize.x * 2 wide and halfSize.y * 2 tall: |x / w|^n + |y / h|^n = 1. n = 2 is the ellipse, 4
// the squircle of a cushion or a phone, and higher squarer. The implicit value over its gradient: exact for a circle,
// close near the curve. Scaled by the larger coordinate first, so that a high n does not overflow.
[Differentiable]
float squircleDistance(float2 p, float2 halfSize, float n) {
    float2 q = abs(p) / halfSize + 1e-6;
    float m = max(q.x, q.y);
    float2 t = q / m;
    float s = m * pow(pow(t.x, n) + pow(t.y, n), 1.0 / n);
    float2 gradient = pow(q / s, n - 1.0) / halfSize;
    return (s - 1.0) / length(gradient);
}

// A heart, its point at the origin and its lobes above, size its height to the dip between them; the lobes rise
// to 1.104 size. Inigo Quilez's heart, for size 1, scaled.
[Differentiable]
float heartDistance(float2 p, float size) {
    p /= size;
    p.x = abs(p.x);
    float2 lobe = p - float2(0.25, 0.75);
    if (p.y + p.x > 1.0) return (length(lobe) - 0.35355339) * size;
    float2 top = p - float2(0.0, 1.0);
    float2 side = p - 0.5 * max(p.x + p.y, 0.0);
    return sqrt(min(dot(top, top), dot(side, side))) * signOf(p.x - p.y) * size;
}

// A crescent: the circle of radius at the origin without the circle of cut radius offset along +X, its horns
// toward +X. Inigo Quilez's moon.
[Differentiable]
float moonDistance(float2 p, float radius, float cut, float offset) {
    p.y = abs(p.y);
    float a = (radius * radius - cut * cut + offset * offset) / (2.0 * offset);
    float b = sqrt(max(radius * radius - a * a, 0.0));
    if (offset * (p.x * b - p.y * a) > offset * offset * max(b - p.y, 0.0)) return length(p - float2(a, b));
    return max(length(p) - radius, -(length(p - float2(offset, 0.0)) - cut));
}

// A lens, pointed at both ends: width across X, height along Y, the meeting of two circles. Inigo Quilez's vesica.
[Differentiable]
float lensDistance(float2 p, float halfWidth, float halfHeight) {
    float r = (halfWidth * halfWidth + halfHeight * halfHeight) / (2.0 * halfWidth);
    float d = r - halfWidth;
    p = abs(p);
    return (p.y - halfHeight) * d > p.x * halfHeight ? length(p - float2(0.0, halfHeight)) : length(p + float2(d, 0.0)) - r;
}

// An egg standing on +Y: a circle of radius at the origin below, narrowing to a round tip of top. Inigo Quilez's,
// its top at y = sqrt(3) (radius - top) + top.
[Differentiable]
float eggDistance(float2 p, float radius, float top) {
    float k = 1.7320508;
    float r = radius - top;
    p.x = abs(p.x);
    float d = p.y < 0.0 ? length(p) - r : (k * (p.x + r) < p.y ? length(float2(p.x, p.y - k * r)) : length(float2(p.x + r, p.y)) - 2.0 * r);
    return d - top;
}

// A slice of a circle of radius, open to apertureDegrees around +Y. Inigo Quilez's pie.
[Differentiable]
float pieDistance(float2 p, float radius, float apertureDegrees) {
    float half = radians(clamp(apertureDegrees, 0.0, 360.0) * 0.5);
    float2 c = float2(sin(half), cos(half));
    p.x = abs(p.x);
    float l = length(p) - radius;
    float m = length(p - c * clamp(dot(p, c), 0.0, radius));
    return max(l, m * signOf(c.y * p.x - c.x * p.y));
}

// --- Function forms -------------------------------------------------------------------------------------------
// The profile at p (its Z is ignored), with the fields of its struct above in order and its material slot last.
// A profile is evaluated at the point extruded or revolved gives (modifiers.slang).

[Differentiable]
public R sdfCircle<R : ISdfValue>(float3 p, float radius, uint slot) {
    Circle n = { radius, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfRectangle<R : ISdfValue>(float3 p, float2 halfSize, float rounding, uint slot) {
    Rectangle n = { halfSize, rounding, slot };
    return n.eval<R>(p);
}

// The rectangle, its corners bevelled flat at 45 degrees, cut back chamfer along both sides. Exact.
[Differentiable]
public R sdfChamferRectangle<R : ISdfValue>(float3 p, float2 halfSize, float chamfer, uint slot) {
    return R.leafUv(sdChamferedCorner(abs(p.xy) - halfSize, chamfer), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfSegment<R : ISdfValue>(float3 p, float2 a, float2 b, uint slot) {
    Segment n = { a, b, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfTriangle<R : ISdfValue>(float3 p, float2 a, float2 b, float2 c, uint slot) {
    Triangle n = { a, b, c, slot };
    return n.eval<R>(p);
}

// A stroke of the given half width along the circle of radius, open to apertureDegrees around +Y.
[Differentiable]
public R sdfArc<R : ISdfValue>(float3 p, float radius, float apertureDegrees, float halfWidth, uint slot) {
    float half = radians(apertureDegrees) * 0.5;
    Arc n = { float2(sin(half), cos(half)), radius, halfWidth, slot };
    return n.eval<R>(p);
}

// A pentagon is sides 5, a hexagon 6, an octagon 8.
[Differentiable]
public R sdfRegularPolygon<R : ISdfValue>(float3 p, float radius, no_diff uint sides, uint slot) {
    RegularPolygon n = { radius, float(sides), slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfIsoscelesTrapezoid<R : ISdfValue>(float3 p, float bottomHalfWidth, float topHalfWidth, float halfHeight, uint slot) {
    IsoscelesTrapezoid n = { bottomHalfWidth, topHalfWidth, halfHeight, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfUnevenCapsule<R : ISdfValue>(float3 p, float bottomRadius, float topRadius, float halfHeight, uint slot) {
    UnevenCapsule n = { bottomRadius, topRadius, halfHeight, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfEllipse<R : ISdfValue>(float3 p, float2 radii, uint slot) {
    Ellipse n = { radii, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfStar<R : ISdfValue>(float3 p, float radius, float inner, no_diff uint points, uint slot) {
    return R.leafUv(starDistance(p.xy, radius, inner, points), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfStairs<R : ISdfValue>(float3 p, float2 step, float count, uint slot) {
    return R.leafUv(stairsDistance(p.xy, step, count), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfCross<R : ISdfValue>(float3 p, float2 halfSize, uint slot) {
    return R.leafUv(crossDistance(p.xy, halfSize), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfRhombus<R : ISdfValue>(float3 p, float2 halfSize, uint slot) {
    return R.leafUv(rhombusDistance(p.xy, halfSize), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfSquircle<R : ISdfValue>(float3 p, float2 halfSize, float n, uint slot) {
    return R.leafUv(squircleDistance(p.xy, halfSize, n), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfHeart<R : ISdfValue>(float3 p, float size, uint slot) {
    return R.leafUv(heartDistance(p.xy, size), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfMoon<R : ISdfValue>(float3 p, float radius, float cut, float offset, uint slot) {
    return R.leafUv(moonDistance(p.xy, radius, cut, offset), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfLens<R : ISdfValue>(float3 p, float halfWidth, float halfHeight, uint slot) {
    return R.leafUv(lensDistance(p.xy, halfWidth, halfHeight), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfEgg<R : ISdfValue>(float3 p, float radius, float top, uint slot) {
    return R.leafUv(eggDistance(p.xy, radius, top), slot, SurfaceUv.planar(p.xy));
}

[Differentiable]
public R sdfPie<R : ISdfValue>(float3 p, float radius, float apertureDegrees, uint slot) {
    return R.leafUv(pieDistance(p.xy, radius, apertureDegrees), slot, SurfaceUv.planar(p.xy));
}

//     float2 corners[4] = { float2(0, 0), float2(1, 0), float2(1, 1), float2(0, 0.5) };
//     R r = sdfPolygon<R, 4>(p, corners, 0);
[Differentiable]
public R sdfPolygon<R : ISdfValue, let N : int>(float3 p, float2 corners[N], uint slot) {
    Polygon<N> n = { corners, slot };
    return n.eval<R>(p);
}
