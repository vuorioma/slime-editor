// Primitives: leaves of an SdfTree, each in its own local space, centered on the origin, and
// painted with one material slot. Mirrors SdfNodes in src/core/Sdf.h.

import sdf.core;

public struct Sphere : ISdf {
    public float radius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) { return R.leaf(length(p) - radius, slot); }
}

// Edges rounded by rounding, inside the size.
public struct Box : ISdf {
    public float3 halfSize;
    public float rounding;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) { return R.leaf(sdBox(p, halfSize - rounding) - rounding, slot); }
}

// Along Y: the segment from -halfLength to +halfLength, swept by a sphere.
public struct Capsule : ISdf {
    public float radius;
    public float halfLength;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        p.y -= clamp(p.y, -halfLength, halfLength);
        return R.leaf(length(p) - radius, slot);
    }
}

// Along Y, with optionally rounded rims.
public struct Cylinder : ISdf {
    public float radius;
    public float halfHeight;
    public float rounding;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float2 d = float2(length(p.xz) - radius + rounding, abs(p.y) - halfHeight + rounding);
        return R.leaf(min(max(d.x, d.y), 0.0) + length(max(d, 0.0)) - rounding, slot);
    }
}

// A ring in the XZ plane.
public struct Torus : ISdf {
    public float majorRadius;
    public float minorRadius;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        return R.leaf(length(float2(length(p.xz) - majorRadius, p.y)) - minorRadius, slot);
    }
}

// A capped cone along Y: bottomRadius at -halfHeight, topRadius at +halfHeight.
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
        return R.leaf(s * sqrt(min(dot(ca, ca), dot(cb, cb))), slot);
    }
}

// No exact distance exists. Outside: Inigo Quilez's approximation scaled down to stay a bound;
// inside: (k0 - 1) times the smallest radius, which is always a bound.
public struct Ellipsoid : ISdf {
    public float3 radii;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) {
        float k0 = length(p / radii);
        float k1 = length(p / (radii * radii));
        float d = k0 < 1.0 ? (k0 - 1.0) * min(radii.x, min(radii.y, radii.z)) : k0 * (k0 - 1.0) / k1 * 0.8;
        return R.leaf(d, slot);
    }
}

// Infinite: dot(p, normal) = height.
public struct Plane : ISdf {
    public float3 normal;
    public float height;
    public uint slot;

    public R eval<R : ISdfValue>(float3 p) { return R.leaf(dot(p, normal) - height, slot); }
}
