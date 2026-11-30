// Builds the Object BVH (TLAS) as a linear BVH (Karras 2012), the same tree as BuildBvh in
// src/core/Bvh.cpp. Node layout in GpuBvhNode (common/Shared.h). Passes, in order:
//
// The leaves are the first count Objects of the object table (the static ones), or the Objects of a list
// (leavesIndex: the movable ones).
//
// 1. csMortonCodes: a Morton code per Object box center. Padding up to a power of two sorts last.
// 2. csSortStep: one step of a bitonic sort of (code, Object) pairs, dispatched once per step.
//    Ties sort by Object, so the tree does not depend on thread timing.
// 3. csHierarchy: each internal node finds its range of keys and where it splits, and links its
//    children; each leaf takes its Object's box.
// 4. csRefit: one thread per leaf walks up; at each node the second child to arrive writes the
//    node's box and carries on, the first stops. Boxes written in this pass are read and written
//    with atomics, which are coherent across thread groups.

#include "common/Shared.h"

ConstantBuffer<BvhBuildConstants> g_pass : register(b0);
ConstantBuffer<FrameConstants> g_frame : register(b1);

// Spreads the low 10 bits of v so two zero bits follow each.
uint expandBits(uint v) {
    v = (v * 0x00010001u) & 0xFF0000FFu;
    v = (v * 0x00000101u) & 0x0F00F00Fu;
    v = (v * 0x00000011u) & 0xC30C30C3u;
    v = (v * 0x00000005u) & 0x49249249u;
    return v;
}

uint mortonCode(float3 unit) {
    uint3 q = uint3(clamp(unit * 1023.0, 0.0, 1023.0));
    return expandBits(q.x) << 2 | expandBits(q.y) << 1 | expandBits(q.z);
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csMortonCodes(uint3 id : SV_DispatchThreadID) {
    uint i = id.x;
    if (i >= g_pass.paddedCount) return;
    RWStructuredBuffer<uint> keys = ResourceDescriptorHeap[g_pass.keysIndex];
    RWStructuredBuffer<uint> values = ResourceDescriptorHeap[g_pass.valuesIndex];
    if (i < g_pass.count) {
        StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.objectsIndex];
        uint object = i;
        if (g_pass.leavesIndex != kInvalidIndex) {
            StructuredBuffer<uint> leaves = ResourceDescriptorHeap[g_pass.leavesIndex];
            object = leaves[i];
        }
        keys[i] = mortonCode((objects[object].boundsCenter - g_pass.centerMin) * g_pass.centerScale);
        values[i] = object;
    } else {
        keys[i] = 0xFFFFFFFF;
        values[i] = 0xFFFFFFFF;
    }
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csSortStep(uint3 id : SV_DispatchThreadID) {
    uint i = id.x;
    uint partner = i ^ g_pass.sortStride;
    if (i >= g_pass.paddedCount || partner <= i) return;
    RWStructuredBuffer<uint> keys = ResourceDescriptorHeap[g_pass.keysIndex];
    RWStructuredBuffer<uint> values = ResourceDescriptorHeap[g_pass.valuesIndex];
    uint2 a = uint2(keys[i], values[i]);
    uint2 b = uint2(keys[partner], values[partner]);
    bool ascending = (i & g_pass.sortBlock) == 0;
    bool greater = a.x > b.x || (a.x == b.x && a.y > b.y);
    if (greater == ascending) {
        keys[i] = b.x;
        values[i] = b.y;
        keys[partner] = a.x;
        values[partner] = a.y;
    }
}

// Length of the common prefix of the keys at sorted positions i and j, -1 when j is out of range.
// Equal codes are told apart by their positions.
int delta(RWStructuredBuffer<uint> keys, int i, int j) {
    if (j < 0 || j >= int(g_pass.count)) return -1;
    uint a = keys[i];
    uint b = keys[j];
    if (a == b) return 32 + (31 - int(firstbithigh(uint(i ^ j))));
    return 31 - int(firstbithigh(a ^ b));
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csHierarchy(uint3 id : SV_DispatchThreadID) {
    int i = int(id.x);
    uint count = g_pass.count;
    if (id.x >= count) return;
    RWStructuredBuffer<uint> keys = ResourceDescriptorHeap[g_pass.keysIndex];
    RWStructuredBuffer<uint> values = ResourceDescriptorHeap[g_pass.valuesIndex];
    RWStructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[g_pass.nodesIndex];
    RWStructuredBuffer<uint> parents = ResourceDescriptorHeap[g_pass.parentsIndex];
    RWStructuredBuffer<uint> counters = ResourceDescriptorHeap[g_pass.countersIndex];
    int leafStart = int(count) - 1;

    // Leaf i: the box of the Object sorted to position i.
    StructuredBuffer<GpuObject> objects = ResourceDescriptorHeap[g_frame.objectsIndex];
    uint object = values[i];
    GpuObject o = objects[object];
    GpuBvhNode leaf;
    leaf.min = o.boundsCenter - o.boundsHalfSize;
    leaf.left = object;
    leaf.max = o.boundsCenter + o.boundsHalfSize;
    leaf.right = kInvalidIndex;
    nodes[leafStart + i] = leaf;
    if (i == 0) parents[0] = kInvalidIndex;
    if (i >= leafStart) return;

    // Internal node i: its range runs from i in direction d to j (InternalChildren in core/Bvh.cpp).
    int d = delta(keys, i, i + 1) > delta(keys, i, i - 1) ? 1 : -1;
    int deltaMin = delta(keys, i, i - d);
    int lengthMax = 2;
    while (delta(keys, i, i + lengthMax * d) > deltaMin) lengthMax *= 2;
    int length = 0;
    for (int t = lengthMax / 2; t >= 1; t /= 2)
        if (delta(keys, i, i + (length + t) * d) > deltaMin) length += t;
    int j = i + length * d;

    int deltaNode = delta(keys, i, j);
    int split = 0;
    int t = length;
    do {
        t = (t + 1) / 2;
        if (delta(keys, i, i + (split + t) * d) > deltaNode) split += t;
    } while (t > 1);
    int gamma = i + split * d + min(d, 0);

    uint left = min(i, j) == gamma ? uint(leafStart + gamma) : uint(gamma);
    uint right = max(i, j) == gamma + 1 ? uint(leafStart + gamma + 1) : uint(gamma + 1);
    nodes[i].left = left;
    nodes[i].right = right;
    parents[left] = uint(i);
    parents[right] = uint(i);
    counters[i] = 0;
}

// Byte offsets of a node's boxes in the raw view (GpuBvhNode).
static const uint kNodeBytes = 32;
static const uint kNodeMin = 0;
static const uint kNodeMax = 16;

float3 loadCoherent(RWByteAddressBuffer buffer, uint address) {
    uint3 v;
    buffer.InterlockedOr(address, 0, v.x);
    buffer.InterlockedOr(address + 4, 0, v.y);
    buffer.InterlockedOr(address + 8, 0, v.z);
    return asfloat(v);
}

void storeCoherent(RWByteAddressBuffer buffer, uint address, float3 value) {
    uint unused;
    buffer.InterlockedExchange(address, asuint(value.x), unused);
    buffer.InterlockedExchange(address + 4, asuint(value.y), unused);
    buffer.InterlockedExchange(address + 8, asuint(value.z), unused);
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csRefit(uint3 id : SV_DispatchThreadID) {
    uint count = g_pass.count;
    if (id.x >= count) return;
    // Children were linked by csHierarchy, so plain loads see them; boxes need the raw view.
    RWStructuredBuffer<GpuBvhNode> nodes = ResourceDescriptorHeap[g_pass.nodesIndex];
    RWByteAddressBuffer boxes = ResourceDescriptorHeap[g_pass.nodesRawIndex];
    RWStructuredBuffer<uint> parents = ResourceDescriptorHeap[g_pass.parentsIndex];
    RWStructuredBuffer<uint> counters = ResourceDescriptorHeap[g_pass.countersIndex];

    uint node = parents[count - 1 + id.x];
    while (node != kInvalidIndex) {
        // This thread's box writes land before its arrival is counted.
        DeviceMemoryBarrier();
        uint arrived;
        InterlockedAdd(counters[node], 1, arrived);
        if (arrived == 0) return;  // the other child's thread finishes this node
        DeviceMemoryBarrier();

        GpuBvhNode n = nodes[node];
        uint a = n.left * kNodeBytes;
        uint b = n.right * kNodeBytes;
        uint at = node * kNodeBytes;
        storeCoherent(boxes, at + kNodeMin, min(loadCoherent(boxes, a + kNodeMin), loadCoherent(boxes, b + kNodeMin)));
        storeCoherent(boxes, at + kNodeMax, max(loadCoherent(boxes, a + kNodeMax), loadCoherent(boxes, b + kNodeMax)));
        node = parents[node];
    }
}
