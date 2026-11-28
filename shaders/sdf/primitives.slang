// Primitives: leaves of a shape, each in its own local space, centered on the origin, and
// painted with one material slot. Each one also gives its surface a UV in its own frame, in meters
// (SurfaceUv in core.slang). Their gradients are Slang's automatic differentiation of the distance. A shape file
// calls them through the function forms at the end (sdfSphere<R> and so on); the structs hold the math.

import sdf.core;

// UV: latitude and longitude, in meters along the surface, so the equator's arc length wraps around.
// The poles pinch the texture.
struct Sphere {
    float radius;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float r = length(p);
        float2 uv = float2(atan2(p.z, p.x) * radius, asin(clamp(p.y / max(r, 1e-6), -1.0, 1.0)) * radius);
        return R.leafUv(r - radius, slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Edges rounded by rounding, inside the size. UV: each face is planar, on the two axes it spans. The
// face is the one the point is furthest out on, relative to the half size.
struct Box {
    float3 halfSize;
    float rounding;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float3 face = abs(p) / max(halfSize, 1e-6);
        float2 uv = face.x >= max(face.y, face.z) ? p.zy : (face.y >= face.z ? p.xz : p.xy);
        float3 q = abs(p) - (halfSize - rounding);
        float d = length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
        return R.leafUv(d, slot, SurfaceUv.planar(uv));
    }
}

// Along Y: the segment from -halfLength to +halfLength, swept by a sphere. UV: the body wraps with u
// as arc length and v as the height, and the caps continue v as latitude, so the seams meet.
struct Capsule {
    float radius;
    float halfLength;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float end = clamp(p.y, -halfLength, halfLength);
        float3 q = float3(p.x, p.y - end, p.z);
        float2 uv = float2(atan2(p.z, p.x) * radius, end + asin(clamp(q.y / max(length(q), 1e-6), -1.0, 1.0)) * radius);
        return R.leafUv(length(q) - radius, slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Along Y, with optionally rounded rims. UV: the side wraps around with u as arc length and v as the
// height; the caps are planar on X and Z. The side is the surface when it is the nearer of the two.
struct Cylinder {
    float radius;
    float halfHeight;
    float rounding;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float radial = length(p.xz);
        float2 d = float2(radial - radius + rounding, abs(p.y) - halfHeight + rounding);
        SurfaceUv uv = radial - radius > abs(p.y) - halfHeight
            ? SurfaceUv.wrapped(float2(atan2(p.z, p.x) * radius, p.y), float2(2.0 * 3.14159265 * radius, 0))
            : SurfaceUv.planar(p.xz);
        return R.leafUv(min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - rounding, slot, uv);
    }
}

// A ring in the XZ plane. UV: u goes around the ring and v around the tube, both as arc length, so
// both axes wrap.
struct Torus {
    float majorRadius;
    float minorRadius;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float ring = length(p.xz);
        float2 uv = float2(atan2(p.z, p.x) * majorRadius, atan2(p.y, ring - majorRadius) * minorRadius);
        float2 wrap = float2(2.0 * 3.14159265 * majorRadius, 2.0 * 3.14159265 * minorRadius);
        return R.leafUv(length(float2(ring - majorRadius, p.y)) - minorRadius, slot, SurfaceUv.wrapped(uv, wrap));
    }
}

// A capped cone along Y: bottomRadius at -halfHeight, topRadius at +halfHeight.
// UV: the side unrolls flat into a sector of a disc centred on the apex, so the texture is not
// stretched; the sector's seam is a cut, which is what unrolling a cone looks like. Cylinder-like cones
// (near-equal radii) wrap like a cylinder instead. The caps are planar on X and Z.
struct Cone {
    float halfHeight;
    float bottomRadius;
    float topRadius;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float2 q = float2(length(p.xz), p.y);
        float2 k1 = float2(topRadius, halfHeight);
        float2 k2 = float2(topRadius - bottomRadius, 2.0 * halfHeight);
        float2 ca = float2(q.x - min(q.x, q.y < 0.0 ? bottomRadius : topRadius), abs(q.y) - halfHeight);
        float2 cb = q - k1 + k2 * clamp(dot(k1 - q, k2) / dot(k2, k2), 0.0, 1.0);
        float s = (cb.x < 0.0 && ca.y < 0.0) ? -1.0 : 1.0;
        // The nearer of the cap's and the side's 2D distance in (radius, height). It is the length of the nearer
        // vector rather than the square root of its squared length, whose derivative is clamped near zero.
        float d = s * length(dot(ca, ca) < dot(cb, cb) ? ca : cb);

        float slope = (topRadius - bottomRadius) / (2.0 * halfHeight);
        float radiusAt = bottomRadius + slope * (p.y + halfHeight);
        SurfaceUv uv;
        if (q.x - radiusAt > abs(p.y) - halfHeight) {
            if (abs(slope) < 1e-4) {
                uv = SurfaceUv.wrapped(float2(atan2(p.z, p.x) * bottomRadius, p.y), float2(2.0 * 3.14159265 * bottomRadius, 0));
            } else {
                // The apex is where the radius reaches zero. A generator's length from it is its
                // rim's radius times sqrt(1 + 1 / slope^2), so the unrolled sector's angle per radian
                // of the cone is |slope| / sqrt(1 + slope^2).
                float apexY = -halfHeight - bottomRadius / slope;
                float k = abs(slope) / sqrt(1.0 + slope * slope);
                float angle = atan2(p.z, p.x);
                if (angle < 0.0) angle += 2.0 * 3.14159265;
                float dist = sqrt(q.x * q.x + (p.y - apexY) * (p.y - apexY));
                uv = SurfaceUv.planar(dist * float2(cos(angle * k), sin(angle * k)));
            }
        } else {
            uv = SurfaceUv.planar(p.xz);
        }
        return R.leafUv(d, slot, uv);
    }
}

// No exact distance exists. Outside: Inigo Quilez's approximation scaled down to stay a bound;
// inside: (k0 - 1) times the smallest radius, which is always a bound. UV: latitude and longitude of
// the ellipsoid, with u scaled by the equator's perimeter (Ramanujan's approximation) and v by the
// polar radius. Close to arc length, not exact.
struct Ellipsoid {
    float3 radii;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float k0 = length(p / radii);
        float k1 = length(p / (radii * radii));
        float smallest = min(radii.x, min(radii.y, radii.z));
        float d = k0 < 1.0 ? (k0 - 1.0) * smallest : k0 * (k0 - 1.0) / k1 * 0.8;

        float a = radii.x, bRadius = radii.z;
        float perimeter = 3.14159265 * (3.0 * (a + bRadius) - sqrt((3.0 * a + bRadius) * (a + 3.0 * bRadius)));
        float lon = atan2(p.z / bRadius, p.x / a);
        float lat = asin(clamp(p.y / max(radii.y, 1e-6), -1.0, 1.0));
        float2 uv = float2(lon * perimeter / (2.0 * 3.14159265), lat * radii.y);
        return R.leafUv(d, slot, SurfaceUv.wrapped(uv, float2(perimeter, 0)));
    }
}

// Infinite: dot(p, normal) = height, the half-space on the side the normal points away from. UV: the
// plane's own two axes, so a bounded piece of it maps flat.
struct Plane {
    float3 normal;
    float height;
    uint slot;

    [Differentiable]
    [NoDiffThis]
    R eval<R : ISdfValue>(float3 p) {
        float3 up = abs(normal.y) < 0.99 ? float3(0, 1, 0) : float3(1, 0, 0);
        float3 u = normalize(cross(up, normal));
        float3 v = cross(normal, u);
        return R.leafUv(dot(p, normal) - height, slot, SurfaceUv.planar(float2(dot(p, u), dot(p, v))));
    }
}

// --- Function forms -------------------------------------------------------------------------------------------
// What a shape file calls: the primitive at p, with the fields of its struct above in order (half sizes, radians),
// and the material slot it is painted with last.

[Differentiable]
public R sdfSphere<R : ISdfValue>(float3 p, float radius, uint slot) {
    Sphere n = { radius, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfBox<R : ISdfValue>(float3 p, float3 halfSize, float rounding, uint slot) {
    Box n = { halfSize, rounding, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfCapsule<R : ISdfValue>(float3 p, float radius, float halfLength, uint slot) {
    Capsule n = { radius, halfLength, slot };
    return n.eval<R>(p);
}

// The capsule around the segment from a to b.
[Differentiable]
public R sdfCapsule<R : ISdfValue>(float3 p, float3 a, float3 b, float radius, uint slot) {
    float3 ba = b - a;
    float3 pa = p - a;
    float h = clamp(dot(pa, ba) / max(dot(ba, ba), 1e-9), 0.0, 1.0);
    return R.leaf(length(pa - ba * h) - radius, slot);
}

[Differentiable]
public R sdfCylinder<R : ISdfValue>(float3 p, float radius, float halfHeight, float rounding, uint slot) {
    Cylinder n = { radius, halfHeight, rounding, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfTorus<R : ISdfValue>(float3 p, float majorRadius, float minorRadius, uint slot) {
    Torus n = { majorRadius, minorRadius, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfCone<R : ISdfValue>(float3 p, float halfHeight, float bottomRadius, float topRadius, uint slot) {
    Cone n = { halfHeight, bottomRadius, topRadius, slot };
    return n.eval<R>(p);
}

[Differentiable]
public R sdfEllipsoid<R : ISdfValue>(float3 p, float3 radii, uint slot) {
    Ellipsoid n = { radii, slot };
    return n.eval<R>(p);
}

// normal has unit length.
[Differentiable]
public R sdfPlane<R : ISdfValue>(float3 p, float3 normal, float height, uint slot) {
    Plane n = { normal, height, slot };
    return n.eval<R>(p);
}
