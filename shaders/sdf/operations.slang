// Operations: combine two children. Unions of more children nest these.
// Mirrors SdfNodes in src/core/Sdf.h.

import sdf.core;

public struct Union<A : ISdf, B : ISdf> : ISdf {
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opUnion(a.eval<R>(p), b.eval<R>(p)); }
}

// A union that skips b when b's bounds are no nearer than a: then b cannot be the nearer surface.
// Many-part unions (a bookshelf's books) nest these into a bounding hierarchy.
public struct CulledUnion<A : ISdf, B : ISdf> : ISdf {
    public float3 boundsCenter;  // of b
    public float3 boundsHalfSize;
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) {
        R ra = a.eval<R>(p);
        if (sdBox(p - boundsCenter, boundsHalfSize) >= ra.distance()) return ra;
        return R.opUnion(ra, b.eval<R>(p));
    }
}

public struct SmoothUnion<A : ISdf, B : ISdf> : ISdf {
    public float smoothness;
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opSmoothUnion(a.eval<R>(p), b.eval<R>(p), smoothness); }
}

public struct Subtract<A : ISdf, B : ISdf> : ISdf {
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opSubtract(a.eval<R>(p), b.eval<R>(p)); }
}

public struct SmoothSubtract<A : ISdf, B : ISdf> : ISdf {
    public float smoothness;
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opSmoothSubtract(a.eval<R>(p), b.eval<R>(p), smoothness); }
}

public struct Intersect<A : ISdf, B : ISdf> : ISdf {
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opIntersect(a.eval<R>(p), b.eval<R>(p)); }
}

public struct SmoothIntersect<A : ISdf, B : ISdf> : ISdf {
    public float smoothness;
    public A a;
    public B b;

    public R eval<R : ISdfValue>(float3 p) { return R.opSmoothIntersect(a.eval<R>(p), b.eval<R>(p), smoothness); }
}
