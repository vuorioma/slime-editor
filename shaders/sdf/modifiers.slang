// Modifiers: wrap one child and change the point it is evaluated at or the distance it returns.
// Modifiers that stretch space scale the distance down by a factor (computed on the CPU from the
// child's bounds) so it stays a safe bound. A modifier that moves the point turns the child's gradient back
// by the transpose of its Jacobian (remap, in core.slang). Mirrors SdfNodes in src/core/Sdf.h, and the gradients
// mirror src/core/Sdf.cpp.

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
        // The distance is scaled, and the gradient turns back with the rotation: transpose(inverseRotation).
        return r.remap(r.distance() * scale, transpose(inverseRotation), float3(0.0));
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
        float theta = atan2(p.z, p.x);
        float a = theta + sector * 0.5;
        a = a - sector * floor(a / sector) - sector * 0.5;
        float r = length(p.xz);
        // The copy is the point turned about Y by delta = a - theta, a constant within a sector.
        float c = cos(a - theta), s = sin(a - theta);
        R copy = shape.eval<R>(float3(cos(a) * r, p.y, sin(a) * r));
        return copy.remap(copy.distance(), float3x3(c, 0, s, 0, 1, 0, -s, 0, c), float3(0.0));
    }
}

// Mirrors across the planes through the origin whose axis is non-zero in axes.
public struct Mirror<T : ISdf> : ISdf {
    public uint3 axes;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R copy = shape.eval<R>(select(axes != 0, abs(p), p));
        float3 turn = float3(axes.x != 0 ? signOf(p.x) : 1.0, axes.y != 0 ? signOf(p.y) : 1.0, axes.z != 0 ? signOf(p.z) : 1.0);
        return copy.remap(copy.distance(), diagonal(turn), float3(0.0));
    }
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
        // The Jacobian of the twist, transposed: its rows are the columns of d(q)/dp.
        float3x3 jt = float3x3(c * factor, 0, s * factor,
                               rate * (s * p.x + c * p.z) * factor, factor, rate * (-c * p.x + s * p.z) * factor,
                               -s * factor, 0, c * factor);
        return r.remap(r.distance() * factor, jt, float3(0.0));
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
        float3x3 jt = float3x3((c + rate * (s * p.x + c * p.y)) * factor, (s + rate * (-c * p.x + s * p.y)) * factor, 0,
                               -s * factor, c * factor, 0,
                               0, 0, factor);
        return r.remap(r.distance() * factor, jt, float3(0.0));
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
        float3 c = cos(frequency * p);
        float ripple = s.x * s.y * s.z;
        float3 rippleGradient = frequency * float3(c.x * s.y * s.z, s.x * c.y * s.z, s.x * s.y * c.z);
        return r.remap((r.distance() + amplitude * ripple) * factor, diagonal(float3(factor)), rippleGradient * (amplitude * factor));
    }
}

// Terrain noise, the same arithmetic as the Sdf.cpp helpers of the same meaning: a hash of each
// lattice corner gives a value in [-1, 1], blended with a smoothstep curve; octaves double the
// frequency and halve the weight, and the sum is divided by the total weight.
float noiseLatticeValue(int x, int z) {
    uint h = uint(x) * 374761393u + uint(z) * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return float(h & 16777215u) / 8388607.5 - 1.0;
}

// The value of value noise at (x, z), and its derivatives in X and Z as the .y and .z components.
float3 noiseValue(float x, float z) {
    float fx = floor(x), fz = floor(z);
    int ix = int(fx), iz = int(fz);
    float u = x - fx, v = z - fz;
    // The smoothstep curves and their derivatives, which vanish at the cell's edges.
    float su = u * u * (3.0 - 2.0 * u), sv = v * v * (3.0 - 2.0 * v);
    float du = 6.0 * u * (1.0 - u), dv = 6.0 * v * (1.0 - v);
    float c00 = noiseLatticeValue(ix, iz), c10 = noiseLatticeValue(ix + 1, iz);
    float c01 = noiseLatticeValue(ix, iz + 1), c11 = noiseLatticeValue(ix + 1, iz + 1);
    float low = c00 + (c10 - c00) * su;
    float high = c01 + (c11 - c01) * su;
    float lowDx = (c10 - c00) * du;
    float highDx = (c11 - c01) * du;
    return float3(low + (high - low) * sv, lowDx + (highDx - lowDx) * sv, (high - low) * dv);
}

// Octaves of value noise, each at double the frequency and half the weight, divided by the total weight: in [-1, 1].
// Returns the noise, with its derivatives in X and Z (per meter) as the .y and .z components.
float3 noiseFractal(float x, float z, float frequency, uint octaves) {
    float3 sum = 0.0;
    float weight = 0.0, amplitude = 1.0, octaveFrequency = frequency;
    float fx = x * frequency, fz = z * frequency;
    for (uint i = 0; i < octaves; i++) {
        float3 v = noiseValue(fx, fz);
        sum += amplitude * float3(v.x, octaveFrequency * v.y, octaveFrequency * v.z);
        weight += amplitude;
        amplitude *= 0.5;
        octaveFrequency *= 2.0;
        fx *= 2.0;
        fz *= 2.0;
    }
    return weight > 0.0 ? sum / weight : float3(0.0);
}

// Terrain: fractal noise of X and Z, up to amplitude in and out of the surface (see SdfNodes::Noise).
public struct Noise<T : ISdf> : ISdf {
    public float amplitude;
    public float frequency;
    public uint octaves;
    public float factor;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(p);
        float3 n = noiseFractal(p.x, p.z, frequency, octaves);
        return r.remap((r.distance() + amplitude * n.x) * factor, diagonal(float3(factor)), float3(n.y, 0.0, n.z) * (amplitude * factor));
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
        // |d| - t: the gradient turns with the sign of d.
        float turn = signOf(r.distance());
        return r.remap(abs(r.distance()) - thickness, diagonal(float3(turn)), float3(0.0));
    }
}
