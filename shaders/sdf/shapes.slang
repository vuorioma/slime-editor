// The primitives as shapes of their own, for an Object that is just a box or a sphere: no file of its own needed
// (Primitives:: in src/core/Primitives.h names them). Each is centered on its origin and painted with slot 0. Sizes
// are full sizes, as in C++.

import sdf.core;
import sdf.primitives;

public struct BoxShape : IShape {
    public struct Params {
        public float3 size;
        public float rounding;  // of the edges, inside the size
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.size * 0.5); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfBox<R>(p, prm.size * 0.5, prm.rounding, 0); }
}

public struct SphereShape : IShape {
    public struct Params {
        public float radius;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfSphere<R>(p, prm.radius, 0); }
}

// Along Y: height is the total height, caps included.
public struct CapsuleShape : IShape {
    public struct Params {
        public float radius;
        public float height;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, max(prm.height * 0.5, prm.radius), prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCapsule<R>(p, prm.radius, max(prm.height * 0.5 - prm.radius, 0.0), 0); }
}

// Along Y, its rims rounded by rounding.
public struct CylinderShape : IShape {
    public struct Params {
        public float radius;
        public float height;
        public float rounding;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), float3(prm.radius, prm.height * 0.5, prm.radius)); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCylinder<R>(p, prm.radius, prm.height * 0.5, prm.rounding, 0); }
}

// A ring in the XZ plane.
public struct TorusShape : IShape {
    public struct Params {
        public float majorRadius;
        public float minorRadius;
    }
    public static Aabb bounds(Params prm) {
        float r = prm.majorRadius + prm.minorRadius;
        return Aabb.centered(float3(0.0), float3(r, prm.minorRadius, r));
    }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfTorus<R>(p, prm.majorRadius, prm.minorRadius, 0); }
}

// A capped cone along Y: bottomRadius at the bottom, topRadius at the top.
public struct ConeShape : IShape {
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
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfCone<R>(p, prm.height * 0.5, prm.bottomRadius, prm.topRadius, 0); }
}

public struct EllipsoidShape : IShape {
    public struct Params {
        public float3 radii;
    }
    public static Aabb bounds(Params prm) { return Aabb.centered(float3(0.0), prm.radii); }
    [Differentiable]
    public static R eval<R : ISdfValue>(float3 p, Params prm) { return sdfEllipsoid<R>(p, prm.radii, 0); }
}
