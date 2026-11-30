// Per-tile culling: one thread per 8x8 pixel tile walks the static Objects' BVH and the movable Objects' and lists
// the Objects whose boxes meet the tile's frustum, nearest box first (layout at kTileListStride in common/Shared.h).
// A tile keeps the listSize nearest; once its list is full, subtrees no nearer than its farthest are skipped.
// The frustum is four planes through the camera and the tile's edges, and a far plane at
// maxDistance along the view direction. A primary ray of the tile only ever enters the boxes of
// listed Objects, so marching it against the list alone steps no farther than against them all.

#include "common/Shared.h"

import sdf.core;

ConstantBuffer<TileConstants> g_pass : register(b0);
ConstantBuffer<FrameConstants> g_frame : register(b1);

// From the camera through a point on the screen in pixels, as the march pass makes its rays.
float3 screenRay(float2 pixel) {
    float2 uv = pixel * g_frame.invRenderSize;
    float2 ndc = float2(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0);
    float4 nearPoint = mul(g_frame.inverseViewProjection, float4(ndc, 1.0, 1.0));
    return nearPoint.xyz / nearPoint.w - g_frame.cameraPosition;
}

// Whether a box is at least partly on the inner side of a plane through the camera.
bool insidePlane(float3 normal, float3 lo, float3 hi) {
    float3 farthest = select(normal > 0.0, hi, lo);
    return dot(normal, farthest - g_frame.cameraPosition) >= 0.0;
}

// Whether a box meets the frustum: inside the four side planes, and nearer than the far plane.
bool inFrustum(float3 lo, float3 hi, float3 planes[4], float3 forward, float maxDistance) {
    if (dot(forward, select(forward > 0.0, lo, hi) - g_frame.cameraPosition) > maxDistance) return false;
    for (int i = 0; i < 4; ++i)
        if (!insidePlane(planes[i], lo, hi)) return false;
    return true;
}

// How far the camera is from a box; zero inside it.
float boxDistanceFromCamera(float3 lo, float3 hi) {
    return max(sdBox(g_frame.cameraPosition - (lo + hi) * 0.5, (hi - lo) * 0.5), 0.0);
}

// Adds an Object to the list of a tile, kept sorted by distance, nearest first. A full list (count == limit) drops
// its farthest for it, or leaves it out when it is no nearer.
void addTileObject(inout uint objects[kMaxTileObjects], inout float distances[kMaxTileObjects], inout uint count, uint limit,
                   uint object, float distance) {
    if (count == limit) {
        if (distance >= distances[count - 1]) return;
        --count;
    }
    uint at = count++;
    for (; at > 0 && distances[at - 1] > distance; --at) {
        objects[at] = objects[at - 1];
        distances[at] = distances[at - 1];
    }
    objects[at] = object;
    distances[at] = distance;
}

[shader("compute")]
[numthreads(8, 8, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    if (any(id.xy >= g_pass.tileCount)) return;

    float2 pixelMin = float2(id.xy * kTileSize);
    float2 pixelMax = min(pixelMin + float(kTileSize), g_frame.renderSize);
    float3 corners[4] = { screenRay(pixelMin), screenRay(float2(pixelMax.x, pixelMin.y)), screenRay(pixelMax),
                          screenRay(float2(pixelMin.x, pixelMax.y)) };
    float3 center = screenRay((pixelMin + pixelMax) * 0.5);
    float3 planes[4];
    for (int i = 0; i < 4; ++i) {
        float3 n = cross(corners[i], corners[(i + 1) % 4]);
        planes[i] = dot(n, center) < 0.0 ? -n : n;
    }
    // The view matrix's third row is the camera's +Z, which points backwards.
    float3 forward = -g_frame.view[2].xyz;

    // The Objects so far, sorted by the distance from the camera to their boxes.
    uint objects[kMaxTileObjects];
    float distances[kMaxTileObjects];
    // Unread, but Slang only sees conditionally written arrays as initialized after a plain write.
    objects[0] = 0;
    distances[0] = 0.0;
    uint count = 0;
    uint limit = clamp(g_pass.listSize, 1, kMaxTileObjects);
    bool truncated = false;

    // The static Objects' tree, then the movable Objects'. inMovable says which is walked.
    StructuredBuffer<GpuBvhNode> staticNodes = ResourceDescriptorHeap[g_frame.bvhNodesIndex];
    StructuredBuffer<GpuBvhNode> movableNodes = ResourceDescriptorHeap[g_frame.movableBvhNodesIndex];
    bool inMovable = g_frame.objectCount == 0;
    uint leaves = inMovable ? g_frame.movableObjectCount : g_frame.objectCount;
    uint stack[kBvhMaxDepth];
    uint stackSize = leaves > 0 ? 1 : 0;
    stack[0] = 0;
    while (true) {
        if (stackSize == 0) {
            if (inMovable || g_frame.movableObjectCount == 0) break;
            inMovable = true;
            leaves = g_frame.movableObjectCount;
            stack[stackSize++] = 0;
        }
        uint node = stack[--stackSize];
        GpuBvhNode n = inMovable ? movableNodes[node] : staticNodes[node];
        if (!inFrustum(n.min, n.max, planes, forward, g_pass.maxDistance)) continue;
        // A full list takes nothing farther than its farthest, so neither does anything in this box.
        float distance = boxDistanceFromCamera(n.min, n.max);
        if (count == limit && distance >= distances[count - 1]) {
            truncated = true;
            continue;
        }

        if (node < leaves - 1) {
            stack[stackSize++] = n.left;
            stack[stackSize++] = n.right;
            continue;
        }
        truncated = truncated || count == limit;
        addTileObject(objects, distances, count, limit, n.left, distance);
    }

    RWStructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.listsIndex];
    uint base = (id.y * g_pass.tileCount.x + id.x) * kTileListStride;
    lists[base] = count | (truncated ? kTileTruncated : 0);
    lists[base + 1] = asuint(0.0);
    for (uint i = 0; i < count; ++i) lists[base + kTileListHeader + i] = objects[i];
}
