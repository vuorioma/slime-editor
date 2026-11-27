#pragma once

// The Object BVH (TLAS): a linear BVH over Object boxes (Karras 2012). The renderer builds it on
// the GPU (shaders/accel/bvh.slang); this is the same build on the CPU, as a reference for tests,
// and the check run on the GPU's tree. Node layout in GpuBvhNode (shaders/common/Shared.h).

#include "common/Shared.h"
#include "core/Aabb.h"

#include <string>
#include <vector>

// 30-bit Morton code of a point in the unit cube, 10 bits per axis, x highest. Clamps to the cube.
uint32_t MortonCode(float3 unit);

// The box around the leaves' centers, in which Morton codes quantize them.
struct MortonFrame {
    float3 min;
    float3 scale;  // 1 / the box's size per axis, 0 on a flat axis
};
MortonFrame MortonFrameOf(const std::vector<Aabb>& leaves);

// One leaf per box (leaf i holds Object i), 2 * leaves - 1 nodes; empty for no leaves.
std::vector<GpuBvhNode> BuildBvh(const std::vector<Aabb>& leaves);

// Empty when nodes are a BVH over leaves: every node reached once from the root, every leaf box
// equal to its Object's box and every Object in one leaf, every box containing its children's, and
// no path deeper than kBvhMaxDepth. Otherwise one line per problem.
std::vector<std::string> ValidateBvh(const std::vector<GpuBvhNode>& nodes, const std::vector<Aabb>& leaves);
