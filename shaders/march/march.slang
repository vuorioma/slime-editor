// Sphere traces the scene, one thread per pixel, and shades the hit.
//
// The scene is every Object in the objects buffer, each a shape from the generated `scene`
// module placed by its transform. A thread group is one tile: its primary rays step by the nearest
// Object in the tile's list (shaders/accel/tiles.slang), held in group shared memory. Shadow rays
// leave the tile's frustum: each walks the Object BVH once against its segment for a short list of
// its own (RayList), and occlusion samples search the BVH. Either way, Objects
// whose bounds are no nearer than the best so far are skipped. The sun shadow is traced live for its first stretch and read
// from baked sun visibility after that (sunShadow); ambient occlusion reads the static Objects'
// baked distance (ambientOcclusion). csBakeSunVisibility at the end bakes both.
// Shading follows sdf-demo's shader: sun and point lights with soft shadows, sky light with
// ambient occlusion, fog; plus PBR materials, blended by MaterialSet, textured triplanar. The
// sky is an HDR image: diffuse light from its spherical harmonics, reflections from its mips.

#include "common/Shared.h"

import scene;
import sdf.core;
import shade.brdf;

ConstantBuffer<MarchConstants> g_pass : register(b0);
ConstantBuffer<FrameConstants> g_frame : register(b1);

// --- Objects -------------------------------------------------------------------

float3 rotate(float4 q, float3 v) {
    return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v);
}

float3 rotateInverse(float4 q, float3 v) {
    return rotate(float4(-q.xyz, q.w), v);
}

GpuObject loadObject(uint index) {
    StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.objectsIndex];
    return objects[index];
}

float3 toLocal(GpuObject o, float3 p) {
    return rotateInverse(o.rotation, p - o.position) / o.scale;
}

float objectDistance(GpuObject o, float3 p) {
    return mapDist(o.shape, toLocal(o, p)) * o.scale;
}

float boxDistance(float3 p, float3 lo, float3 hi) {
    return sdBox(p - (lo + hi) * 0.5, (hi - lo) * 0.5);
}

// The nearest surface and the Object it belongs to (kInvalidIndex when there is none), from the
// Object BVH: the nearer child first, and boxes no nearer than the best so far skipped. A box
// contains its shapes, so it is never farther than them.
float sceneDistance(float3 p, out uint nearest) {
    float best = kSdfFar;
    nearest = kInvalidIndex;
    if (g_frame.objectCount == 0) return best;

    StructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[g_frame.bvhNodesIndex];
    uint leafStart = g_frame.objectCount - 1;
    // Children still to visit, with their box distances. One per level at most.
    uint stack[kBvhMaxDepth];
    float stackDistances[kBvhMaxDepth];
    // Unread, but Slang only sees conditionally written arrays as initialized after a plain write.
    stack[0] = 0;
    stackDistances[0] = 0.0;
    uint stackSize = 0;
    uint node = 0;
    while (true) {
        GpuBvhNode n = nodes[node];
        if (node >= leafStart) {
            float d = objectDistance(loadObject(n.left), p);
            if (d < best) {
                best = d;
                nearest = n.left;
            }
        } else {
            GpuBvhNode a = nodes[n.left];
            GpuBvhNode b = nodes[n.right];
            float da = boxDistance(p, a.min, a.max);
            float db = boxDistance(p, b.min, b.max);
            uint near = da <= db ? n.left : n.right;
            uint far = da <= db ? n.right : n.left;
            float dNear = min(da, db);
            float dFar = max(da, db);
            if (dFar < best) {
                stack[stackSize] = far;
                stackDistances[stackSize] = dFar;
                ++stackSize;
            }
            if (dNear < best) {
                node = near;
                continue;
            }
        }
        // The next waiting child that may still be nearer than the best.
        bool found = false;
        while (stackSize > 0 && !found) {
            --stackSize;
            found = stackDistances[stackSize] < best;
        }
        if (!found) break;
        node = stack[stackSize];
    }
    return best;
}

// --- Tile lists ------------------------------------------------------------------

// The tile's Objects and start depth, loaded by the group at the start of csMain. A count of
// kTileOverflow means the tile had too many and its rays use the BVH.
groupshared uint gs_tileCount;
groupshared float gs_tileStart;
groupshared uint gs_tileIndices[kMaxTileObjects];
groupshared GpuObject gs_tileObjects[kMaxTileObjects];

void loadTile(uint2 tile, uint thread) {
    StructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
    uint base = (tile.y * g_pass.tilesPerRow + tile.x) * kTileListStride;
    if (thread == 0) gs_tileStart = asfloat(lists[base + 1]);
    if ((g_pass.skip & kSkipTileLists) != 0) {
        gs_tileCount = kTileOverflow;
        return;
    }
    uint count = lists[base];
    if (thread == 0) gs_tileCount = count;
    if (count != kTileOverflow && thread < count) {
        uint index = lists[base + kTileListHeader + thread];
        gs_tileIndices[thread] = index;
        gs_tileObjects[thread] = loadObject(index);
    }
}

// sceneDistance for the tile's primary rays: only the Objects in its list.
float tileDistance(float3 p, out uint nearest) {
    if (gs_tileCount == kTileOverflow) return sceneDistance(p, nearest);
    float best = kSdfFar;
    nearest = kInvalidIndex;
    for (uint i = 0; i < gs_tileCount; ++i) {
        GpuObject o = gs_tileObjects[i];
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        float d = objectDistance(o, p);
        if (d < best) {
            best = d;
            nearest = gs_tileIndices[i];
        }
    }
    return best;
}

float sceneDistance(float3 p) {
    uint unused;
    return sceneDistance(p, unused);
}

// The nearest surface among the Objects in a list (StructuredBuffer<uint> of Object indices).
float listDistance(float3 p, uint listIndex, uint count) {
    StructuredBuffer<uint> list = ResourceDescriptorHeap[listIndex];
    float best = kSdfFar;
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(list[i]);
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        best = min(best, objectDistance(o, p));
    }
    return best;
}

// Which Objects a shadow ray sees.
static const uint kShadowAll = 0;
static const uint kShadowStatic = 1;   // the sun visibility bake
static const uint kShadowMovable = 2;  // live, on top of the baked sun visibility

float shadowDistance(float3 p, uint objects) {
    if (objects == kShadowStatic) return listDistance(p, g_frame.staticObjectsIndex, g_frame.staticObjectCount);
    if (objects == kShadowMovable) return listDistance(p, g_frame.movableObjectsIndex, g_frame.movableObjectCount);
    return sceneDistance(p);
}

// --- Shadow ray lists ------------------------------------------------------------

// The Objects one shadow ray can see, gathered when it starts so its steps don't search the BVH
// (or the static or movable list) again: those whose bounds come within reach of the ray's
// segment. A count of kRayListOverflow means there were too many, and the steps search as before.
static const uint kRayListMax = 16;
static const uint kRayListOverflow = 0xFFFFFFFF;

struct RayList {
    uint count;
    uint indices[kRayListMax];
};

// Whether the segment from origin along direction to tEnd passes through the box grown by reach.
bool segmentTouchesBox(float3 origin, float3 invDirection, float tEnd, float3 lo, float3 hi, float reach) {
    float3 t0 = (lo - reach - origin) * invDirection;
    float3 t1 = (hi + reach - origin) * invDirection;
    float3 near = min(t0, t1);
    float3 far = max(t0, t1);
    return max(max(max(near.x, near.y), near.z), 0.0) <= min(min(min(far.x, far.y), far.z), tEnd);
}

// False when the list overflows.
bool rayListAdd(inout RayList list, uint index) {
    if (list.count == kRayListMax) {
        list.count = kRayListOverflow;
        return false;
    }
    list.indices[list.count++] = index;
    return true;
}

// The BVH walked once against the segment: subtrees whose boxes it misses are skipped.
RayList gatherBvh(float3 origin, float3 invDirection, float tEnd, float reach) {
    RayList list;
    list.count = 0;
    list.indices[0] = 0;  // unread, as with the stack below
    if (g_frame.objectCount == 0) return list;

    StructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[g_frame.bvhNodesIndex];
    uint leafStart = g_frame.objectCount - 1;
    uint stack[kBvhMaxDepth];
    stack[0] = 0;
    uint stackSize = 0;
    uint node = 0;
    while (true) {
        GpuBvhNode n = nodes[node];
        if (segmentTouchesBox(origin, invDirection, tEnd, n.min, n.max, reach)) {
            if (node < leafStart) {
                stack[stackSize++] = n.right;
                node = n.left;
                continue;
            }
            if (!rayListAdd(list, n.left)) return list;
        }
        if (stackSize == 0) break;
        node = stack[--stackSize];
    }
    return list;
}

// A flat list of Objects (StructuredBuffer<uint> of Object indices) filtered against the segment.
RayList gatherList(float3 origin, float3 invDirection, float tEnd, float reach, uint listIndex, uint count) {
    RayList list;
    list.count = 0;
    list.indices[0] = 0;
    StructuredBuffer<uint> objects = ResourceDescriptorHeap[listIndex];
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(objects[i]);
        if (!segmentTouchesBox(origin, invDirection, tEnd, o.boundsCenter - o.boundsHalfSize, o.boundsCenter + o.boundsHalfSize, reach))
            continue;
        if (!rayListAdd(list, objects[i])) break;
    }
    return list;
}

RayList gatherShadowObjects(float3 origin, float3 direction, float tEnd, float reach, uint objects) {
    float3 invDirection = 1.0 / direction;
    if (objects == kShadowStatic)
        return gatherList(origin, invDirection, tEnd, reach, g_frame.staticObjectsIndex, g_frame.staticObjectCount);
    if (objects == kShadowMovable)
        return gatherList(origin, invDirection, tEnd, reach, g_frame.movableObjectsIndex, g_frame.movableObjectCount);
    return gatherBvh(origin, invDirection, tEnd, reach);
}

// shadowDistance through the ray's list.
float rayListDistance(float3 p, RayList list) {
    float best = kSdfFar;
    for (uint i = 0; i < list.count; ++i) {
        GpuObject o = loadObject(list.indices[i]);
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        best = min(best, objectDistance(o, p));
    }
    return best;
}

// Distances along the ray where it enters and leaves the scene bounds (enter > leave: it misses).
float2 sceneRange(float3 origin, float3 direction) {
    float3 inv = 1.0 / direction;
    float3 t0 = (g_frame.sceneMin - origin) * inv;
    float3 t1 = (g_frame.sceneMax - origin) * inv;
    float3 near = min(t0, t1);
    float3 far = max(t0, t1);
    return float2(max(max(near.x, near.y), near.z), min(min(far.x, far.y), far.z));
}

// --- Marching ------------------------------------------------------------------

struct Hit {
    bool hit;
    float t;
    uint steps;
};

// From tStart on: the tile's rays are free of surfaces before it (csTileDepth).
Hit march(float3 origin, float3 direction, float tStart) {
    float2 range = sceneRange(origin, direction);
    float t = max(max(range.x, 0.0), tStart);
    float tEnd = min(range.y, g_pass.maxDistance);

    Hit result;
    result.hit = false;
    result.steps = 0;
    for (uint i = 0; i < g_pass.maxSteps && t < tEnd; ++i) {
        result.steps = i + 1;
        uint unused;
        float d = tileDistance(origin + direction * t, unused);
        if (d < max(g_pass.hitEpsilon * t, 1e-4)) {
            result.hit = true;
            break;
        }
        t += d;
    }
    result.t = t;
    return result;
}

// Tetrahedral gradient of one Object's distance, taken in its local space and turned to world.
float3 objectNormal(GpuObject o, float3 local, float h) {
    const float2 k = float2(1, -1);
    float3 n = k.xyy * mapDist(o.shape, local + k.xyy * h) + k.yyx * mapDist(o.shape, local + k.yyx * h) +
               k.yxy * mapDist(o.shape, local + k.yxy * h) + k.xxx * mapDist(o.shape, local + k.xxx * h);
    return normalize(rotate(o.rotation, n));
}

// --- Lighting (ported from sdf-demo/sdf/SdfShader.cs) ----------------------------

// Soft shadow along direction up to tEnd through the chosen Objects; larger k gives sharper
// shadows. The penumbra estimate uses the previous step's distance as well (Inigo Quilez's improved
// soft shadows), and jitter (0..1 per pixel) offsets where the steps land, trading contour bands for
// fine grain. tOffset measures the penumbra as if the ray had started that much earlier.
float softShadow(float3 origin, float3 direction, float tEnd, float k, uint maxSteps, float maxStep, float jitter, uint objects,
                 float tOffset = 0.0) {
    // An Object farther than (tEnd + tOffset) / k from the whole ray never has k * h / travelled
    // below 1, so it cannot darken the penumbra and is left out.
    RayList list;
    list.count = kRayListOverflow;
    list.indices[0] = 0;
    if ((g_pass.skip & kSkipRayLists) == 0) {
        list = gatherShadowObjects(origin, direction, tEnd, (tEnd + tOffset) / k, objects);
        if (list.count == 0) return 1.0;
    }

    float result = 1.0;
    float t = 0.02 + 0.08 * jitter;
    float previousH = 1000.0;
    for (uint i = 0; i < maxSteps && t < tEnd; ++i) {
        float travelled = t + tOffset;
        float3 p = origin + direction * t;
        float h = list.count == kRayListOverflow ? shadowDistance(p, objects) : rayListDistance(p, list);
        float y = h * h / (2.0 * previousH);
        float d = sqrt(max(h * h - y * y, 0.0));
        result = min(result, k * d / max(travelled - y, 1e-4));
        if (result < 0.001) break;
        previousH = h;
        // Capped so the penumbra of thin shapes (beams, legs) is sampled.
        t += clamp(h, 0.02, maxStep);
    }
    result = saturate(result);
    return result * result * (3.0 - 2.0 * result);
}

// The static Objects' distance baked at a world point, within the AO channel's range. Outside the
// grid, the distance to it is a lower bound as well: the static Objects are inside it.
float bakedAoDistance(float3 p) {
    Texture3D<float2> baked = ResourceDescriptorHeap[g_frame.sunVisibilityIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    float encoded = baked.SampleLevel(samplerState, (p - g_frame.sunVisibilityOrigin) * g_frame.sunVisibilityScale, 0).y;
    float d = encoded * (kAoBakeAbove + kAoBakeBelow) - kAoBakeBelow;
    return max(d, boxDistance(p, g_frame.sunVisibilityOrigin, g_frame.sunVisibilityOrigin + 1.0 / g_frame.sunVisibilityScale));
}

// The static Objects from the bake and the movable ones live; without a bake, or with kSkipBakedAo,
// every Object live.
float ambientOcclusion(float3 p, float3 n) {
    bool baked = g_frame.sunVisibilityIndex != kInvalidIndex && (g_pass.skip & kSkipBakedAo) == 0;
    float occlusion = 0.0;
    float w = 1.0;
    for (int i = 1; i <= 3; ++i) {
        float h = 0.06 * float(i);
        float3 q = p + n * h;
        float d = baked ? min(bakedAoDistance(q), listDistance(q, g_frame.movableObjectsIndex, g_frame.movableObjectCount)) : sceneDistance(q);
        occlusion += (h - d) * w;
        w *= 0.6;
    }
    return saturate(1.0 - 2.0 * g_pass.aoStrength * occlusion);
}

// The sky texture's radiance towards direction, blurred more at higher lod. The equirectangular
// mapping matches SkyUv in src/core/SkyMap.cpp. Clamped, so blurred mips don't mix the zenith
// with the ground at the bottom edge.
float3 sky(float3 direction, float lod = 0.0) {
    Texture2D<float4> texture = ResourceDescriptorHeap[g_frame.skyIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    float2 uv = float2(atan2(direction.x, -direction.z) * 0.15915494 + 0.5, acos(clamp(direction.y, -1.0, 1.0)) * 0.31830989);
    return texture.SampleLevel(samplerState, uv, lod).rgb;
}

// Mirror reflection of the sky for a surface of the given roughness: rougher picks a blurrier mip.
float3 skyReflection(float3 direction, float roughness) {
    Texture2D<float4> texture = ResourceDescriptorHeap[g_frame.skyIndex];
    uint width, height, levels;
    texture.GetDimensions(0, width, height, levels);
    return sky(direction, roughness * float(levels - 3));
}

// Diffuse light from the whole sky onto a surface facing n (SkyIrradiance in src/core/SkyMap.h).
float3 skyIrradiance(float3 n) {
    float basis[9] = { 1.0, n.x, n.y, n.z, n.x * n.y, n.y * n.z, n.z * n.x, 3.0 * n.y * n.y - 1.0, n.z * n.z - n.x * n.x };
    float3 result = 0;
    for (int i = 0; i < 9; ++i) result += g_frame.skyIrradiance[i].rgb * basis[i];
    return max(result, 0.0);
}

// One point light: it fades to zero at its range, so out-of-range pixels skip the shadow ray.
float3 pointLight(GpuLight light, float3 p, float3 n, float3 v, Surface s, float jitter) {
    float3 toLight = light.position - p;
    float dist = length(toLight);
    if (dist > light.range) return 0;
    float3 l = toLight / dist;
    float3 reflected = evalBrdf(s, n, v, l);
    if (all(reflected <= 0.0)) return 0;

    float window = 1.0 - dist / light.range;
    float3 radiance = light.color * (window * window / (1.0 + 0.5 * dist * dist));
    float3 lit = reflected * radiance;
    // Too faint for a shadow to show: skip the shadow ray. Between 0.02 and 0.06 the shadow fades
    // in, so there is no seam where shadowing starts.
    float strength = max(radiance.r, max(radiance.g, radiance.b)) * saturate(dot(n, l));
    if (strength < 0.02 || light.bulbRadius < 0.0) return lit;
    // Stop well short of the bulb so its own surface doesn't darken the light.
    float shadow = softShadow(p + n * 0.002, l, dist - light.bulbRadius - 0.15, 8.0, 24, 0.4, jitter, kShadowAll);
    return lit * lerp(1.0, shadow, smoothstep(0.02, 0.06, strength));
}

// The static Objects' sun visibility baked at a world point (core/SunVisibility.h).
float bakedSunVisibility(float3 p) {
    Texture3D<float2> visibility = ResourceDescriptorHeap[g_frame.sunVisibilityIndex];
    SamplerState samplerState = SamplerDescriptorHeap[kSamplerLinearClamp];
    return visibility.SampleLevel(samplerState, (p - g_frame.sunVisibilityOrigin) * g_frame.sunVisibilityScale, 0).x;
}

// The sun's shadow at a surface point: the baked visibility of the static Objects there, and the
// movable Objects live. Without a bake, or with kSkipBakedSun, every Object live.
float sunShadow(float3 p, float3 n, float jitter) {
    float3 l = g_frame.sunDirection;
    float3 origin = p + n * 0.002;
    float tEnd = min(sceneRange(p, l).y, 20.0);
    if (g_frame.sunVisibilityIndex == kInvalidIndex || (g_pass.skip & kSkipBakedSun) != 0)
        return softShadow(origin, l, tEnd, 10.0, 40, 0.4, jitter, kShadowAll);

    // Where the static Objects shadow the point completely, the movable ones cannot change it.
    float shadow = bakedSunVisibility(origin);
    if (g_frame.movableObjectCount > 0 && shadow > 0.001)
        shadow = min(shadow, softShadow(origin, l, tEnd, 10.0, 40, 0.4, jitter, kShadowMovable));
    return shadow;
}

float3 shade(float3 p, float3 n, float3 v, Surface s, float jitter) {
    float3 color = s.emissive;

    float3 l = g_frame.sunDirection;
    // How much of the sun reaches the point: none on faces turned away from it.
    float sunVisibility = dot(n, l) > 0.0 ? 1.0 : 0.0;
    if (sunVisibility > 0.0 && (g_pass.skip & kSkipSunShadow) == 0 && g_frame.sunShadowStrength > 0.0)
        sunVisibility = sunShadow(p, n, jitter);
    sunVisibility = lerp(1.0, sunVisibility, g_frame.sunShadowStrength);
    color += evalBrdf(s, n, v, l) * g_frame.sunColor * sunVisibility;

    if ((g_pass.skip & kSkipPointLights) == 0) {
        StructuredBuffer<GpuLight> lights = ResourceDescriptorHeap[g_frame.lightsIndex];
        for (uint i = 0; i < g_frame.lightCount; ++i) color += pointLight(lights[i], p, n, v, s, jitter);
    }

    float ao = (g_pass.skip & kSkipAmbientOcclusion) == 0 ? ambientOcclusion(p, n) : 1.0;
    float ndv = saturate(dot(n, v));
    color += s.diffuseColor() * skyIrradiance(n) * ao;
    // The sky keeps a bright glow around the sun (ExtractSun only takes the sun itself out of it),
    // which ambient occlusion alone lets through walls: reflections towards the sun are shadowed like
    // the sun, over a wider cone the rougher the surface (its blurrier mip spreads the glow wider).
    float3 r = reflect(-v, n);
    float towardSun = pow(saturate(dot(r, l)), lerp(32.0, 2.0, s.roughness));
    float reflectionVisibility = lerp(1.0, sunVisibility, towardSun);
    color += skyReflection(r, s.roughness) * envBrdf(s, ndv) * ao * reflectionVisibility;
    return color;
}

// --- Materials -----------------------------------------------------------------------

// The hit's MaterialSet with slots mapped to the Object's material IDs.
MaterialSet surfaceMaterials(GpuObject o, float3 local) {
    MaterialSet slots;
    mapMaterial(o.shape, local, slots);
    StructuredBuffer<uint> table = ResourceDescriptorHeap[g_frame.objectMaterialsIndex];
    MaterialSet ids = MaterialSet.empty();
    for (uint i = 0; i < slots.count; ++i) ids.add(table[o.materialsOffset + slots.ids[i]], slots.weights[i]);
    ids.normalize();
    return ids;
}

// Triplanar: the texture projected along each local axis, blended by how much the normal faces it.
// footprint is the pixel's size on the surface in meters, which picks the mip level.
float3 triplanar(uint textureIndex, float3 p, float3 n, float textureScale, float footprint) {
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

Surface materialSurface(uint id, float3 localMeters, float3 localNormal, float footprint) {
    StructuredBuffer<GpuMaterial> materials = ResourceDescriptorHeap[g_frame.materialsIndex];
    GpuMaterial m = materials[id];
    Surface s;
    s.baseColor = m.baseColor;
    if (m.baseColorTexture != kInvalidIndex)
        s.baseColor *= triplanar(m.baseColorTexture, localMeters, localNormal, m.textureScale, footprint);
    s.metallic = m.metallic;
    s.roughness = m.roughness;
    s.emissive = m.emissive;
    return s;
}

// The MaterialSet's surfaces blended by weight: each material is sampled (textures included)
// and the sampled values blended, so textured materials blend correctly. A single material
// takes the fast path.
Surface blendedSurface(MaterialSet set, float3 localMeters, float3 localNormal, float footprint) {
    if (set.count == 1) return materialSurface(set.ids.x, localMeters, localNormal, footprint);
    Surface s = Surface.zero();
    float total = 0.0;
    for (uint i = 0; i < set.count; ++i) {
        if (set.weights[i] <= 1.0 / 256.0) continue;
        s.addWeighted(materialSurface(set.ids[i], localMeters, localNormal, footprint), set.weights[i]);
        total += set.weights[i];
    }
    s.baseColor /= total;
    s.metallic /= total;
    s.roughness /= total;
    s.emissive /= total;
    return s;
}

// A color for an ID, scattered so neighbouring IDs differ.
float3 idColor(uint id) {
    uint h = (id + 1) * 2654435761u;  // + 1 so ID 0 isn't black
    return float3((h >> 8) & 255, (h >> 16) & 255, (h >> 24) & 255) / 255.0;
}

float3 materialColor(MaterialSet set) {
    float3 color = 0;
    for (uint i = 0; i < set.count; ++i) color += set.weights[i] * idColor(set.ids[i]);
    return color;
}

// --- Upscaler inputs -----------------------------------------------------------------------

// Where a world point (w = 1) or direction (w = 0) lands on the render target, in pixels (+y down).
float2 projectToPixel(float4x4 viewProjection, float4 world) {
    float4 clip = mul(viewProjection, world);
    float2 ndc = clip.xy / clip.w;
    return float2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * g_frame.renderSize;
}

// Where the point was last frame minus where it is now, unjittered, in pixels (MotionVector in
// src/core/Camera.cpp). Directions (the sky) move with the camera's rotation only.
float2 motionVector(float4 previousWorld, float4 world) {
    return projectToPixel(g_frame.previousViewProjection, previousWorld) - projectToPixel(g_frame.unjitteredViewProjection, world);
}

// A local point of an Object placed as it was last frame.
float3 previousWorldPosition(uint object, float3 local) {
    StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.previousObjectsIndex];
    GpuObject o = objects[object];
    return o.position + rotate(o.rotation, local * o.scale);
}

float luminance(float3 c) {
    return dot(c, float3(0.2126, 0.7152, 0.0722));
}

// --- Entry points ------------------------------------------------------------------------

// The ray from the camera through a point on the render target in pixels, through its point on the
// near plane (depth 1 with reversed Z). viewProjection carries this frame's jitter, so the rays do too.
float3 pixelRay(float2 pixel) {
    float2 uv = pixel * g_frame.invRenderSize;
    float2 ndc = float2(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0);
    float4 nearPoint = mul(g_frame.inverseViewProjection, float4(ndc, 1.0, 1.0));
    return normalize(nearPoint.xyz / nearPoint.w - g_frame.cameraPosition);
}

// Tile depth: one thread per tile sphere traces a cone around the tile's pixel rays until it comes
// near a surface. Every pixel ray of the tile is free of the listed Objects up to that depth, so
// csMain starts them there, and listed Objects whose boxes lie wholly nearer than it are dropped:
// no ray reaches them from there on. The step: at depth t along the cone's axis a, a pixel ray u
// of the tile is at most t * |u - a| from the axis point, so its next s stays inside the axis
// point's free sphere of radius d while s <= d - t * |u - a|; |u - a| is largest at a corner pixel.
// The cone stops once that leaves less than half of d. With kSkipTileDepth the pass is not run.
static const uint kTileDepthMaxSteps = 16;

// tileDistance from the list in the buffer, for csTileDepth.
float bufferTileDistance(RWStructuredBuffer<uint> lists, uint base, uint count, float3 p) {
    if (count == kTileOverflow) return sceneDistance(p);
    float best = kSdfFar;
    for (uint i = 0; i < count; ++i) {
        GpuObject o = loadObject(lists[base + kTileListHeader + i]);
        if (sdBox(p - o.boundsCenter, o.boundsHalfSize) >= best) continue;
        best = min(best, objectDistance(o, p));
    }
    return best;
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csTileDepth(uint3 id : SV_DispatchThreadID) {
    uint tilesPerColumn = (uint(g_frame.renderSize.y) + kTileSize - 1) / kTileSize;
    if (id.x >= g_pass.tilesPerRow * tilesPerColumn) return;
    uint2 tile = uint2(id.x % g_pass.tilesPerRow, id.x / g_pass.tilesPerRow);
    RWStructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.tileListsIndex];
    uint base = id.x * kTileListStride;
    uint count = lists[base];

    // The tile's first and last pixel centers.
    float2 first = float2(tile * kTileSize) + 0.5;
    float2 last = min(first + float(kTileSize - 1), g_frame.renderSize - 0.5);
    float3 origin = g_frame.cameraPosition;
    float3 axis = pixelRay((first + last) * 0.5);
    float spread = max(max(length(pixelRay(first) - axis), length(pixelRay(last) - axis)),
                       max(length(pixelRay(float2(first.x, last.y)) - axis), length(pixelRay(float2(last.x, first.y)) - axis)));

    float t = 0.0;
    for (uint i = 0; i < kTileDepthMaxSteps && t < g_pass.maxDistance; ++i) {
        float d = bufferTileDistance(lists, base, count, origin + axis * t);
        float s = d - t * spread;
        if (s < 0.5 * d) break;
        t += s;
    }
    t = min(t, g_pass.maxDistance);
    lists[base + 1] = asuint(t);

    if (count == kTileOverflow) return;
    uint kept = 0;
    for (uint i = 0; i < count; ++i) {
        uint index = lists[base + kTileListHeader + i];
        GpuObject o = loadObject(index);
        // The box's farthest point from the camera; a ray is at least t from it once past t.
        if (length(abs(o.boundsCenter - origin) + o.boundsHalfSize) >= t) lists[base + kTileListHeader + kept++] = index;
    }
    lists[base] = kept;
}

// The color of a pixel's hit (nearest is kInvalidIndex on a miss: the sky) and its upscaler inputs.
void shadePixel(uint2 pixel, float3 direction, float t, uint nearest) {
    RWTexture2D<float4> colorOut = ResourceDescriptorHeap[g_pass.colorIndex];
    RWTexture2D<float> depthOut = ResourceDescriptorHeap[g_pass.depthIndex];
    RWTexture2D<float2> motionOut = ResourceDescriptorHeap[g_pass.motionVectorsIndex];
    RWTexture2D<float> reactiveOut = ResourceDescriptorHeap[g_pass.reactiveIndex];
    float3 origin = g_frame.cameraPosition;

    float3 color = sky(direction);
    float depth = 0.0;
    float2 motion = motionVector(float4(direction, 0.0), float4(direction, 0.0));
    float reactive = 0.0;
    if (nearest != kInvalidIndex) {
        float3 p = origin + direction * t;
        GpuObject o = loadObject(nearest);
        float3 local = toLocal(o, p);
        float3 n = objectNormal(o, local, max(g_pass.hitEpsilon * t, 1e-4) / o.scale);
        float3 localNormal = rotateInverse(o.rotation, n);
        MaterialSet materials = surfaceMaterials(o, local);
        float4 clip = mul(g_frame.viewProjection, float4(p, 1.0));
        depth = clip.z / clip.w;
        motion = motionVector(float4(previousWorldPosition(nearest, local), 1.0), float4(p, 1.0));

        if (g_pass.view == kViewNormals) {
            color = n * 0.5 + 0.5;
        } else if (g_pass.view == kViewMaterials) {
            color = materialColor(materials);
        } else if (g_pass.view == kViewObjects) {
            color = idColor(nearest);
        } else {
            float3 v = -direction;
            // The pixel's footprint grows with distance and with how obliquely the ray meets the surface.
            float footprint = t * g_frame.pixelSpreadAngle / sqrt(max(abs(dot(n, v)), 0.05));
            Surface s = blendedSurface(materials, local * o.scale, localNormal, footprint);
            // Interleaved gradient noise: a cheap per-pixel value in 0..1 for shadow jitter.
            float jitter = frac(52.9829189 * frac(dot(float2(pixel), float2(0.06711056, 0.00583715))));
            color = shade(p, n, v, s, jitter);
            // Fog takes on the sky's average light around the view direction, not the sky right
            // behind the surface: that would wash the sun's glow over everything seen near the sun.
            float fog = 1.0 - exp(-g_frame.fogDensity * t * t);
            color = lerp(color, skyIrradiance(direction) * 0.31830989, fog);
            // Emissive light has no stable shading to accumulate (the bulbs): tell the upscaler.
            reactive = saturate(luminance(s.emissive) * (1.0 - fog) / max(luminance(color), 1e-4));
        }
    }

    colorOut[pixel] = float4(color, 1.0);
    depthOut[pixel] = depth;
    motionOut[pixel] = motion;
    reactiveOut[pixel] = reactive;
}

[shader("compute")]
[numthreads(8, 8, 1)]
void csMain(uint3 id : SV_DispatchThreadID, uint3 group : SV_GroupID, uint thread : SV_GroupIndex) {
    loadTile(group.xy, thread);
    GroupMemoryBarrierWithGroupSync();
    if (any(id.xy >= uint2(g_frame.renderSize))) return;

    RWTexture2D<float> distanceOut = ResourceDescriptorHeap[g_pass.distanceIndex];
    RWTexture2D<uint> stepsOut = ResourceDescriptorHeap[g_pass.stepsIndex];

    float3 origin = g_frame.cameraPosition;
    float3 direction = pixelRay(float2(id.xy) + 0.5);
    Hit hit = march(origin, direction, gs_tileStart);
    // The Object hit is the nearest at the hit point.
    uint nearest = kInvalidIndex;
    if (hit.hit) tileDistance(origin + direction * hit.t, nearest);

    distanceOut[id.xy] = nearest != kInvalidIndex ? hit.t : asfloat(0x7F800000u);
    stepsOut[id.xy] = g_pass.view == kViewTileObjects ? min(gs_tileCount, kMaxTileObjects + 1) : hit.steps;
    shadePixel(id.xy, direction, hit.t, nearest);
}

// --- Sun visibility bake (core/SunVisibility.h) ---------------------------------------

// Tetrahedral gradient of the static Objects' distance.
float3 staticNormal(float3 p, float h) {
    const float2 k = float2(1, -1);
    return normalize(k.xyy * shadowDistance(p + k.xyy * h, kShadowStatic) + k.yyx * shadowDistance(p + k.yyx * h, kShadowStatic) +
                     k.yxy * shadowDistance(p + k.yxy * h, kShadowStatic) + k.xxx * shadowDistance(p + k.xxx * h, kShadowStatic));
}

// One thread per voxel, from slice sunBakeFirstSlice on: the soft sun shadow through the static
// Objects from the voxel's center, longer and finer than the live one. A voxel inside or touching an
// Object first moves out of it along the surface normal, so it sees what the nearest surface sees:
// shading reads the voxels at its surfaces. Moving out along the sun instead would carry a voxel
// at an Object's shaded side through to its sunlit side, lighting the floor next to the Object.
[shader("compute")]
[numthreads(8, 8, 1)]
void csBakeSunVisibility(uint3 id : SV_DispatchThreadID) {
    RWTexture3D<float2> output = ResourceDescriptorHeap[g_pass.sunBakeIndex];
    uint3 size;
    output.GetDimensions(size.x, size.y, size.z);
    uint3 voxel = uint3(id.xy, id.z + g_pass.sunBakeFirstSlice);
    if (any(voxel >= size)) return;

    float3 cell = 1.0 / (float3(size) * g_frame.sunVisibilityScale);
    float3 p = g_frame.sunVisibilityOrigin + (float3(voxel) + 0.5) * cell;
    float3 l = g_frame.sunDirection;
    float voxelSize = cell.x;
    float3 origin = p;
    for (uint i = 0; i < 32; ++i) {
        float d = shadowDistance(origin, kShadowStatic);
        if (d >= voxelSize) break;
        origin += staticNormal(origin, 0.25 * voxelSize) * max(voxelSize - d, 0.5 * voxelSize);
    }
    float tEnd = min(sceneRange(origin, l).y, 20.0);
    float sun = softShadow(origin, l, tEnd, 10.0, 96, 0.3, 0.5, kShadowStatic);
    float aoDistance = shadowDistance(p, kShadowStatic);
    output[voxel] = float2(sun, saturate((aoDistance + kAoBakeBelow) / (kAoBakeAbove + kAoBakeBelow)));
}
