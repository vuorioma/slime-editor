// Modifiers: what a shape file changes a part with. Some move the point the part is evaluated at, some change the
// value it gives. Those that stretch space scale the distance down by a factor, so it stays an underestimate. The
// gradient follows the point through all of them by automatic differentiation, so they are [Differentiable], and so
// is every helper they call with a value that depends on the point.

import sdf.core;

// A modifier that moves the point gives a Frame: the point in the part's own frame, and the way back for the part's
// value: the distance scaled back by what the map stretched it by, and the surface's motion turned with the part:
//
//     Frame f = rotatedY(p - float3(2, 0, 0), 30);   // a part turned 30 degrees about Y, standing at x = 2
//     R r = f.apply(sdfBox<R>(f.p, float3(0.5), 0, 0));
//
// Moving a part needs no Frame: evaluate it at p - offset. Angles are in degrees.

public struct Frame : IDifferentiable {
    public float3 p;            // the point, in the part's frame
    no_diff float3x3 turn;      // turns the part's motion back: the rotation from the part's frame to the outer one
    no_diff float stretch;      // what the map multiplies distances by

    [Differentiable]
    public __init(float3 p, no_diff float3x3 turn, no_diff float stretch) {
        this.p = p;
        this.turn = turn;
        this.stretch = stretch;
    }

    [Differentiable]
    public R apply<R : ISdfValue>(R r) { return r.withDistance(r.distance() * stretch).turnMotion(turn * stretch); }
}

static const float3x3 kIdentity3 = float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);

// The matrix that turns a point by degrees about a unit axis (Rodrigues).
[Differentiable]
public float3x3 rotationAbout(float3 axis, float degrees) {
    float s, c;
    sincos(radians(degrees), s, c);
    float3 a = axis;
    float t = 1.0 - c;
    return float3x3(t * a.x * a.x + c, t * a.x * a.y - s * a.z, t * a.x * a.z + s * a.y,
                    t * a.x * a.y + s * a.z, t * a.y * a.y + c, t * a.y * a.z - s * a.x,
                    t * a.x * a.z - s * a.y, t * a.y * a.z + s * a.x, t * a.z * a.z + c);
}

// The matrix that turns a point by radians about Y.
float3x3 rotationY(float radians) {
    float s, c;
    sincos(radians, s, c);
    return float3x3(c, 0, s, 0, 1, 0, -s, 0, c);
}

// A part turned by a rotation matrix (p' = rotation p) about the origin.
[Differentiable]
public Frame rotated(float3 p, no_diff float3x3 rotation) { return Frame(mul(transpose(rotation), p), rotation, 1.0); }
[Differentiable]
public Frame rotated(float3 p, no_diff float3 axis, no_diff float degrees) { return rotated(p, rotationAbout(axis, degrees)); }
[Differentiable]
public Frame rotatedX(float3 p, no_diff float degrees) { return rotated(p, float3(1, 0, 0), degrees); }
[Differentiable]
public Frame rotatedY(float3 p, no_diff float degrees) { return rotated(p, float3(0, 1, 0), degrees); }
[Differentiable]
public Frame rotatedZ(float3 p, no_diff float degrees) { return rotated(p, float3(0, 0, 1), degrees); }

// A part scaled uniformly about the origin.
[Differentiable]
public Frame scaled(float3 p, no_diff float k) { return Frame(p / k, kIdentity3, k); }

// A part scaled, then turned, then moved.
[Differentiable]
public Frame placed(float3 p, float3 position, no_diff float3x3 rotation, no_diff float k) {
    return Frame(mul(transpose(rotation), p - position) / k, rotation, k);
}

// The motion's turn for a mirror image: the sign of each mirrored coordinate.
float3x3 mirrorTurn(float3 p, bool3 axes) { return diagonal(select(axes, float3(signOf(p.x), signOf(p.y), signOf(p.z)), float3(1.0))); }

// A part and its mirror images across the chosen planes through the origin: model it on the positive side.
[Differentiable]
public Frame mirrored(float3 p, bool x, bool y, bool z) {
    bool3 axes = bool3(x, y, z);
    return Frame(select(axes, abs(p), p), no_diff(mirrorTurn(p, axes)), 1.0);
}

// Copies on a grid, spacing apart, count copies each way per axis (2 * count + 1 in all). An axis with spacing 0
// is left alone. The copies do not turn, so this gives the point itself.
[Differentiable]
public float3 repeated(float3 p, no_diff float3 spacing, no_diff float3 count) {
    float3 s = select(spacing > 0.0, spacing, float3(1.0));
    float3 c = select(spacing > 0.0, count, float3(0.0));
    return p - s * clamp(floor(p / s + 0.5), -c, c);
}

// The angle the copy of repeatedPolar that p falls in is turned by, from the copy on +X.
float polarTurn(float3 p, float sector) {
    float a = atan2(p.z, p.x) + sector * 0.5;
    return sector * floor(a / sector);
}

// count copies around the Y axis of the part modeled on +X.
[Differentiable]
public Frame repeatedPolar(float3 p, no_diff float count) {
    float sector = 6.28318531 / count;
    float theta = atan2(p.z, p.x);
    float a = theta + sector * 0.5;
    a = a - sector * floor(a / sector) - sector * 0.5;
    float r = length(p.xz);
    return Frame(float3(cos(a) * r, p.y, sin(a) * r), no_diff(rotationY(-polarTurn(p, sector))), 1.0);
}

// repeatedPolar's copies, each the mirror image of itself across its middle: model the half of the part on +X that
// lies toward +Z, within half a sector of +X.
[Differentiable]
public Frame repeatedPolarMirrored(float3 p, no_diff float count) {
    float sector = 6.28318531 / count;
    float a = atan2(p.z, p.x) + sector * 0.5;
    a = a - sector * floor(a / sector) - sector * 0.5;
    float side = signOf(a);
    float r = length(p.xz);
    float b = abs(a);
    return Frame(float3(cos(b) * r, p.y, sin(b) * r), no_diff(mul(rotationY(-polarTurn(p, sector)), diagonal(float3(1.0, 1.0, side)))), 1.0);
}

// A part twisted about Y by degreesPerMeter. factor scales the distance down so it stays an underestimate:
// twistFactor of the part's largest distance from the Y axis.
[Differentiable]
public float twistFactor(float degreesPerMeter, float radiusAroundY) {
    float r = radians(degreesPerMeter) * radiusAroundY;
    return 1.0 / sqrt(1.0 + r * r);
}
[Differentiable]
public Frame twisted(float3 p, no_diff float degreesPerMeter, no_diff float factor) {
    float rate = radians(degreesPerMeter);
    float s, c;
    sincos(-rate * p.y, s, c);
    // The motion turns back by the rotation at this height.
    return Frame(float3(c * p.x - s * p.z, p.y, s * p.x + c * p.z), no_diff(rotationY(-rate * p.y)), factor);
}

// A part scaled across X and Z by bottom at y = -halfHeight and by top at y = +halfHeight, in between linearly, and
// beyond each end as at that end. factor: taperFactor of the part's largest distance from the Y axis, in its own
// frame, which keeps the distance an underestimate where the scale changes with the height.
[Differentiable]
public float taperFactor(float bottom, float top, float halfHeight, float radiusAroundY) {
    float smallest = min(bottom, top);
    float slope = abs(top - bottom) / (2.0 * halfHeight);
    float across = max(1.0, 1.0 / smallest);
    float lean = radiusAroundY * slope / smallest;
    return 1.0 / sqrt(across * across + lean * lean);
}
[Differentiable]
public Frame tapered(float3 p, no_diff float bottom, no_diff float top, no_diff float halfHeight, no_diff float factor) {
    float k = lerp(bottom, top, clamp((p.y + halfHeight) / (2.0 * halfHeight), 0.0, 1.0));
    return Frame(float3(p.x / k, p.y, p.z / k), kIdentity3, factor);
}

// A part slanted: each point moved along X by slope.x and along Z by slope.y times its height. The distance is
// scaled down by the shear's largest stretch, (s + sqrt(s^2 + 4)) / 2 for a slope of length s, so it stays an
// underestimate.
[Differentiable]
public Frame sheared(float3 p, no_diff float2 slope) {
    float s = length(slope);
    float stretch = (s + sqrt(s * s + 4.0)) * 0.5;
    return Frame(float3(p.x - slope.x * p.y, p.y, p.z - slope.y * p.y), kIdentity3, 1.0 / stretch);
}

// Four values in [-1, 1] from a whole-numbered grid cell and a seed, the same each time: the noise's lattice hash,
// stirred once per value.
float4 scatterHash(float3 cell, float seed) {
    uint h = uint(int(cell.x)) * 374761393u + uint(int(cell.y)) * 668265263u + uint(int(cell.z)) * 2246822519u +
             uint(int(seed)) * 3266489917u;
    float4 values;
    for (int i = 0; i < 4; ++i) {
        h = (h ^ (h >> 13u)) * 1274126177u;
        h ^= h >> 16u;
        values[i] = float(h & 16777215u) / 8388607.5 - 1.0;
    }
    return values;
}

// Copies on a grid centered on the origin, counts of them spacing apart along each axis, as a repeat makes, each moved
// by up to jitter along each axis and turned about Y by up to turnDegrees either way, by a hash of its cell and seed.
// A copy, moved and turned, must stay inside its own cell: the distance is to the copy in the point's cell.
[Differentiable]
public Frame scattered(float3 p, no_diff float3 spacing, no_diff float3 counts, no_diff float3 jitter, no_diff float turnDegrees,
                       no_diff float seed) {
    bool3 on = bool3(spacing.x > 0.0 && counts.x > 1.0, spacing.y > 0.0 && counts.y > 1.0, spacing.z > 0.0 && counts.z > 1.0);
    float3 s = select(on, spacing, float3(1.0));
    float3 middle = (counts - 1.0) * 0.5;
    float3 cell = no_diff(clamp(round(p / s + middle), 0.0, counts - 1.0));
    float4 r = no_diff(scatterHash(select(on, cell, float3(0.0)), seed));
    float3 q = select(on, p - s * (cell - middle), p) - r.xyz * jitter;
    return rotated(q, float3(0, 1, 0), turnDegrees * r.w);
}

// The matrix that turns a point by radians about Z.
float3x3 rotationZ(float radians) {
    float s, c;
    sincos(radians, s, c);
    return float3x3(c, -s, 0, s, c, 0, 0, 0, 1);
}

// A part bent in the XY plane by degreesPerMeter along X. factor: bendFactor of the part's largest distance from
// the origin.
[Differentiable]
public float bendFactor(float degreesPerMeter, float radius) { return 1.0 / (1.0 + abs(radians(degreesPerMeter)) * radius); }
[Differentiable]
public Frame bent(float3 p, no_diff float degreesPerMeter, no_diff float factor) {
    float rate = radians(degreesPerMeter);
    float s, c;
    sincos(-rate * p.x, s, c);
    // The motion turns back by the rotation at this X.
    return Frame(float3(c * p.x - s * p.y, s * p.x + c * p.y, p.z), no_diff(rotationZ(rate * p.x)), factor);
}

// Sine ripples up to amplitude in and out of the surface of r, the value at p. factor scales the distance down so
// it stays an underestimate: displaceFactor, which the short form uses.
[Differentiable]
public float displaceFactor(float amplitude, float frequency) { return 1.0 / (1.0 + abs(amplitude * frequency) * 1.7320508); }
[Differentiable]
public R displaced<R : ISdfValue>(R r, float3 p, no_diff float amplitude, no_diff float frequency, no_diff float factor) {
    float3 s = sin(frequency * p);
    return r.withDistance((r.distance() + amplitude * s.x * s.y * s.z) * factor);
}
[Differentiable]
public R displaced<R : ISdfValue>(R r, float3 p, no_diff float amplitude, no_diff float frequency) {
    return displaced(r, p, amplitude, frequency, displaceFactor(amplitude, frequency));
}

// Terrain noise: a hash of each
// lattice corner gives a value in [-1, 1], blended with a smoothstep curve; octaves double the
// frequency and halve the weight, and the sum is divided by the total weight.
float noiseLatticeValue(int x, int z) {
    uint h = uint(x) * 374761393u + uint(z) * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return float(h & 16777215u) / 8388607.5 - 1.0;
}

// The value of value noise at (x, z).
[Differentiable]
float noiseValue(float x, float z) {
    float fx = floor(x), fz = floor(z);
    int ix = int(fx), iz = int(fz);
    float u = x - fx, v = z - fz;
    // The smoothstep curves, which are flat at the cell's edges.
    float su = u * u * (3.0 - 2.0 * u), sv = v * v * (3.0 - 2.0 * v);
    float c00 = noiseLatticeValue(ix, iz), c10 = noiseLatticeValue(ix + 1, iz);
    float c01 = noiseLatticeValue(ix, iz + 1), c11 = noiseLatticeValue(ix + 1, iz + 1);
    float low = c00 + (c10 - c00) * su;
    float high = c01 + (c11 - c01) * su;
    return low + (high - low) * sv;
}

static const uint kMaxNoiseOctaves = 16;

// Octaves of value noise, each at double the frequency and half the weight, divided by the total weight: in [-1, 1].
// Up to kMaxNoiseOctaves.
[Differentiable]
float noiseFractal(float x, float z, no_diff float frequency, no_diff uint octaves) {
    float sum = 0.0;
    float weight = 0.0, amplitude = 1.0;
    float fx = x * frequency, fz = z * frequency;
    [MaxIters(kMaxNoiseOctaves)]
    for (uint i = 0; i < min(octaves, kMaxNoiseOctaves); i++) {
        sum += amplitude * noiseValue(fx, fz);
        weight += amplitude;
        amplitude *= 0.5;
        fx *= 2.0;
        fz *= 2.0;
    }
    return weight > 0.0 ? sum / weight : 0.0;
}

// Terrain: fractal noise of X and Z, up to amplitude in and out of the surface of r, the value at p. frequency is
// the lattice cells per meter of the first octave. factor: noiseFactor.
[Differentiable]
public float noiseFactor(float amplitude, float frequency, uint octaves) {
    float weight = 0.0, a = 1.0;
    [MaxIters(kMaxNoiseOctaves)]
    for (uint i = 0; i < min(octaves, kMaxNoiseOctaves); ++i) {
        weight += a;
        a *= 0.5;
    }
    float slope = weight > 0.0 ? 3.0 * 1.41421356 * abs(amplitude * frequency) * float(octaves) / weight : 0.0;
    return 1.0 / (1.0 + slope);
}
[Differentiable]
public R withNoise<R : ISdfValue>(R r, float3 p, no_diff float amplitude, no_diff float frequency, no_diff uint octaves, no_diff float factor) {
    // The noise moves the surface by amplitude at most, so d - amplitude is a distance to it as well as the noisy
    // distance scaled by factor is: the larger of the two, which keeps a ray from creeping by factor's steps across
    // the empty space around a noisy part, and is the noisy one at the surface. Where d - amplitude is the larger
    // whatever the noise is, the noise is not evaluated: the same value, so the field stays continuous.
    float d = r.distance();
    float a = abs(amplitude);
    if (d * (1.0 - factor) >= a * (1.0 + factor)) return r.withDistance(d - a);
    return r.withDistance(max(d - a, (d + amplitude * noiseFractal(p.x, p.z, frequency, octaves)) * factor));
}

// Solid noise: value noise of all three coordinates, as the terrain noise above but on a 3D lattice.
float noiseLatticeValue3(int x, int y, int z) {
    uint h = uint(x) * 374761393u + uint(y) * 2246822519u + uint(z) * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return float(h & 16777215u) / 8388607.5 - 1.0;
}

// The value of value noise at p.
[Differentiable]
float noiseValue3(float3 p) {
    float3 f = floor(p);
    int ix = int(f.x), iy = int(f.y), iz = int(f.z);
    float3 u = p - f;
    float3 s = u * u * (3.0 - 2.0 * u);
    float c000 = noiseLatticeValue3(ix, iy, iz), c100 = noiseLatticeValue3(ix + 1, iy, iz);
    float c010 = noiseLatticeValue3(ix, iy + 1, iz), c110 = noiseLatticeValue3(ix + 1, iy + 1, iz);
    float c001 = noiseLatticeValue3(ix, iy, iz + 1), c101 = noiseLatticeValue3(ix + 1, iy, iz + 1);
    float c011 = noiseLatticeValue3(ix, iy + 1, iz + 1), c111 = noiseLatticeValue3(ix + 1, iy + 1, iz + 1);
    float near = lerp(lerp(c000, c100, s.x), lerp(c010, c110, s.x), s.y);
    float far = lerp(lerp(c001, c101, s.x), lerp(c011, c111, s.x), s.y);
    return lerp(near, far, s.z);
}

// Octaves of solid noise, each at double the frequency and half the weight, divided by the total weight: in [-1, 1].
// Up to kMaxNoiseOctaves.
[Differentiable]
float noiseFractal3(float3 p, no_diff float frequency, no_diff uint octaves) {
    float sum = 0.0;
    float weight = 0.0, amplitude = 1.0;
    float3 q = p * frequency;
    [MaxIters(kMaxNoiseOctaves)]
    for (uint i = 0; i < min(octaves, kMaxNoiseOctaves); i++) {
        sum += amplitude * noiseValue3(q);
        weight += amplitude;
        amplitude *= 0.5;
        q *= 2.0;
    }
    return weight > 0.0 ? sum / weight : 0.0;
}

// Fractal solid noise of p, up to amplitude in and out of the surface of r, the value at p: lumps on every side of
// a part, where withNoise's terrain noise would streak down its sides. Move p over time to make it flow. frequency
// is the lattice cells per meter of the first octave. factor: noise3Factor.
[Differentiable]
public float noise3Factor(float amplitude, float frequency, uint octaves) {
    float weight = 0.0, a = 1.0;
    [MaxIters(kMaxNoiseOctaves)]
    for (uint i = 0; i < min(octaves, kMaxNoiseOctaves); ++i) {
        weight += a;
        a *= 0.5;
    }
    float slope = weight > 0.0 ? 3.0 * 1.7320508 * abs(amplitude * frequency) * float(octaves) / weight : 0.0;
    return 1.0 / (1.0 + slope);
}
[Differentiable]
public R withNoise3<R : ISdfValue>(R r, float3 p, no_diff float amplitude, no_diff float frequency, no_diff uint octaves, no_diff float factor) {
    // As withNoise: beyond the shell the noise reaches, the distance less amplitude, without the noise.
    float d = r.distance();
    float a = abs(amplitude);
    if (d * (1.0 - factor) >= a * (1.0 + factor)) return r.withDistance(d - a);
    return r.withDistance(max(d - a, (d + amplitude * noiseFractal3(p, frequency, octaves)) * factor));
}

// r inflated by radius.
[Differentiable]
public R rounded<R : ISdfValue>(R r, float radius) { return r.withDistance(r.distance() - radius); }

// r as a hollow shell 2 * thickness thick.
[Differentiable]
public R onion<R : ISdfValue>(R r, float thickness) { return r.withDistance(abs(r.distance()) - thickness); }

// r as a shell 2 * halfThickness thick: inside its surface for side -1, centered on it for 0, outside it for 1.
[Differentiable]
public R skinned<R : ISdfValue>(R r, float halfThickness, no_diff float side) {
    return r.withDistance(abs(r.distance() - side * halfThickness) - halfThickness);
}

// What is in a or b but not both. The faces keep the materials of the part they come from.
[Differentiable]
public R opXor<R : ISdfValue>(R a, R b) { return R.opSubtract(R.opUnion(a, b), R.opIntersect(a, b)); }

// A part stretched along each axis by 2 * halfLength: its halves pulled apart, with the cross section at the origin
// filling the gap. Gives the point itself; exact outside, a bound inside.
[Differentiable]
public float3 elongated(float3 p, no_diff float3 halfLength) { return p - clamp(p, -halfLength, halfLength); }

// A profile spread along Z over |z| <= halfHeight: evaluate the profile at the Extrusion's point, then apply.
//
//     Extrusion e = extruded(p, 0.125);
//     R r = e.apply(sdfCircle<R>(e.p, 0.3, 0));
public struct Extrusion : IDifferentiable {
    public float3 p;
    float w = 0.0;  // how far the point is past the end faces
    no_diff float rounding = 0.0;  // the edges where the sides meet the end faces: rounded,
    no_diff float chamfer = 0.0;   // or bevelled flat, cut back this far along both

    [Differentiable]
    public R apply<R : ISdfValue>(R r) {
        float2 q = float2(r.distance(), w);
        if (chamfer > 0.0) return r.withDistance(sdChamferedCorner(q, chamfer));
        q += rounding;
        return r.withDistance(min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - rounding);
    }
}
[Differentiable]
public Extrusion extruded(float3 p, float halfHeight) {
    Extrusion e;
    e.p = float3(p.x, p.y, 0.0);
    e.w = abs(p.z) - halfHeight;
    // Set here, not only by their initializers, which the derivatives do not run.
    e.rounding = 0.0;
    e.chamfer = 0.0;
    return e;
}
// With its edges rounded by rounding, or bevelled by chamfer, inside the profile and the depth. Exact while the
// profile's distance is.
[Differentiable]
public Extrusion extruded(float3 p, float halfHeight, float rounding, float chamfer) {
    Extrusion e = extruded(p, halfHeight);
    e.rounding = detach(rounding);
    e.chamfer = detach(chamfer);
    return e;
}

// The motion's turn for revolved: the profile's X is the radial direction.
float3x3 revolveTurn(float3 p) {
    float r = length(p.xz);
    float2 u = r > 0.0 ? p.xz / r : float2(1.0, 0.0);
    return float3x3(u.x, 0.0, 0.0, 0.0, 1.0, 0.0, u.y, 0.0, 0.0);
}

// A profile turned about Y: a point at radius r reads the profile at (r - offset, y).
[Differentiable]
public Frame revolved(float3 p, float offset) { return Frame(float3(length(p.xz) - offset, p.y, 0.0), no_diff(revolveTurn(p)), 1.0); }

// A part that follows a bone of the Object's rig: author it at the BonePoint's point, where the bone is in the rest
// pose (Bone.rest), then apply.
//
//     BonePoint b = bonePoint(prm.hips, p);
//     R r = b.apply(sdfSphere<R>(b.p - prm.hips.rest(), 0.1, 0));
//
// The bone's matrix is rigid, so the distance is kept, and the gradient turns with the bone as the point does. Last
// frame's matrix gives where the surface was, for motion vectors. Join the parts of neighboring bones with
// R.opSmoothUnion, so the joint between them shows no seam.
public struct BonePoint : IDifferentiable {
    public float3 p;  // the point, in the rest pose
    no_diff float3 motion = 0.0;

    [Differentiable]
    public R apply<R : ISdfValue>(R r) { return r.withMotion(motion); }
}

// Where the surface at the rest pose's point restPoint was last frame, relative to p, the point now.
float3 boneMotion(Bone bone, float3 restPoint, float3 p) { return Pose.bound().previousBone(bone.index).apply(restPoint) - p; }

[Differentiable]
public BonePoint bonePoint(Bone bone, float3 p) {
    BonePoint b;
    b.p = p;
    b.motion = 0.0;
    Pose pose = Pose.bound();
    if (!pose.posed()) return b;
    BoneMatrix m = pose.bone(bone.index);
    b.p = mul(transpose(m.linear()), p - m.translation());
    b.motion = no_diff(boneMotion(bone, b.p, p));
    return b;
}

// Whether a part inside box can be nearer to p than r, the value so far. If not, a union can leave the part out:
//
//     if (reaches(p, legBounds, r)) r = R.opUnion(r, leg<R>(p));
public bool reaches<R : ISdfValue>(float3 p, Aabb box, R r) { return sdBox(p - box.center(), box.halfSize()) < r.distance(); }
// The same for a smooth union of smoothness k, which a part changes from up to k farther away than r.
public bool reaches<R : ISdfValue>(float3 p, Aabb box, R r, float k) { return sdBox(p - box.center(), box.halfSize()) < r.distance() + k; }
