// Primitives: the leaves of a shape, and shapes of their own, for an Object that is just a box or a sphere with no
// file of its own (Primitives:: in src/core/Primitives.h names them). Each is centered on its origin; as a shape it
// is painted with slot 0, and eval with a slot paints it with that one. Params are full sizes, as in C++. Each also
// gives its surface a UV in its own frame, in meters (SurfaceUv in core.slang). Their gradients are Slang's automatic
// differentiation of the distance. A shape file usually calls them through the function forms at the end (sdfSphere<R>
// and so on).

import sdf.core;

// UV: latitude and longitude, in meters along the surface, so the equator's arc length wraps around.
// The poles pinch the texture.
public struct Sphere : IShape {
    public struct Params {
        public float radius;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float radius = prm.radius;
        float r = length(p);
        float2 uv = float2(atan2(p.z, p.x) * radius, asin(clamp(p.y / max(r, 1e-6), -1.0, 1.0)) * radius);
        return R.leafUv(r - radius, slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Edges rounded by rounding, inside the size. UV: each face is planar, on the two axes it spans. The
// face is the one the point is furthest out on, relative to the half size.
public struct Box : IShape {
    public struct Params {
        public float3 size;
        public float rounding;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.size * 0.5); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float3 halfSize = prm.size * 0.5;
        float3 face = abs(p) / max(halfSize, 1e-6);
        float2 uv = face.x >= max(face.y, face.z) ? p.zy : (face.y >= face.z ? p.xz : p.xy);
        float3 q = abs(p) - (halfSize - prm.rounding);
        float d = length(max(q, 0.0)) + min(max(q.x, max(q.y, q.z)), 0.0) - prm.rounding;
        return R.leafUv(d, slot, SurfaceUv.planar(uv));
    }
}

// Along Y: height is the total height, caps included. UV: the body wraps with u as arc length and v as the height,
// and the caps continue v as latitude, so the seams meet.
public struct Capsule : IShape {
    public struct Params {
        public float radius;
        public float height;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, max(prm.height * 0.5, prm.radius), prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float radius = prm.radius;
        float halfLength = max(prm.height * 0.5 - radius, 0.0);
        float end = clamp(p.y, -halfLength, halfLength);
        float3 q = float3(p.x, p.y - end, p.z);
        float2 uv = float2(atan2(p.z, p.x) * radius, end + asin(clamp(q.y / max(length(q), 1e-6), -1.0, 1.0)) * radius);
        return R.leafUv(length(q) - radius, slot, SurfaceUv.wrapped(uv, float2(2.0 * 3.14159265 * radius, 0)));
    }
}

// Along Y, its rims rounded by rounding. UV: the side wraps around with u as arc length and v as the
// height; the caps are planar on X and Z. The side is the surface when it is the nearer of the two.
public struct Cylinder : IShape {
    public struct Params {
        public float radius;
        public float height;
        public float rounding;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, prm.height * 0.5, prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float radius = prm.radius;
        float halfHeight = prm.height * 0.5;
        float radial = length(p.xz);
        float2 d = float2(radial - radius + prm.rounding, abs(p.y) - halfHeight + prm.rounding);
        SurfaceUv uv = radial - radius > abs(p.y) - halfHeight
            ? SurfaceUv.wrapped(float2(atan2(p.z, p.x) * radius, p.y), float2(2.0 * 3.14159265 * radius, 0))
            : SurfaceUv.planar(p.xz);
        return R.leafUv(min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - prm.rounding, slot, uv);
    }
}

// A ring in the XZ plane. UV: u goes around the ring and v around the tube, both as arc length, so
// both axes wrap.
public struct Torus : IShape {
    public struct Params {
        public float majorRadius;
        public float minorRadius;
    }
    public static Aabb bounds(Params prm) {
        float r = prm.majorRadius + prm.minorRadius;
        return Aabb.centered(float3(0.0), float3(r, prm.minorRadius, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float majorRadius = prm.majorRadius, minorRadius = prm.minorRadius;
        float ring = length(p.xz);
        float2 uv = float2(atan2(p.z, p.x) * majorRadius, atan2(p.y, ring - majorRadius) * minorRadius);
        float2 wrap = float2(2.0 * 3.14159265 * majorRadius, 2.0 * 3.14159265 * minorRadius);
        return R.leafUv(length(float2(ring - majorRadius, p.y)) - minorRadius, slot, SurfaceUv.wrapped(uv, wrap));
    }
}

// A capped cone along Y: bottomRadius at the bottom, topRadius at the top.
// UV: the side unrolls flat into a sector of a disc centred on the apex, so the texture is not
// stretched; the sector's seam is a cut, which is what unrolling a cone looks like. Cylinder-like cones
// (near-equal radii) wrap like a cylinder instead. The caps are planar on X and Z.
public struct Cone : IShape {
    public struct Params {
        public float height;
        public float bottomRadius;
        public float topRadius;
    }
    public static Aabb bounds(Params prm) {
        float r = max(prm.bottomRadius, prm.topRadius);
        return Aabb.centered(float3(0.0), float3(r, prm.height * 0.5, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float halfHeight = prm.height * 0.5;
        float bottomRadius = prm.bottomRadius, topRadius = prm.topRadius;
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
public struct Ellipsoid : IShape {
    public struct Params {
        public float3 radii;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.radii); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float3 radii = prm.radii;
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

// A part of a torus in the XZ plane: the ring opened to aperture degrees around +Z. Inigo Quilez's capped torus.
// UV: as Torus.
public struct CappedTorus : IShape {
    public struct Params {
        public float majorRadius;
        public float minorRadius;
        public float aperture;  // degrees
    }
    public static Aabb bounds(Params prm) {
        float r = prm.majorRadius + prm.minorRadius;
        return Aabb.centered(float3(0.0), float3(r, prm.minorRadius, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float majorRadius = prm.majorRadius, minorRadius = prm.minorRadius;
        float half = radians(prm.aperture) * 0.5;
        float2 sc = float2(sin(half), cos(half));
        float2 q = float2(abs(p.x), p.z);
        // Beyond the aperture the nearest point of the ring's center line is its end; within it, the circle.
        float k = sc.y * q.x > sc.x * q.y ? dot(q, sc) : length(q);
        float d = sqrt(max(dot(p, p) + majorRadius * majorRadius - 2.0 * majorRadius * k, 0.0)) - minorRadius;
        float ring = length(p.xz);
        float2 uv = float2(atan2(p.x, p.z) * majorRadius, atan2(p.y, ring - majorRadius) * minorRadius);
        return R.leafUv(d, slot, SurfaceUv.wrapped(uv, float2(0, 2.0 * 3.14159265 * minorRadius)));
    }
}

// The edges of a box: bars edge thick along the twelve edges of a box of the given size. UV: as Box.
public struct BoxFrame : IShape {
    public struct Params {
        public float3 size;
        public float edge;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.size * 0.5); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float3 halfSize = prm.size * 0.5;
        float e = prm.edge * 0.5;
        float3 b = abs(p) - (halfSize - e);
        float3 q = abs(b + e) - e;
        // Each bar is a box: full length on one axis, edge thick on the other two.
        float dx = length(max(float3(b.x, q.y, q.z), 0.0)) + min(max(b.x, max(q.y, q.z)), 0.0);
        float dy = length(max(float3(q.x, b.y, q.z), 0.0)) + min(max(q.x, max(b.y, q.z)), 0.0);
        float dz = length(max(float3(q.x, q.y, b.z), 0.0)) + min(max(q.x, max(q.y, b.z)), 0.0);
        float3 face = abs(p) / max(halfSize, 1e-6);
        float2 uv = face.x >= max(face.y, face.z) ? p.zy : (face.y >= face.z ? p.xz : p.xy);
        return R.leafUv(min(dx, min(dy, dz)), slot, SurfaceUv.planar(uv));
    }
}

// A hexagonal prism along Y, radius from its axis to the middle of a side, with corners on X. UV: the sides wrap
// around with u as arc length and v as the height; the caps are planar on X and Z.
public struct HexPrism : IShape {
    public struct Params {
        public float radius;
        public float height;
    }
    public static Aabb bounds(Params prm) {
        float corner = prm.radius * 1.15470054;
        return Aabb.centered(float3(0.0), float3(corner, prm.height * 0.5, prm.radius));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float radius = prm.radius;
        float halfHeight = prm.height * 0.5;
        const float3 k = float3(-0.8660254, 0.5, 0.57735027);
        // Fold the cross section into the sector of one side, the one at z = radius.
        float2 q = abs(p.xz);
        q -= 2.0 * min(dot(k.xy, q), 0.0) * k.xy;
        float side = length(q - float2(clamp(q.x, -k.z * radius, k.z * radius), radius)) * signOf(q.y - radius);
        float2 d = float2(side, abs(p.y) - halfHeight);
        float perimeter = 6.92820323 * radius;
        SurfaceUv uv = side > abs(p.y) - halfHeight
            ? SurfaceUv.wrapped(float2(atan2(p.z, p.x) * perimeter / (2.0 * 3.14159265), p.y), float2(perimeter, 0))
            : SurfaceUv.planar(p.xz);
        return R.leafUv(min(max(d.x, d.y), 0.0) + length(max(d, 0.0)), slot, uv);
    }
}

// A cone along Y with round ends: a sphere of bottomRadius and one of topRadius, height apart, and the cone that
// joins them. UV: wraps around with u as arc length on the larger sphere and v as the height.
public struct RoundCone : IShape {
    public struct Params {
        public float bottomRadius;
        public float topRadius;
        public float height;  // between the spheres' centers
    }
    public static Aabb bounds(Params prm) {
        float r = max(prm.bottomRadius, prm.topRadius);
        return Aabb(float3(-r, -prm.height * 0.5 - prm.bottomRadius, -r), float3(r, prm.height * 0.5 + prm.topRadius, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float r = max(prm.bottomRadius, prm.topRadius);
        float2 q = float2(length(p.xz), p.y + prm.height * 0.5);
        float d = sdRoundCone(q, prm.bottomRadius, prm.topRadius, prm.height);
        SurfaceUv uv = SurfaceUv.wrapped(float2(atan2(p.z, p.x) * r, p.y), float2(2.0 * 3.14159265 * r, 0));
        return R.leafUv(d, slot, uv);
    }
}

// A regular octahedron, radius from its center to each corner, the corners on the axes. Inigo Quilez's exact one.
// UV: planar on the two axes of the side the point is furthest out on.
public struct Octahedron : IShape {
    public struct Params {
        public float radius;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float s = prm.radius;
        float3 a = abs(p);
        float m = a.x + a.y + a.z - s;
        float2 uv = a.x >= max(a.y, a.z) ? p.zy : (a.y >= a.z ? p.xz : p.xy);
        // Where the nearest point is on a face, the distance is to its plane; otherwise to an edge, found in the
        // coordinates turned so the edge is the one in the y-z plane.
        float3 q;
        if (3.0 * a.x < m) q = a.xyz;
        else if (3.0 * a.y < m) q = a.yzx;
        else if (3.0 * a.z < m) q = a.zxy;
        else return R.leafUv(m * 0.57735027, slot, SurfaceUv.planar(uv));
        float k = clamp(0.5 * (q.z - q.y + s), 0.0, s);
        return R.leafUv(length(float3(q.x, q.y - s + k, q.z - k)), slot, SurfaceUv.planar(uv));
    }
}

// A square pyramid along Y: a base size wide at the bottom, its apex height above it. Inigo Quilez's exact one,
// for a base 1 wide, scaled. UV: planar on the two axes the point is furthest out on, relative to the half size.
public struct Pyramid : IShape {
    public struct Params {
        public float base;
        public float height;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.base * 0.5, prm.height * 0.5, prm.base * 0.5)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float scale = prm.base;
        float h = prm.height / scale;
        float3 u = (p + float3(0, prm.height * 0.5, 0)) / scale;
        float m2 = h * h + 0.25;
        // Fold onto one side face, with x >= z >= 0.
        float2 xz = abs(u.xz);
        xz = xz.y > xz.x ? xz.yx : xz;
        xz -= 0.5;
        float3 q = float3(xz.y, h * u.y - 0.5 * xz.x, h * xz.x + 0.5 * u.y);
        float s = max(-q.x, 0.0);
        float t = clamp((q.y - 0.5 * xz.y) / (m2 + 0.25), 0.0, 1.0);
        float a = m2 * (q.x + s) * (q.x + s) + q.y * q.y;
        float b = m2 * (q.x + 0.5 * t) * (q.x + 0.5 * t) + (q.y - m2 * t) * (q.y - m2 * t);
        float d2 = min(q.y, -q.x * m2 - q.y * 0.5) > 0.0 ? 0.0 : min(a, b);
        float d = sqrt((d2 + q.z * q.z) / m2) * signOf(max(q.z, -u.y)) * scale;
        // Below the base its nearest point is on the base, which the side faces above do not measure to.
        if (u.y < 0.0) d = length(float3(max(abs(u.x) - 0.5, 0.0), u.y, max(abs(u.z) - 0.5, 0.0))) * scale;

        float3 halfSize = float3(prm.base * 0.5, prm.height * 0.5, prm.base * 0.5);
        float3 face = abs(p) / max(halfSize, 1e-6);
        float2 uv = face.x >= max(face.y, face.z) ? p.zy : (face.y >= face.z ? p.xz : p.xy);
        return R.leafUv(d, slot, SurfaceUv.planar(uv));
    }
}

// A chain link standing in the XY plane: a ring of radius (to the middle of its bar) pulled apart along Y by length,
// the bar thickness thick. Inigo Quilez's. UV: planar on XY.
public struct Link : IShape {
    public struct Params {
        public float radius;
        public float length;
        public float thickness;
    }
    public static Aabb bounds(Params prm) {
        float t = prm.thickness * 0.5;
        return Aabb.centered(float3(0.0), float3(prm.radius + t, prm.length * 0.5 + prm.radius + t, t));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float3 q = float3(p.x, max(abs(p.y) - prm.length * 0.5, 0.0), p.z);
        float d = length(float2(length(q.xy) - prm.radius, q.z)) - prm.thickness * 0.5;
        return R.leafUv(d, slot, SurfaceUv.planar(p.xy));
    }
}

// A bowl: a spherical shell of radius (to the middle of its wall) cut level at height cut above its center, the part
// below the cut kept, its wall thickness thick. Inigo Quilez's cut hollow sphere. UV: planar on XZ, seen from above.
public struct Bowl : IShape {
    public struct Params {
        public float radius;
        public float cut;
        public float thickness;
    }
    public static Aabb bounds(Params prm) {
        float r = prm.radius + prm.thickness * 0.5;
        return Aabb(float3(-r), float3(r, min(prm.cut + prm.thickness * 0.5, r), r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float h = clamp(prm.cut, -prm.radius, prm.radius);
        float w = sqrt(max(prm.radius * prm.radius - h * h, 0.0));
        float2 q = float2(length(p.xz), p.y);
        // Above the cone through the rim the nearest point is on the rim; below it, on the sphere.
        float d = (h * q.x < w * q.y ? length(q - float2(w, h)) : abs(length(q) - prm.radius)) - prm.thickness * 0.5;
        return R.leafUv(d, slot, SurfaceUv.planar(p.xz));
    }
}

// A coil spring along Y: a bar thickness thick wound at radius (to the middle of the bar) from the axis, rising pitch
// per turn, cut flat height tall. The distance is measured in the plane through the axis, the bar's cross section
// there stretched by the winding's slope; close to exact while the pitch is small next to the radius. UV: u around the
// axis as arc length, v the height.
public struct Helix : IShape {
    public struct Params {
        public float radius;
        public float pitch;
        public float height;
        public float thickness;
    }
    public static Aabb bounds(Params prm) {
        float r = prm.radius + prm.thickness * 0.5;
        return Aabb.centered(float3(0.0), float3(r, prm.height * 0.5, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return eval<R>(p, prm, 0); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm, uint slot) {
        float around = atan2(p.z, p.x);
        float circumference = 2.0 * 3.14159265 * prm.radius;
        // How far the point is along Y from the nearest turn of the bar at its angle.
        float dy = p.y - prm.pitch * around / (2.0 * 3.14159265);
        dy -= prm.pitch * floor(dy / prm.pitch + 0.5);
        float slope = circumference / sqrt(circumference * circumference + prm.pitch * prm.pitch);
        float d = length(float2(length(p.xz) - prm.radius, dy * slope)) - prm.thickness * 0.5;
        d = max(d, abs(p.y) - prm.height * 0.5);
        return R.leafUv(d, slot, SurfaceUv.wrapped(float2(around * prm.radius, p.y), float2(circumference, 0)));
    }
}

// The point in the frame of the segment from a to b: Y along it, the origin at its middle. For the primitives
// along Y placed between two points.
[Differentiable]
float3 alongSegment(float3 p, no_diff float3 a, no_diff float3 b) {
    float3 w = normalize(b - a);
    float3 helper = abs(w.y) < 0.99 ? float3(0, 1, 0) : float3(1, 0, 0);
    float3 u = normalize(cross(helper, w));
    float3 v = cross(u, w);
    float3 d = p - (a + b) * 0.5;
    return float3(dot(d, u), dot(d, w), dot(d, v));
}

// --- Function forms -------------------------------------------------------------------------------------------
// What a shape file calls: the primitive at p, in half sizes (radians for angles), and the material slot it is
// painted with last.

[Differentiable]
public R sdfSphere<R : ISdfValue>(float3 p, float radius, uint slot) {
    return Sphere.eval<R>(p, { radius }, slot);
}

[Differentiable]
public R sdfBox<R : ISdfValue>(float3 p, float3 halfSize, float rounding, uint slot) {
    return Box.eval<R>(p, { halfSize * 2.0, rounding }, slot);
}

// The box, its edges bevelled flat at 45 degrees, cut back chamfer along each face: the box and the three edges'
// planes. A bound, exact but near the corners.
[Differentiable]
public R sdfChamferBox<R : ISdfValue>(float3 p, float3 halfSize, float chamfer, uint slot) {
    R r = Box.eval<R>(p, { halfSize * 2.0, 0.0 }, slot);
    float3 q = abs(p) - halfSize + chamfer;
    float planes = max(q.x + q.y, max(q.y + q.z, q.z + q.x)) * 0.70710678 - chamfer * 0.70710678;
    return r.withDistance(max(r.distance(), planes));
}

// Along Y: the segment from -halfLength to +halfLength, swept by a sphere.
[Differentiable]
public R sdfCapsule<R : ISdfValue>(float3 p, float radius, float halfLength, uint slot) {
    return Capsule.eval<R>(p, { radius, (halfLength + radius) * 2.0 }, slot);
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
    return Cylinder.eval<R>(p, { radius, halfHeight * 2.0, rounding }, slot);
}

// The cylinder, its rims bevelled flat at 45 degrees, cut back chamfer along the side and the cap. Exact.
[Differentiable]
public R sdfChamferCylinder<R : ISdfValue>(float3 p, float radius, float halfHeight, float chamfer, uint slot) {
    R r = Cylinder.eval<R>(p, { radius, halfHeight * 2.0, 0.0 }, slot);
    return r.withDistance(sdChamferedCorner(float2(length(p.xz) - radius, abs(p.y) - halfHeight), chamfer));
}

[Differentiable]
public R sdfTorus<R : ISdfValue>(float3 p, float majorRadius, float minorRadius, uint slot) {
    return Torus.eval<R>(p, { majorRadius, minorRadius }, slot);
}

[Differentiable]
public R sdfCone<R : ISdfValue>(float3 p, float halfHeight, float bottomRadius, float topRadius, uint slot) {
    return Cone.eval<R>(p, { halfHeight * 2.0, bottomRadius, topRadius }, slot);
}

[Differentiable]
public R sdfEllipsoid<R : ISdfValue>(float3 p, float3 radii, uint slot) {
    return Ellipsoid.eval<R>(p, { radii }, slot);
}

// A superellipsoid halfSize * 2 across: |x / a|^n + |y / b|^n + |z / c|^n = 1. n = 2 is the ellipsoid, 4 a soap
// bar or a cushion, and higher a box with ever softer edges. Like the squircle, the implicit value over its gradient:
// exact for a sphere, close near the surface, scaled by the largest coordinate so a high n does not overflow. UV: as
// the box's, the face's own two axes.
[Differentiable]
public R sdfSuperellipsoid<R : ISdfValue>(float3 p, float3 halfSize, float n, uint slot) {
    float3 q = abs(p) / halfSize + 1e-6;
    float m = max(q.x, max(q.y, q.z));
    float3 t = q / m;
    float s = m * pow(pow(t.x, n) + pow(t.y, n) + pow(t.z, n), 1.0 / n);
    float3 gradient = pow(q / s, float3(n - 1.0)) / halfSize;
    float d = (s - 1.0) / length(gradient);
    float2 uv = q.x >= max(q.y, q.z) ? p.zy : (q.y >= q.z ? p.xz : p.xy);
    return R.leafUv(d, slot, SurfaceUv.planar(uv));
}

// The cylinder whose axis runs from a to b, rims rounded by rounding.
[Differentiable]
public R sdfCylinder<R : ISdfValue>(float3 p, float3 a, float3 b, float radius, float rounding, uint slot) {
    return Cylinder.eval<R>(alongSegment(p, a, b), { radius, distance(a, b), rounding }, slot);
}

// The cylinder from a to b, its rims bevelled by chamfer.
[Differentiable]
public R sdfChamferCylinder<R : ISdfValue>(float3 p, float3 a, float3 b, float radius, float chamfer, uint slot) {
    return sdfChamferCylinder<R>(alongSegment(p, a, b), radius, distance(a, b) * 0.5, chamfer, slot);
}

// The capped cone from a (bottomRadius) to b (topRadius).
[Differentiable]
public R sdfCone<R : ISdfValue>(float3 p, float3 a, float3 b, float bottomRadius, float topRadius, uint slot) {
    return Cone.eval<R>(alongSegment(p, a, b), { distance(a, b), bottomRadius, topRadius }, slot);
}

// halfAperture in degrees: the ring is open to 2 * halfAperture around +Z.
[Differentiable]
public R sdfCappedTorus<R : ISdfValue>(float3 p, float majorRadius, float minorRadius, float halfAperture, uint slot) {
    return CappedTorus.eval<R>(p, { majorRadius, minorRadius, halfAperture * 2.0 }, slot);
}

// edge is the bars' half thickness.
[Differentiable]
public R sdfBoxFrame<R : ISdfValue>(float3 p, float3 halfSize, float edge, uint slot) {
    return BoxFrame.eval<R>(p, { halfSize * 2.0, edge * 2.0 }, slot);
}

[Differentiable]
public R sdfHexPrism<R : ISdfValue>(float3 p, float radius, float halfHeight, uint slot) {
    return HexPrism.eval<R>(p, { radius, halfHeight * 2.0 }, slot);
}

// halfHeight is half the distance between the spheres' centers.
[Differentiable]
public R sdfRoundCone<R : ISdfValue>(float3 p, float bottomRadius, float topRadius, float halfHeight, uint slot) {
    return RoundCone.eval<R>(p, { bottomRadius, topRadius, halfHeight * 2.0 }, slot);
}

// The round cone from a sphere at a (bottomRadius) to one at b (topRadius).
[Differentiable]
public R sdfRoundCone<R : ISdfValue>(float3 p, float3 a, float3 b, float bottomRadius, float topRadius, uint slot) {
    return RoundCone.eval<R>(alongSegment(p, a, b), { bottomRadius, topRadius, distance(a, b) }, slot);
}

[Differentiable]
public R sdfOctahedron<R : ISdfValue>(float3 p, float radius, uint slot) {
    return Octahedron.eval<R>(p, { radius }, slot);
}

// halfBase is half the base's width.
[Differentiable]
public R sdfPyramid<R : ISdfValue>(float3 p, float halfBase, float halfHeight, uint slot) {
    return Pyramid.eval<R>(p, { halfBase * 2.0, halfHeight * 2.0 }, slot);
}

// halfLength is half the straight part's length; halfThickness half the bar's.
[Differentiable]
public R sdfLink<R : ISdfValue>(float3 p, float radius, float halfLength, float halfThickness, uint slot) {
    return Link.eval<R>(p, { radius, halfLength * 2.0, halfThickness * 2.0 }, slot);
}

// A box from a to b, halfSection.x across and halfSection.y the other way, at a right angle to the segment: across
// lies level (unless the segment is upright, when across is along X), the other way in the plane of the segment and
// the vertical. Its edges rounded by rounding.
[Differentiable]
public R sdfBeam<R : ISdfValue>(float3 p, float3 a, float3 b, float2 halfSection, float rounding, uint slot) {
    return Box.eval<R>(alongSegment(p, a, b), { float3(halfSection.x, distance(a, b) * 0.5, halfSection.y) * 2.0, rounding }, slot);
}

// The beam, its edges bevelled by chamfer, as sdfChamferBox's.
[Differentiable]
public R sdfChamferBeam<R : ISdfValue>(float3 p, float3 a, float3 b, float2 halfSection, float chamfer, uint slot) {
    return sdfChamferBox<R>(alongSegment(p, a, b), float3(halfSection.x, distance(a, b) * 0.5, halfSection.y), chamfer, slot);
}

// A pipe along Y, open at both ends: a wall halfThickness * 2 thick round the circle of radius (to the wall's middle),
// halfHeight * 2 tall. The wall's cross section is a rectangle, so its distance is exact. UV: u around the axis as
// arc length, v the height.
[Differentiable]
public R sdfTube<R : ISdfValue>(float3 p, float radius, float halfThickness, float halfHeight, uint slot) {
    float2 d = float2(abs(length(p.xz) - radius) - halfThickness, abs(p.y) - halfHeight);
    float distance = min(max(d.x, d.y), 0.0) + length(max(d, 0.0));
    return R.leafUv(distance, slot, SurfaceUv.wrapped(float2(atan2(p.z, p.x) * radius, p.y), float2(2.0 * 3.14159265 * radius, 0)));
}

// halfThickness is half the wall's.
[Differentiable]
public R sdfBowl<R : ISdfValue>(float3 p, float radius, float cut, float halfThickness, uint slot) {
    return Bowl.eval<R>(p, { radius, cut, halfThickness * 2.0 }, slot);
}

// halfHeight and halfThickness: half the spring's height and half the bar's thickness.
[Differentiable]
public R sdfHelix<R : ISdfValue>(float3 p, float radius, float pitch, float halfHeight, float halfThickness, uint slot) {
    return Helix.eval<R>(p, { radius, pitch, halfHeight * 2.0, halfThickness * 2.0 }, slot);
}

// Where along the quadratic Bezier curve from a by way of control to b (0 at a, 1 at b) the point nearest p is:
// Inigo Quilez's closed form, the cubic for the nearest point solved by Cardano. A curve whose control point is on the
// line from a to b is a straight segment, measured as one.
public float bezierNearest(float3 p, float3 a, float3 control, float3 b) {
    float3 u = control - a;
    float3 v = a - 2.0 * control + b;
    float3 w = a - p;
    if (dot(v, v) < 1e-12) {
        float3 ab = b - a;
        return clamp(dot(p - a, ab) / max(dot(ab, ab), 1e-12), 0.0, 1.0);
    }
    float kk = 1.0 / dot(v, v);
    float kx = kk * dot(u, v);
    float ky = kk * (2.0 * dot(u, u) + dot(w, v)) / 3.0;
    float kz = kk * dot(w, u);
    float q0 = ky - kx * kx;
    float q = kx * (2.0 * kx * kx - 3.0 * ky) + kz;
    float h = q * q + 4.0 * q0 * q0 * q0;
    float3 c = 2.0 * u;
    if (h >= 0.0) {
        h = sqrt(h);
        float2 x = (float2(h, -h) - q) * 0.5;
        float2 roots = sign(x) * pow(abs(x), float2(1.0 / 3.0));
        return clamp(roots.x + roots.y - kx, 0.0, 1.0);
    }
    float z = sqrt(-q0);
    float angle = acos(clamp(q / (q0 * z * 2.0), -1.0, 1.0)) / 3.0;
    float m = cos(angle);
    float n = sin(angle) * 1.7320508;
    float2 t = clamp(float2(m + m, -n - m) * z - kx, 0.0, 1.0);
    float3 d0 = w + (c + v * t.x) * t.x;
    float3 d1 = w + (c + v * t.y) * t.y;
    return dot(d0, d0) <= dot(d1, d1) ? t.x : t.y;
}

// Infinite, so not a shape of its own: dot(p, normal) = height, the half-space on the side the normal points away
// from. normal has unit length. UV: the plane's own two axes, so a bounded piece of it maps flat.
[Differentiable]
public R sdfPlane<R : ISdfValue>(float3 p, float3 normal, float height, uint slot) {
    float3 up = abs(normal.y) < 0.99 ? float3(0, 1, 0) : float3(1, 0, 0);
    float3 u = normalize(cross(up, normal));
    float3 v = cross(normal, u);
    return R.leafUv(dot(p, normal) - height, slot, SurfaceUv.planar(float2(dot(p, u), dot(p, v))));
}
