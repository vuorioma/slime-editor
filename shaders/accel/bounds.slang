// The boxes of the Objects whose shapes are written in Slang: one thread per Object calls its shape's bounds
// function (mapBounds in the generated `scene` module) with the Object's Params and pose bound, and writes the box
// in the shape's space to the local bounds buffer and the box around it in the world into the Object's entry.
//
// It runs when the scene loads and after the values of a static Object's Params change, and the CPU reads the local
// boxes back for the Object BVH. For the movable Objects it runs every frame, after their transforms, values and
// bones are uploaded, so the frame's passes read boxes that are never a frame late; the CPU reads those back
// later, for the scene's bounds.

#include "common/Shared.h"

import scene;
import sdf;

ConstantBuffer<BoundsConstants> g_pass : register(b0);

float3 rotate(float4 q, float3 v) {
    return v + 2.0 * cross(q.xyz, cross(q.xyz, v) + q.w * v);
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    if (id.x >= g_pass.count) return;
    uint index = g_pass.first + id.x;
    RWStructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_pass.objectsIndex];
    GpuObject o = objects[index];
    // A shape built in C++ keeps the box the CPU gave it.
    if (o.shape < g_pass.firstFileShape) return;

    Pose pose = Pose.rest();
    if (o.poseOffset != kInvalidIndex) {
        pose.buffer = g_pass.posesIndex;
        pose.offset = o.poseOffset;
        pose.previousOffset = o.previousPoseOffset;
        pose.restOffset = o.restPoseOffset;
    }
    if (o.paramsOffset != kInvalidIndex) {
        pose.params = g_pass.paramsIndex;
        pose.paramsOffset = o.paramsOffset;
    }
    Aabb box = mapBounds(o.shape, pose);

    RWStructuredBuffer<GpuLocalBounds> local = ResourceDescriptorHeap[g_pass.localBoundsIndex];
    GpuLocalBounds bounds;
    bounds.lo = box.lo;
    bounds.pad0 = 0;
    bounds.hi = box.hi;
    bounds.pad1 = 0;
    local[index] = bounds;

    // The box around the local box turned and scaled into the world: each world axis takes the half sizes along
    // the rotated axes.
    float3 x = rotate(o.rotation, float3(1, 0, 0)), y = rotate(o.rotation, float3(0, 1, 0)), z = rotate(o.rotation, float3(0, 0, 1));
    float3 h = box.halfSize() * o.scale;
    objects[index].boundsCenter = o.position + rotate(o.rotation, box.center() * o.scale);
    objects[index].boundsHalfSize = abs(x) * h.x + abs(y) * h.y + abs(z) * h.z;
}
