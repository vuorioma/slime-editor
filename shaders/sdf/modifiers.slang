// Modifiers: wrap one child and change the point it is evaluated at or the distance it returns.
// Modifiers that stretch space scale the distance down by a factor (computed on the CPU from the
// child's bounds) so it stays a safe bound. Mirrors SdfNodes in src/core/Sdf.h.

import sdf.core;

// Moved only; the common case, without the matrix of Transform.
public struct Translate<T : ISdf> : ISdf {
    public float3 position;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) { return shape.eval<R>(p - position); }
}

// Scaled uniformly, then rotated, then moved. inverseRotation's rows are the rotated axes.
public struct Transform<T : ISdf> : ISdf {
    public float3 position;
    public float3x3 inverseRotation;
    public float scale;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(mul(inverseRotation, p - position) / scale);
        return r.withDistance(r.distance() * scale);
    }
}

// Copies on a grid, spacing apart, count copies each way per axis. Axes without repetition have
// spacing 1 and count 0, which leaves them unchanged.
public struct Repeat<T : ISdf> : ISdf {
    public float3 spacing;
    public float3 count;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        // floor(x + 0.5) rather than round(), matching the CPU.
        return shape.eval<R>(p - spacing * clamp(floor(p / spacing + 0.5), -count, count));
    }
}

// count copies around the Y axis of the copy modeled on +X.
public struct RepeatPolar<T : ISdf> : ISdf {
    public float count;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        float sector = 6.28318531 / count;
        float a = atan2(p.z, p.x) + sector * 0.5;
        a = a - sector * floor(a / sector) - sector * 0.5;
        float r = length(p.xz);
        return shape.eval<R>(float3(cos(a) * r, p.y, sin(a) * r));
    }
}

// Mirrors across the planes through the origin whose axis is non-zero in axes.
public struct Mirror<T : ISdf> : ISdf {
    public uint3 axes;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) { return shape.eval<R>(select(axes != 0, abs(p), p)); }
}

// rate radians per meter about Y.
public struct Twist<T : ISdf> : ISdf {
    public float rate;
    public float factor;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        float s, c;
        sincos(-rate * p.y, s, c);
        R r = shape.eval<R>(float3(c * p.x - s * p.z, p.y, s * p.x + c * p.z));
        return r.withDistance(r.distance() * factor);
    }
}

// rate radians per meter in the XY plane, along X.
public struct Bend<T : ISdf> : ISdf {
    public float rate;
    public float factor;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        float s, c;
        sincos(-rate * p.x, s, c);
        R r = shape.eval<R>(float3(c * p.x - s * p.y, s * p.x + c * p.y, p.z));
        return r.withDistance(r.distance() * factor);
    }
}

// Sine ripples up to amplitude in and out of the surface.
public struct Displace<T : ISdf> : ISdf {
    public float amplitude;
    public float frequency;
    public float factor;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(p);
        float3 s = sin(frequency * p);
        return r.withDistance((r.distance() + amplitude * s.x * s.y * s.z) * factor);
    }
}

public struct Round<T : ISdf> : ISdf {
    public float radius;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(p);
        return r.withDistance(r.distance() - radius);
    }
}

public struct Onion<T : ISdf> : ISdf {
    public float thickness;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(p);
        return r.withDistance(abs(r.distance()) - thickness);
    }
}
