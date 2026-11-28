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
        return r.remap(r.distance() * scale, transpose(inverseRotation), float3(0.0)).turnMotion(transpose(inverseRotation) * scale);
    }
}

// The child follows a bone of the Object's rig: it is evaluated where the point was in the rest pose. The bone's
// matrix is rigid, so the distance is kept and the gradient turns with the bone, as in Transform. Last frame's
// matrix gives where the surface was, for motion vectors. Without a pose the child stays at rest.
public struct BoneTransform<T : ISdf> : ISdf {
    public uint bone;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        Pose pose = Pose.bound();
        if (!pose.posed()) return shape.eval<R>(p);
        BoneMatrix m = pose.bone(bone);
        float3x3 rotation = m.linear();
        float3 rest = mul(transpose(rotation), p - m.translation());
        R r = shape.eval<R>(rest);
        return r.remap(r.distance(), rotation, float3(0.0)).withMotion(pose.previousBone(bone).apply(rest) - p);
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
        float3x3 turn = float3x3(c, 0, s, 0, 1, 0, -s, 0, c);
        return copy.remap(copy.distance(), turn, float3(0.0)).turnMotion(turn);
    }
}

// Mirrors across the planes through the origin whose axis is non-zero in axes.
public struct Mirror<T : ISdf> : ISdf {
    public uint3 axes;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R copy = shape.eval<R>(select(axes != 0, abs(p), p));
        float3 turn = float3(axes.x != 0 ? signOf(p.x) : 1.0, axes.y != 0 ? signOf(p.y) : 1.0, axes.z != 0 ? signOf(p.z) : 1.0);
        return copy.remap(copy.distance(), diagonal(turn), float3(0.0)).turnMotion(diagonal(turn));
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

// A profile (in XY) spread along Z over |z| <= halfHeight. With d the profile's distance and w = |z| - halfHeight,
// the distance is min(max(d, w), 0) + the length of (max(d, 0), max(w, 0)), exact outside. The gradient blends the profile's (weight wp) and
// the Z direction's (weight wc) by the parts of that length; inside, the nearer face's gradient is taken.
public struct Extrude<T : ISdf> : ISdf {
    public float halfHeight;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        R r = shape.eval<R>(float3(p.x, p.y, 0.0));
        float d = r.distance();
        float w = abs(p.z) - halfHeight;
        float2 h = max(float2(d, w), 0.0);
        float len = length(h);
        float wp = len > 0.0 ? h.x / len : (d > w ? 1.0 : 0.0);
        float wc = len > 0.0 ? h.y / len : (d > w ? 0.0 : 1.0);
        return r.remap(min(max(d, w), 0.0) + len, diagonal(float3(wp)), float3(0.0, 0.0, signOf(p.z) * wc));
    }
}

// A profile (in XY) turned about Y. A point at radius r reads the profile at (r - offset, y); the gradient's X and
// Z are the profile's X turned to the radial direction, which is the transpose of the map's Jacobian.
public struct Revolve<T : ISdf> : ISdf {
    public float offset;
    public T shape;

    public R eval<R : ISdfValue>(float3 p) {
        float r = length(p.xz);
        float2 u = r > 0.0 ? p.xz / r : float2(1.0, 0.0);
        R s = shape.eval<R>(float3(r - offset, p.y, 0.0));
        return s.remap(s.distance(), float3x3(u.x, 0.0, 0.0, 0.0, 1.0, 0.0, u.y, 0.0, 0.0), float3(0.0));
    }
}

// --- Function forms -------------------------------------------------------------------------------------------
// What a shape file calls. A modifier that moves the point gives a Frame: the point in the part's own frame, and
// the way back for the part's value, which every evaluation needs (the gradient and the motion turn with the part):
//
//     Frame f = rotatedY(p - float3(2, 0, 0), 30);   // a part turned 30 degrees about Y, standing at x = 2
//     R r = f.apply(sdfBox<R>(f.p, float3(0.5), 0, 0));
//
// Moving a part needs no Frame: evaluate it at p - offset. Angles are in degrees.

public struct Frame {
    public float3 p;  // the point, in the part's frame
    float3x3 back;    // turns the part's gradient back: the transpose of the Jacobian of the map to p
    float stretch;    // what the map multiplies distances by

    public __init(float3 p, float3x3 back, float stretch) {
        this.p = p;
        this.back = back;
        this.stretch = stretch;
    }

    public R apply<R : ISdfValue>(R r) { return r.remap(r.distance() * stretch, back, float3(0.0)).turnMotion(back * stretch); }
}

static const float3x3 kIdentity3 = float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);

// The matrix that turns a point by degrees about a unit axis (Rodrigues).
public float3x3 rotationAbout(float3 axis, float degrees) {
    float s, c;
    sincos(radians(degrees), s, c);
    float3 a = axis;
    float t = 1.0 - c;
    return float3x3(t * a.x * a.x + c, t * a.x * a.y - s * a.z, t * a.x * a.z + s * a.y,
                    t * a.x * a.y + s * a.z, t * a.y * a.y + c, t * a.y * a.z - s * a.x,
                    t * a.x * a.z - s * a.y, t * a.y * a.z + s * a.x, t * a.z * a.z + c);
}

// A part turned by a rotation matrix (p' = rotation p) about the origin.
public Frame rotated(float3 p, float3x3 rotation) { return Frame(mul(transpose(rotation), p), rotation, 1.0); }
public Frame rotated(float3 p, float3 axis, float degrees) { return rotated(p, rotationAbout(axis, degrees)); }
public Frame rotatedX(float3 p, float degrees) { return rotated(p, float3(1, 0, 0), degrees); }
public Frame rotatedY(float3 p, float degrees) { return rotated(p, float3(0, 1, 0), degrees); }
public Frame rotatedZ(float3 p, float degrees) { return rotated(p, float3(0, 0, 1), degrees); }

// A part scaled uniformly about the origin.
public Frame scaled(float3 p, float k) { return Frame(p / k, kIdentity3, k); }

// A part scaled, then turned, then moved: the whole of Transform above.
public Frame placed(float3 p, float3 position, float3x3 rotation, float k) {
    return Frame(mul(transpose(rotation), p - position) / k, rotation, k);
}

// A part and its mirror images across the chosen planes through the origin: model it on the positive side.
public Frame mirrored(float3 p, bool x, bool y, bool z) {
    bool3 axes = bool3(x, y, z);
    float3 turn = select(axes, float3(signOf(p.x), signOf(p.y), signOf(p.z)), float3(1.0));
    return Frame(select(axes, abs(p), p), diagonal(turn), 1.0);
}

// Copies on a grid, spacing apart, count copies each way per axis (2 * count + 1 in all). An axis with spacing 0
// is left alone. The copies do not turn, so this gives the point itself.
public float3 repeated(float3 p, float3 spacing, float3 count) {
    float3 s = select(spacing > 0.0, spacing, float3(1.0));
    float3 c = select(spacing > 0.0, count, float3(0.0));
    return p - s * clamp(floor(p / s + 0.5), -c, c);
}

// count copies around the Y axis of the part modeled on +X.
public Frame repeatedPolar(float3 p, float count) {
    float sector = 6.28318531 / count;
    float theta = atan2(p.z, p.x);
    float a = theta + sector * 0.5;
    a = a - sector * floor(a / sector) - sector * 0.5;
    float r = length(p.xz);
    float c = cos(a - theta), s = sin(a - theta);
    return Frame(float3(cos(a) * r, p.y, sin(a) * r), float3x3(c, 0, s, 0, 1, 0, -s, 0, c), 1.0);
}

// A part twisted about Y by degreesPerMeter. factor scales the distance down so it stays an underestimate:
// twistFactor of the part's largest distance from the Y axis.
public float twistFactor(float degreesPerMeter, float radiusAroundY) {
    float r = radians(degreesPerMeter) * radiusAroundY;
    return 1.0 / sqrt(1.0 + r * r);
}
public Frame twisted(float3 p, float degreesPerMeter, float factor) {
    float rate = radians(degreesPerMeter);
    float s, c;
    sincos(-rate * p.y, s, c);
    float3x3 jt = float3x3(c, 0, s,
                           rate * (s * p.x + c * p.z), 1, rate * (-c * p.x + s * p.z),
                           -s, 0, c);
    return Frame(float3(c * p.x - s * p.z, p.y, s * p.x + c * p.z), jt * factor, factor);
}

// A part bent in the XY plane by degreesPerMeter along X. factor: bendFactor of the part's largest distance from
// the origin.
public float bendFactor(float degreesPerMeter, float radius) { return 1.0 / (1.0 + abs(radians(degreesPerMeter)) * radius); }
public Frame bent(float3 p, float degreesPerMeter, float factor) {
    float rate = radians(degreesPerMeter);
    float s, c;
    sincos(-rate * p.x, s, c);
    float3x3 jt = float3x3(c + rate * (s * p.x + c * p.y), s + rate * (-c * p.x + s * p.y), 0,
                           -s, c, 0,
                           0, 0, 1);
    return Frame(float3(c * p.x - s * p.y, s * p.x + c * p.y, p.z), jt * factor, factor);
}

// Sine ripples up to amplitude in and out of the surface of r, the value at p. factor scales the distance down so
// it stays an underestimate: displaceFactor, which the short form uses.
public float displaceFactor(float amplitude, float frequency) { return 1.0 / (1.0 + abs(amplitude * frequency) * 1.7320508); }
public R displaced<R : ISdfValue>(R r, float3 p, float amplitude, float frequency, float factor) {
    float3 s = sin(frequency * p);
    float3 c = cos(frequency * p);
    float ripple = s.x * s.y * s.z;
    float3 rippleGradient = frequency * float3(c.x * s.y * s.z, s.x * c.y * s.z, s.x * s.y * c.z);
    return r.remap((r.distance() + amplitude * ripple) * factor, diagonal(float3(factor)), rippleGradient * (amplitude * factor));
}
public R displaced<R : ISdfValue>(R r, float3 p, float amplitude, float frequency) {
    return displaced(r, p, amplitude, frequency, displaceFactor(amplitude, frequency));
}

// Terrain: fractal noise of X and Z, up to amplitude in and out of the surface of r, the value at p. frequency is
// the lattice cells per meter of the first octave. factor: noiseFactor.
public float noiseFactor(float amplitude, float frequency, uint octaves) {
    float weight = 0.0, a = 1.0;
    for (uint i = 0; i < octaves; ++i) {
        weight += a;
        a *= 0.5;
    }
    float slope = weight > 0.0 ? 3.0 * 1.41421356 * abs(amplitude * frequency) * float(octaves) / weight : 0.0;
    return 1.0 / (1.0 + slope);
}
public R withNoise<R : ISdfValue>(R r, float3 p, float amplitude, float frequency, uint octaves, float factor) {
    float3 n = noiseFractal(p.x, p.z, frequency, octaves);
    return r.remap((r.distance() + amplitude * n.x) * factor, diagonal(float3(factor)), float3(n.y, 0.0, n.z) * (amplitude * factor));
}

// r inflated by radius.
public R rounded<R : ISdfValue>(R r, float radius) { return r.withDistance(r.distance() - radius); }

// r as a hollow shell 2 * thickness thick.
public R onion<R : ISdfValue>(R r, float thickness) {
    float turn = signOf(r.distance());
    return r.remap(abs(r.distance()) - thickness, diagonal(float3(turn)), float3(0.0));
}

// A profile spread along Z over |z| <= halfHeight: evaluate the profile at the Extrusion's point, then apply.
//
//     Extrusion e = extruded(p, 0.125);
//     R r = e.apply(sdfCircle<R>(e.p, 0.3, 0));
public struct Extrusion {
    public float3 p;
    float w;     // how far the point is past the end faces
    float side;  // which end it is nearer

    public R apply<R : ISdfValue>(R r) {
        float d = r.distance();
        float2 h = max(float2(d, w), 0.0);
        float len = length(h);
        float wp = len > 0.0 ? h.x / len : (d > w ? 1.0 : 0.0);
        float wc = len > 0.0 ? h.y / len : (d > w ? 0.0 : 1.0);
        return r.remap(min(max(d, w), 0.0) + len, diagonal(float3(wp)), float3(0.0, 0.0, side * wc));
    }
}
public Extrusion extruded(float3 p, float halfHeight) {
    Extrusion e;
    e.p = float3(p.x, p.y, 0.0);
    e.w = abs(p.z) - halfHeight;
    e.side = signOf(p.z);
    return e;
}

// A profile turned about Y: a point at radius r reads the profile at (r - offset, y).
public Frame revolved(float3 p, float offset) {
    float r = length(p.xz);
    float2 u = r > 0.0 ? p.xz / r : float2(1.0, 0.0);
    return Frame(float3(r - offset, p.y, 0.0), float3x3(u.x, 0.0, 0.0, 0.0, 1.0, 0.0, u.y, 0.0, 0.0), 1.0);
}

// A part that follows a bone of the Object's rig: author it at the BonePoint's point, where the bone is in the rest
// pose (Bone.rest), then apply.
//
//     BonePoint b = bonePoint(prm.hips, p);
//     R r = b.apply(sdfSphere<R>(b.p - prm.hips.rest(), 0.1, 0));
//
// The bone's matrix is rigid, so the distance is kept and the gradient turns with the bone. Last frame's matrix
// gives where the surface was, for motion vectors. Join the parts of neighboring bones with R.opSmoothUnion, so
// the joint between them shows no seam.
public struct BonePoint {
    public float3 p;  // the point, in the rest pose
    float3x3 rotation;
    float3 motion;

    public R apply<R : ISdfValue>(R r) { return r.remap(r.distance(), rotation, float3(0.0)).withMotion(motion); }
}
public BonePoint bonePoint(Bone bone, float3 p) {
    BonePoint b;
    b.p = p;
    b.rotation = kIdentity3;
    b.motion = 0.0;
    Pose pose = Pose.bound();
    if (!pose.posed()) return b;
    BoneMatrix m = pose.bone(bone.index);
    b.rotation = m.linear();
    b.p = mul(transpose(b.rotation), p - m.translation());
    b.motion = pose.previousBone(bone.index).apply(b.p) - p;
    return b;
}

// Whether a part inside box can be nearer to p than r, the value so far. If not, a union can leave the part out:
//
//     if (reaches(p, legBounds, r)) r = R.opUnion(r, leg<R>(p));
public bool reaches<R : ISdfValue>(float3 p, Aabb box, R r) { return sdBox(p - box.center(), box.halfSize()) < r.distance(); }
