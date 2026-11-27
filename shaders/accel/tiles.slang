// Per-tile culling: one thread per 8x8 pixel tile walks the Object BVH and lists the Objects whose
// boxes meet the tile's frustum, nearest box first (layout at kTileListStride in common/Shared.h).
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
    bool overflow = false;

    StructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[g_frame.bvhNodesIndex];
    uint leafStart = g_frame.objectCount - 1;
    uint stack[kBvhMaxDepth];
    uint stackSize = g_frame.objectCount > 0 ? 1 : 0;
    stack[0] = 0;
    while (stackSize > 0 && !overflow) {
        uint node = stack[--stackSize];
        GpuBvhNode n = nodes[node];
        bool inside = dot(forward, select(forward > 0.0, n.min, n.max) - g_frame.cameraPosition) <= g_pass.maxDistance;
        for (int i = 0; i < 4 && inside; ++i) inside = insidePlane(planes[i], n.min, n.max);
        if (!inside) continue;

        if (node < leafStart) {
            stack[stackSize++] = n.left;
            stack[stackSize++] = n.right;
            continue;
        }
        if (count == kMaxTileObjects) {
            overflow = true;
            break;
        }
        float distance = max(sdBox(g_frame.cameraPosition - (n.min + n.max) * 0.5, (n.max - n.min) * 0.5), 0.0);
        uint at = count++;
        for (; at > 0 && distances[at - 1] > distance; --at) {
            objects[at] = objects[at - 1];
            distances[at] = distances[at - 1];
        }
        objects[at] = n.left;
        distances[at] = distance;
    }

    RWStructuredBuffer<uint> lists = ResourceDescriptorHeap[g_pass.listsIndex];
    uint base = (id.y * g_pass.tileCount.x + id.x) * kTileListStride;
    lists[base] = overflow ? kTileOverflow : count;
    lists[base + 1] = asuint(0.0);
    for (uint i = 0; i < count && !overflow; ++i) lists[base + kTileListHeader + i] = objects[i];
}
