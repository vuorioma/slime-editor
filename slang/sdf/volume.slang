// Volumes: tileable 3D textures of a continuous field from 0 to 1 (content/volumes/, src/Volume.h), evened out when
// they load so that a share c of every volume's texels lies above 1 - c. A shape moves its surface by one
// (displacedByVolume, Slime's displace), and the material at a hit reads how much it moved there, (displacement); a
// material can also paint by one itself (surfaceVolume, Slime's (volume)).

#include "common/Shared.h"

import sdf.core;
import sdf.surface;

// A volume, as a field of a shape's Params: C++ binds a Volume field named volume_<name> to the volume <name>, as it
// binds a Bone to a joint, so a new or changed volume compiles nothing.
public struct Volume {
    public uint texture;  // descriptor heap index of its Texture3D<float>
    public uint blocks;   // and of its StructuredBuffer<GpuVolumeBlock> (common/Shared.h)
}

// The seed's turn and move: a rotation and a point of the tile, from a hash of it. Seed 0 neither turns nor moves.
float3x3 seedTurn(uint seed) {
    if (seed == 0) return float3x3(1, 0, 0, 0, 1, 0, 0, 0, 1);
    // A rotation picked evenly among all rotations (Shoemake): a unit quaternion from three values.
    float3 u = latticeValues(int3(17, 29, 43), seed);
    float a = sqrt(1.0 - u.x), b = sqrt(u.x);
    float4 q = float4(a * sin(6.2831853 * u.y), a * cos(6.2831853 * u.y), b * sin(6.2831853 * u.z), b * cos(6.2831853 * u.z));
    float x = q.x, y = q.y, z = q.z, w = q.w;
    return float3x3(1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w),
                    2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w),
                    2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y));
}
float3 seedMove(uint seed) { return seed == 0 ? float3(0.0) : latticeValues(int3(5, 11, 23), seed); }

// The point in the volume's repeats: p over scale, turned and moved by seed.
public float3 volumePoint(float3 p, float scale, float seed) {
    uint s = uint(int(seed));
    return mul(seedTurn(s), p / max(scale, 1e-6)) + seedMove(s);
}

// The weights of the four texels about a point a fraction t past the second, for a cubic B-spline, and their slopes.
float4 splineWeights(float t) {
    float s = 1.0 - t;
    return float4(s * s * s, 3.0 * t * t * t - 6.0 * t * t + 4.0, -3.0 * t * t * t + 3.0 * t * t + 3.0 * t + 1.0, t * t * t) / 6.0;
}
float4 splineSlopes(float t) {
    float s = 1.0 - t;
    return float4(-0.5 * s * s, 1.5 * t * t - 2.0 * t, -1.5 * t * t + t + 0.5, 0.5 * t * t);
}

// The mask at p (the shape's meters) and its gradient there (yzw): the field, repeating every scale meters, turned and
// moved by seed, thresholded so that coverage of it is masked, rising smoothly over softness of its values. The field
// is the 4x4x4 texels about p blended by a cubic B-spline, whose value and gradient are smooth across texels, so the
// relief shows no facets and its edges no straight runs, and which softens the field by about a texel; the gradient is
// the blend's own. The tile wraps on every side. From the finest level always, so that a shape is the same from every
// view.
public float4 volumeMaskAndGradient(Volume v, float3 p, float scale, float seed, float coverage, float softness) {
    uint s = uint(int(seed));
    float3x3 turn = seedTurn(s);
    Texture3D<float> texture = ResourceDescriptorHeap[NonUniformResourceIndex(v.texture)];
    uint w, h, d;
    texture.GetDimensions(w, h, d);
    int3 size = int3(w, h, d);
    float3 x = (mul(turn, p / max(scale, 1e-6)) + seedMove(s)) * float3(size) - 0.5;
    float3 cell = floor(x);
    float3 f = x - cell;
    float4 wx = splineWeights(f.x), wy = splineWeights(f.y), wz = splineWeights(f.z);
    float4 sx = splineSlopes(f.x), sy = splineSlopes(f.y), sz = splineSlopes(f.z);
    int3 first = ((int3(cell) - 1) % size + size) % size;
    int4 xs = (first.x + int4(0, 1, 2, 3)) % size.x;
    float field = 0.0;
    float3 gradient = 0.0;
    [loop]
    for (uint k = 0; k < 4; ++k) {
        int z = (first.z + int(k)) % size.z;
        [unroll]
        for (uint j = 0; j < 4; ++j) {
            int y = (first.y + int(j)) % size.y;
            float4 row = float4(texture.Load(int4(xs.x, y, z, 0)), texture.Load(int4(xs.y, y, z, 0)), texture.Load(int4(xs.z, y, z, 0)),
                                texture.Load(int4(xs.w, y, z, 0)));
            float along = dot(row, wx);
            field += wy[j] * wz[k] * along;
            gradient += float3(wy[j] * wz[k] * dot(row, sx), sy[j] * wz[k] * along, wy[j] * sz[k] * along);
        }
    }
    // In the shape's space: back through the turn, per meter.
    gradient = mul(transpose(turn), gradient * float3(size)) / max(scale, 1e-6);
    float width = max(softness, 1e-3);
    float u = saturate((field - (1.0 - coverage - 0.5 * width)) / width);
    return float4(u * u * (3.0 - 2.0 * u), gradient * (6.0 * u * (1.0 - u) / width));
}

// The mask alone, differentiable: its derivative is the gradient volumeMaskAndGradient gives, of the same texels.
[Differentiable]
public float volumeMask(no_diff Volume v, float3 p, no_diff float scale, no_diff float seed, no_diff float coverage, no_diff float softness) {
    float4 m = no_diff(volumeMaskAndGradient(v, p, scale, seed, coverage, softness));
    return m.x + dot(m.yzw, p - detach(p));
}

// How fast the mask can change anywhere within reach of p (x, per meter), and that reach (y, meters): kVolumeReach
// texels, over which the block p is in holds (GpuVolumeBlock). 0 where the field there stays clear of the band the mask
// rises over: bare metal, a pit's floor.
public float2 volumeMaskSlope(Volume v, float3 p, float scale, float seed, float coverage, float softness) {
    Texture3D<float> texture = ResourceDescriptorHeap[NonUniformResourceIndex(v.texture)];
    uint w, h, d;
    texture.GetDimensions(w, h, d);
    int3 size = int3(w, h, d);
    int3 count = max(size / int(kVolumeBlock), 1);
    int3 texel = ((int3(floor(volumePoint(p, scale, seed) * float3(size))) % size) + size) % size;
    int3 b = texel / (size / count);
    StructuredBuffer<GpuVolumeBlock> blocks = ResourceDescriptorHeap[NonUniformResourceIndex(v.blocks)];
    GpuVolumeBlock block = blocks[(b.z * count.y + b.y) * count.x + b.x];
    float width = max(softness, 1e-3);
    float lo = 1.0 - coverage - 0.5 * width;
    float reach = float(kVolumeReach) * max(scale, 1e-6) / float(max(w, max(h, d)));
    if (block.hi < lo || block.lo > lo + width) return float2(0.0, reach);
    return float2(block.slope / max(scale, 1e-6) * 1.5 / width, reach);
}

// r's surface moved out along its normal by amplitude times the mask at p; below 0, carved in: the surface where
// g = d - amplitude * mask is 0.
//
// Outside it, the distance is a strict underestimate: g over the most its slope can be within reach of p, 1 plus
// |amplitude| times how fast the mask can change there (volumeMaskSlope), and no more than that reach; or the distance
// to the band the surface can be in, d less amplitude or 0, whichever is larger. So the march never steps past the
// surface, goes at full speed where the mask is flat about p (bare metal, a pit's floor), and slows by the field's own
// steepness near a wall. Near steep walls the distance is much less than the true distance, so the march does not take a
// distance below a pixel's size as a hit: an Object of a shape that displaces by a volume has GpuObject.refineHits, and
// the march finds its surface where the distance's sign changes (march in slang/march/march.slang). Inside, g over the
// same, whose sign is what the march reads. Its normal is the gradient of g, by automatic differentiation (ShapeCalls),
// as the distance has creases a finite difference would see.
//
// The volume is read only in a shell about the band, half the amplitude wider on each side; outside it, the distance to
// the band is the distance. The value a material reads (SdfSample) reads the mask wherever the hit is.
[Differentiable]
public R displacedByVolume<R : ISdfValue>(R r, float3 p, no_diff Volume v, no_diff float amplitude, no_diff float coverage,
                                          no_diff float softness, no_diff float scale, no_diff float seed) {
    float d = r.distance();
    float nearest = d - max(amplitude, 0.0), farthest = d - min(amplitude, 0.0);
    float margin = abs(amplitude) * 0.5;
    bool inside = nearest <= margin && farthest >= -margin;
    if (!inside && !R.carriesSurface()) return r.withDistance(nearest > 0.0 ? nearest : farthest);
    float4 m = no_diff(volumeMaskAndGradient(v, p, scale, seed, coverage, softness));
    if (!inside) return r.withDistance(nearest > 0.0 ? nearest : farthest).withDisplacement(m.x);
    float2 slope = no_diff(volumeMaskSlope(v, p, scale, seed, coverage, softness));
    float mask = m.x + dot(m.yzw, p - detach(p));
    float g = (d - amplitude * mask) / (1.0 + abs(amplitude) * slope.x);
    return r.withDistance(g > 0.0 ? max(nearest, min(g, slope.y)) : g).withDisplacement(m.x);
}

// (volume name ...) in a material: the material's volume k (in its list of textures, after its textures) at the point
// at, its level picked by the pixel's footprint as a texture's, so a far surface does not shimmer; thresholded as
// volumeMask thresholds it.
public float surfaceVolume(SurfaceInput s, uint k, float3 at, float scale, float seed, float coverage, float softness) {
    StructuredBuffer<uint> list = ResourceDescriptorHeap[s.textures];
    Texture3D<float> t = ResourceDescriptorHeap[NonUniformResourceIndex(list[s.texturesOffset + k])];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearWrap];
    uint w, h, d;
    t.GetDimensions(w, h, d);
    float lod = log2(max(s.footprint / max(scale, 1e-6) * float(w), 1e-6));
    float field = t.SampleLevel(samplerState, volumePoint(at, scale, seed), lod);
    float width = max(softness, 1e-3);
    return smoothstep(1.0 - coverage - 0.5 * width, 1.0 - coverage + 0.5 * width, field);
}
