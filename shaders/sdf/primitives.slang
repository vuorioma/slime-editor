// Primitives: leaves of a shape, each in its own local space, centered on the origin, and
// painted with one material slot. Each one also gives its surface a UV in its own frame, in meters
// (SurfaceUv in core.slang), and the gradient of its distance (the derivatives with respect to the point,
// which is the surface normal where the distance is smooth). Mirrors SdfNodes in src/core/Sdf.h, and the
// gradients mirror src/core/Sdf.cpp.

import sdf.core;

// UV: latitude and longitude, in meters along the surface, so the equator's arc length wraps around.
// The poles pinch the texture.
public struct Sphere : ISdf {
    public float radius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float r = length(p);
        float2 uv = float2(atan2(p.z, p.x) * radius, asin(clamp(p.y / max(r, 1e-6), -1.0, 1.0)) * radius);
        // The gradient is the radial direction.
        return R.leafGrad(r - radius, unitOr(p, float3(0, 1, 0)), slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Edges rounded by rounding, inside the size. UV: each face is planar, on the two axes it spans. The
// face is the one the point is furthest out on, relative to the half size.
public struct Box : ISdf {
    public float3 halfSize;
    public float rounding;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float3 face = abs(p) / max(halfSize, 1e-6);
        float2 uv = face.x >= max(face.y, face.z) ? p.zy : (face.y >= face.z ? p.xz : p.xy);
        // Outside, the gradient points from the box's core to p; inside, along the face the point is nearest. Either way
        // it is turned by the sign of p, since the box is symmetric in each axis.
        float3 q = abs(p) - (halfSize - rounding);
        float3 outside = max(q, 0.0);
        float l = length(outside);
        float3 direction;
        if (l > 0.0) {
            direction = outside / l;
        } else {
            float m = max(q.x, max(q.y, q.z));
            direction = float3(q.x == m ? 1.0 : 0.0, q.y == m ? 1.0 : 0.0, q.z == m ? 1.0 : 0.0);
        }
        float3 turn = float3(signOf(p.x), signOf(p.y), signOf(p.z));
        float d = l + min(max(q.x, max(q.y, q.z)), 0.0) - rounding;
        return R.leafGrad(d, direction * turn, slot, SurfaceUv.planar(uv));
    }
}

// Along Y: the segment from -halfLength to +halfLength, swept by a sphere. UV: the body wraps with u
// as arc length and v as the height, and the caps continue v as latitude, so the seams meet.
public struct Capsule : ISdf {
    public float radius;
    public float halfLength;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float end = clamp(p.y, -halfLength, halfLength);
        float3 q = float3(p.x, p.y - end, p.z);
        float2 uv = float2(atan2(p.z, p.x) * radius, end + asin(clamp(q.y / max(length(q), 1e-6), -1.0, 1.0)) * radius);
        p.y -= end;
        return R.leafGrad(length(p) - radius, unitOr(p, float3(0, 1, 0)), slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Along Y, with optionally rounded rims. UV: the side wraps around with u as arc length and v as the
// height; the caps are planar on X and Z. The side is the surface when it is the nearer of the two.
public struct Cylinder : ISdf {
    public float radius;
    public float halfHeight;
    public float rounding;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float radial = length(p.xz);
        float2 d = float2(radial - radius + rounding, abs(p.y) - halfHeight + rounding);
        SurfaceUv uv = radial - radius > abs(p.y) - halfHeight
            ? SurfaceUv.wrapped(float2(atan2(p.z, p.x) * radius, p.y), float2(2.0 * 3.14159265 * radius, 0))
            : SurfaceUv.planar(p.xz);
        // The gradients of the two faces: radially out, and along the axis.
        float3 radialDirection = radial > 0.0 ? float3(p.x / radial, 0, p.z / radial) : float3(1, 0, 0);
        float3 axisDirection = float3(0, signOf(p.y), 0);
        float3 g;
        if (max(d.x, d.y) <= 0.0) {
            g = d.x > d.y ? radialDirection : axisDirection;
        } else {
            float2 h = max(d, 0.0);
            g = (radialDirection * h.x + axisDirection * h.y) / length(h);
        }
        return R.leafGrad(min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - rounding, g, slot, uv);
    }
}

// A ring in the XZ plane. UV: u goes around the ring and v around the tube, both as arc length, so
// both axes wrap.
public struct Torus : ISdf {
    public float majorRadius;
    public float minorRadius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float ring = length(p.xz);
        float2 uv = float2(atan2(p.z, p.x) * majorRadius, atan2(p.y, ring - majorRadius) * minorRadius);
        float2 wrap = float2(2.0 * 3.14159265 * majorRadius, 2.0 * 3.14159265 * minorRadius);
        // The gradient is the unit vector from the core circle to p, which is ((ring - R) x, ring y, (ring - R) z) / ring
        // in these coordinates, up to the length that normalizing takes out.
        float3 g = ring > 0.0 ? float3((ring - majorRadius) * p.x / ring, p.y, (ring - majorRadius) * p.z / ring) : float3(0, 1, 0);
        return R.leafGrad(length(float2(ring - majorRadius, p.y)) - minorRadius, unitOr(g, float3(0, 1, 0)), slot,
                          SurfaceUv.wrapped(uv, wrap));
    }
}

// A capped cone along Y: bottomRadius at -halfHeight, topRadius at +halfHeight.
// UV: the side unrolls flat into a sector of a disc centred on the apex, so the texture is not
// stretched; the sector's seam is a cut, which is what unrolling a cone looks like. Cylinder-like cones
// (near-equal radii) wrap like a cylinder instead. The caps are planar on X and Z.
public struct Cone : ISdf {
    public float halfHeight;
    public float bottomRadius;
    public float topRadius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 q = float2(length(p.xz), p.y);
        float2 k1 = float2(topRadius, halfHeight);
        float2 k2 = float2(topRadius - bottomRadius, 2.0 * halfHeight);
        float2 ca = float2(q.x - min(q.x, q.y < 0.0 ? bottomRadius : topRadius), abs(q.y) - halfHeight);
        float2 cb = q - k1 + k2 * clamp(dot(k1 - q, k2) / dot(k2, k2), 0.0, 1.0);
        float s = (cb.x < 0.0 && ca.y < 0.0) ? -1.0 : 1.0;

        // The nearer of the cap's and the side's distance, each a 2D distance in (radius, height). The gradient of a
        // 2D distance |c| is c / |c|, and the radius is turned into X and Z by the radial direction.
        float radial = q.x;
        float3 radialDirection = radial > 0.0 ? float3(p.x / radial, 0, p.z / radial) : float3(1, 0, 0);
        float la = dot(ca, ca), lb = dot(cb, cb);
        float3 capGradient = radialDirection * ca.x + float3(0, ca.y * signOf(p.y), 0);
        float3 sideGradient = radialDirection * cb.x + float3(0, cb.y, 0);
        float3 g = (la < lb ? unitOr(capGradient, float3(0, 1, 0)) : unitOr(sideGradient, float3(0, 1, 0))) * s;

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
        return R.leafGrad(s * sqrt(min(la, lb)), g, slot, uv);
    }
}

// No exact distance exists. Outside: Inigo Quilez's approximation scaled down to stay a bound;
// inside: (k0 - 1) times the smallest radius, which is always a bound. UV: latitude and longitude of
// the ellipsoid, with u scaled by the equator's perimeter (Ramanujan's approximation) and v by the
// polar radius. Close to arc length, not exact.
public struct Ellipsoid : ISdf {
    public float3 radii;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        // With b = p / r^2, k0 = |p / r| has gradient b / k0, and k1 = |b| has gradient (b / r^2) / k1.
        float k0 = length(p / radii);
        float3 b = p / (radii * radii);
        float k1 = length(b);
        float smallest = min(radii.x, min(radii.y, radii.z));
        float d;
        float3 g;
        if (k0 < 1.0) {
            d = (k0 - 1.0) * smallest;
            g = k0 > 0.0 ? b * (smallest / k0) : float3(0, 1, 0);
        } else {
            // The distance k0 (k0 - 1) / k1 scaled by 0.8, by the quotient rule.
            d = k0 * (k0 - 1.0) / k1 * 0.8;
            float3 c = b / (radii * radii);
            g = b * (0.8 * (2.0 * k0 - 1.0) / (k0 * k1)) - c * (0.8 * k0 * (k0 - 1.0) / (k1 * k1 * k1));
        }

        float a = radii.x, bRadius = radii.z;
        float perimeter = 3.14159265 * (3.0 * (a + bRadius) - sqrt((3.0 * a + bRadius) * (a + 3.0 * bRadius)));
        float lon = atan2(p.z / bRadius, p.x / a);
        float lat = asin(clamp(p.y / max(radii.y, 1e-6), -1.0, 1.0));
        float2 uv = float2(lon * perimeter / (2.0 * 3.14159265), lat * radii.y);
        return R.leafGrad(d, g, slot, SurfaceUv.wrapped(uv, float2(perimeter, 0)));
    }
}

// Infinite: dot(p, normal) = height, the half-space on the side the normal points away from. UV: the
// plane's own two axes, so a bounded piece of it maps flat.
public struct Plane : ISdf {
    public float3 normal;
    public float height;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float3 up = abs(normal.y) < 0.99 ? float3(0, 1, 0) : float3(1, 0, 0);
        float3 u = normalize(cross(up, normal));
        float3 v = cross(normal, u);
        return R.leafGrad(dot(p, normal) - height, normal, slot, SurfaceUv.planar(float2(dot(p, u), dot(p, v))));
    }
}

// --- Function forms -------------------------------------------------------------------------------------------
// What a shape file calls: the primitive at p, with the fields of its struct above in order (half sizes, radians),
// and the material slot it is painted with last.

public R sdfSphere<R : ISdfValue>(float3 p, float radius, uint slot) {
    Sphere n = { radius, slot };
    return n.eval<R>(p);
}

public R sdfBox<R : ISdfValue>(float3 p, float3 halfSize, float rounding, uint slot) {
    Box n = { halfSize, rounding, slot };
    return n.eval<R>(p);
}

public R sdfCapsule<R : ISdfValue>(float3 p, float radius, float halfLength, uint slot) {
    Capsule n = { radius, halfLength, slot };
    return n.eval<R>(p);
}

// The capsule around the segment from a to b.
public R sdfCapsule<R : ISdfValue>(float3 p, float3 a, float3 b, float radius, uint slot) {
    float3 ba = b - a;
    float3 pa = p - a;
    float h = clamp(dot(pa, ba) / max(dot(ba, ba), 1e-9), 0.0, 1.0);
    float3 v = pa - ba * h;
    return R.leafGrad(length(v) - radius, unitOr(v, float3(0, 1, 0)), slot, SurfaceUv.none());
}

public R sdfCylinder<R : ISdfValue>(float3 p, float radius, float halfHeight, float rounding, uint slot) {
    Cylinder n = { radius, halfHeight, rounding, slot };
    return n.eval<R>(p);
}

public R sdfTorus<R : ISdfValue>(float3 p, float majorRadius, float minorRadius, uint slot) {
    Torus n = { majorRadius, minorRadius, slot };
    return n.eval<R>(p);
}

public R sdfCone<R : ISdfValue>(float3 p, float halfHeight, float bottomRadius, float topRadius, uint slot) {
    Cone n = { halfHeight, bottomRadius, topRadius, slot };
    return n.eval<R>(p);
}

public R sdfEllipsoid<R : ISdfValue>(float3 p, float3 radii, uint slot) {
    Ellipsoid n = { radii, slot };
    return n.eval<R>(p);
}

// normal has unit length.
public R sdfPlane<R : ISdfValue>(float3 p, float3 normal, float height, uint slot) {
    Plane n = { normal, height, slot };
    return n.eval<R>(p);
}
