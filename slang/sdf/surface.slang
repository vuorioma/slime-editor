// What a Slime material's values are evaluated at, and what they read there (Slime's surface functions,
// slime/src/slime/Builtins.h). A material file whose values depend on the point or its Params is a module of its own,
// MaterialSurface.surface (slime/src/slime/SlangShape.cpp), compiled to a callable of its own (src/ShapeCalls.cpp),
// which the march calls (kCallSurface in slang/march/shapes.slang) with the hit's SurfaceInput, and which gives
// SurfaceValues back.
//
// Textures are read as the renderer reads a material's (march.slang): on the primitive's UV where it has one,
// elsewhere projected triplanar, the mip picked by the pixel's footprint.

#include "common/Shared.h"

import sdf.core;

// Triplanar: the texture projected along each local axis, blended by how much the normal faces it.
// footprint is the pixel's size on the surface in meters, which picks the mip level.
public float3 triplanar(uint textureIndex, float3 p, float3 n, float textureScale, float footprint) {
    Texture2D<float4> texture = ResourceDescriptorHeap[NonUniformResourceIndex(textureIndex)];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint width, height;
    texture.GetDimensions(width, height);
    float lod = log2(max(footprint / textureScale * float(width), 1e-6));

    float3 w = pow(abs(n), 4.0);
    w /= w.x + w.y + w.z;
    float3 q = p / textureScale;
    float3 x = texture.SampleLevel(samplerState, q.zy, lod).rgb;
    float3 y = texture.SampleLevel(samplerState, q.xz, lod).rgb;
    float3 z = texture.SampleLevel(samplerState, q.xy, lod).rgb;
    return x * w.x + y * w.y + z * w.z;
}

// A color texture at a hit: through the primitive's UV where it has one, else projected triplanar.
// footprint picks the mip level either way.
public float3 sampleTexture(uint textureIndex, float3 localMeters, float3 localNormal, float textureScale, float footprint, SurfaceUv uv) {
    if (uv.mapped == 0) return triplanar(textureIndex, localMeters, localNormal, textureScale, footprint);
    Texture2D<float4> texture = ResourceDescriptorHeap[NonUniformResourceIndex(textureIndex)];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint width, height;
    texture.GetDimensions(width, height);
    float lod = log2(max(footprint / textureScale * float(width), 1e-6));
    // A wrapping axis takes a whole number of repeats around its circle, so its seam lines up with itself.
    float2 scale = float2(textureScale, textureScale);
    if (uv.wrap.x > 0.0) scale.x = uv.wrap.x / max(round(uv.wrap.x / textureScale), 1.0);
    if (uv.wrap.y > 0.0) scale.y = uv.wrap.y / max(round(uv.wrap.y / textureScale), 1.0);
    return texture.SampleLevel(samplerState, uv.uv / scale, lod).rgb;
}

// Three values from 0 to 1 for a whole-numbered lattice point and a seed, the same each time. A hash of all three
// coordinates together (PCG3D, Jarzynski and Olano), so neighbouring points are unrelated: read at the cells of a grid,
// each cell's values show no pattern across them.
public float3 latticeValues(int3 cell, uint seed) {
    uint3 v = uint3(cell) * 1664525u + 1013904223u + seed * uint3(2654435761u, 2246822519u, 3266489917u);
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    v ^= v >> 16u;
    v.x += v.y * v.z;
    v.y += v.z * v.x;
    v.z += v.x * v.y;
    return float3(v & 16777215u) / 16777215.0;
}

// (random p): a value from 0 to 1 for the unit cell p is in, the same all over it.
public float randomValue(float3 p, float seed) { return latticeValues(int3(floor(p)), uint(int(seed))).x; }

// Gradient (Perlin) noise, about -1 to 1, 0 at the lattice points: a random direction of unit length at each, so its
// contrast is even, the slopes along them blended with a quintic, so the noise and its slope are smooth.
float gradientNoise(float3 p, uint seed) {
    float3 cell = floor(p);
    float3 f = p - cell;
    float3 u = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);
    int3 c = int3(cell);
    float corners[8];
    [unroll]
    for (int i = 0; i < 8; ++i) {
        int3 o = int3(i & 1, (i >> 1) & 1, (i >> 2) & 1);
        float3 g = normalize(latticeValues(c + o, seed) * 2.0 - 1.0 + 1e-6);
        corners[i] = dot(g, f - float3(o));
    }
    float x00 = lerp(corners[0], corners[1], u.x), x10 = lerp(corners[2], corners[3], u.x);
    float x01 = lerp(corners[4], corners[5], u.x), x11 = lerp(corners[6], corners[7], u.x);
    return lerp(lerp(x00, x10, u.y), lerp(x01, x11, u.y), u.z) * 1.6;
}

// The turn from one octave to the next: a rotation, so the octaves' lattices do not line up along the axes, which
// would show as a grain along them.
static const float3x3 kOctaveTurn = float3x3(0.00, 0.80, 0.60, -0.80, 0.36, -0.48, -0.60, -0.48, 0.64);

// The next octave's point: twice as fine, turned and moved.
float3 nextOctave(float3 q) { return mul(kOctaveTurn, q) * 2.0 + 17.13; }

// Octaves of gradient noise, each twice as fine and gain times as strong, its first cells scale meters across: about
// -1 to 1. stretch, when given, gets how far the sum's spread is narrower than one octave's, by the octaves' weights:
// summed octaves draw toward the middle.
float fractalSigned(float3 p, float scale, uint octaves, float gain, uint seed, out float stretch) {
    float sum = 0.0, total = 0.0, squares = 0.0, weight = 1.0;
    float3 q = p / max(scale, 1e-6);
    [loop]
    for (uint i = 0; i < octaves; ++i) {
        sum += weight * gradientNoise(q, seed + i * 7919u);
        total += weight;
        squares += weight * weight;
        weight *= gain;
        q = nextOctave(q);
    }
    stretch = total / sqrt(squares);
    return sum / total;
}

float fractalSigned(float3 p, float scale, uint octaves, uint seed) {
    float stretch;
    return fractalSigned(p, scale, octaves, 0.5, seed, stretch);
}

// (noise): fractal gradient noise from 0 to 1, 0.5 on average, each octave gain times as strong as the one before. The
// sum is stretched back out by how far its octaves draw it toward the middle, so every gain has about one contrast.
public float fractalNoise(float3 p, float scale, uint octaves, float gain, float seed) {
    float stretch;
    float n = fractalSigned(p, scale, octaves, gain, uint(int(seed)), stretch);
    return saturate(0.5 + 0.5 * (octaves > 1 ? 0.9 * stretch : 1.0) * n);
}

// At the gain of 0.5 that noise had before :gain: what code generated before it calls.
public float fractalNoise(float3 p, float scale, uint octaves, float seed) { return fractalNoise(p, scale, octaves, 0.5, seed); }

// (ridges): 1 along thin ridges, where gradient noise crosses 0, falling away between them; octaves of it, each twice
// as fine and half as strong, the finer ones strongest on the coarser ridges: cracks, veins, scratches.
public float ridgedNoise(float3 p, float scale, uint octaves, float seed) {
    float sum = 0.0, total = 0.0, weight = 1.0, previous = 1.0;
    float3 q = p / max(scale, 1e-6);
    uint s = uint(int(seed));
    [loop]
    for (uint i = 0; i < octaves; ++i) {
        float ridge = 1.0 - abs(gradientNoise(q, s + i * 7919u));
        ridge *= ridge;
        sum += weight * ridge * previous;
        total += weight;
        previous = ridge;
        weight *= 0.5;
        q = nextOctave(q);
    }
    return saturate(sum / total);
}

// (cells): cellular (Worley) noise, a random point in each cell of a grid scale meters across, moved from the cell's
// middle by up to jitter of a cell: the distance to the nearest point (x) and to the second nearest (y), in cells, and
// the nearest point's cell's own value from 0 to 1 (z). y - x is 0 on the border between two cells.
public float3 cellNoise(float3 p, float scale, float jitter, float seed) {
    float3 q = p / max(scale, 1e-6);
    int3 c = int3(floor(q));
    uint s = uint(int(seed));
    float first = 1e9, second = 1e9, value = 0.0;
    [loop]
    for (int i = 0; i < 27; ++i) {
        int3 cell = c + int3(i % 3 - 1, (i / 3) % 3 - 1, i / 9 - 1);
        float3 random = latticeValues(cell, s);
        float3 point = float3(cell) + 0.5 + (random - 0.5) * jitter;
        float d = length(q - point);
        if (d < first) {
            second = first;
            first = d;
            value = latticeValues(cell, s + 7919u).x;
        } else if (d < second) {
            second = d;
        }
    }
    return float3(first, second, value);
}

// (warp): p moved by up to amount along each axis, by three fractal gradient noises scale meters across: smoothly, so
// points near each other move alike.
public float3 warpPoint(float3 p, float amount, float scale, uint octaves, float seed) {
    uint s = uint(int(seed));
    return p + amount * float3(fractalSigned(p, scale, octaves, s), fractalSigned(p, scale, octaves, s + 101u),
                               fractalSigned(p, scale, octaves, s + 202u));
}

// The hit a material is evaluated at: what its surface functions read.
public struct SurfaceInput {
    public float3 p;          // the point in the shape's space, in meters as the Object's scale makes them: (position)
    public float footprint;   // the pixel's size on the surface, in meters: what picks a texture's mip
    public float3 n;          // the shape's normal there, before any :height bends it: (normal)
    public float cavity;      // (cavity): 0 open, toward 1 in corners, at the material's radius; 0 unless it reads it
    public float3 world;      // the point in the world: (height) is its y
    public float edge;        // (edge): 0 flat, toward 1 on convex edges
    public SurfaceUv uv;      // the primitive's UV, in meters
    public float jitter;      // from 0 to 1, different each pixel and frame: what turns the samples of a blur or grow
    public uint textures;     // descriptor heap index of the StructuredBuffer<uint> of the materials' textures
    public uint texturesOffset;  // where the material's own are in it, in the order its code numbers them, its volumes after
    public float displacement;   // (displacement): how much of its amplitude the shape's displace moved the surface, 0 to 1

    // The material's texture k, repeating every scale meters.
    public float3 textureColor(uint k, float scale) {
        StructuredBuffer<uint> list = ResourceDescriptorHeap[textures];
        return sampleTexture(list[texturesOffset + k], p, n, scale, footprint, uv);
    }

    // The material's texture k, read at the point at instead, projected along each axis of the shape's space.
    public float3 textureColorAt(uint k, float scale, float3 at) {
        StructuredBuffer<uint> list = ResourceDescriptorHeap[textures];
        return triplanar(list[texturesOffset + k], at, n, scale, footprint);
    }

    public float noise(float scale, uint octaves, float seed) { return fractalNoise(p, scale, octaves, 0.5, seed); }

    // Two directions along the surface, across n and each other.
    public float3 tangent(uint i) {
        float3 t = normalize(cross(n, abs(n.y) < 0.9 ? float3(0.0, 1.0, 0.0) : float3(1.0, 0.0, 0.0)));
        return i == 0 ? t : cross(n, t);
    }

    // How far apart a height is read to take its slope: a pixel's footprint, so a bump finer than a pixel fades rather
    // than glitter, and no less than a tenth of a millimeter.
    public float bumpStep() { return max(footprint, 1e-4); }

    // The same hit, a bump step along tangent i: where a material's :height is read again for its slope. The cavity,
    // edge and world point stay the hit's.
    public SurfaceInput along(uint i) {
        SurfaceInput s = this;
        s.p += tangent(i) * bumpStep();
        return s;
    }

    // The hit moved to the i-th of count samples over a disc radius meters across about it, on the surface: a spiral
    // (the golden angle) that covers the disc evenly whatever the count, turned by jitter.
    public SurfaceInput around(uint i, uint count, float radius) {
        float angle = (float(i) + jitter) * 2.39996323 + jitter * 6.2831853;
        float r = radius * sqrt((float(i) + 0.5) / float(count));
        SurfaceInput s = this;
        s.p += (tangent(0) * cos(angle) + tangent(1) * sin(angle)) * r;
        return s;
    }

    // normal bent by the slope of a height read here (h), and a bump step along each tangent (hu, hv): the surface as
    // the light would see it if it stood out by the height.
    public float3 bumped(float3 normal, float h, float hu, float hv) {
        float3 slope = ((hu - h) * tangent(0) + (hv - h) * tangent(1)) / bumpStep();
        return normalize(normal - slope);
    }
}

// What a material gives at a point.
public struct SurfaceValues {
    public float3 color;
    public float roughness;
    public float metallic;
    public float3 emission;
    public float3 normal;    // the shading normal, in the shape's space

    public static SurfaceValues none(SurfaceInput s) {
        SurfaceValues v;
        v.color = 1.0;
        v.roughness = 0.6;
        v.metallic = 0.0;
        v.emission = 0.0;
        v.normal = s.n;
        return v;
    }
}
