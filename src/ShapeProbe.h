#pragma once

// Asks the GPU what shapes are, apart from the renderer, for export and tools: the shape files become modules,
// reflection lays out their Params, the generated scene module calls them, and a compute pass runs it at the points
// asked for and reads the values back. It has a D3D12 device of its own, so it runs beside a running renderer or
// with none. Bones are at rest. tests/GpuShapes.h does the same for the tests, with motion and parts besides.

#include "core/Aabb.h"
#include "core/Mesher.h"
#include "core/Scene.h"

#include <cstdint>
#include <memory>
#include <vector>

// What a shape's surface is at a point: the distance's gradient (normalized), the material slots that paint it with
// their weights (the heaviest first), and its UV where the part it is on has one (SurfaceUv in slang/sdf/core.slang).
struct SurfaceSample {
    float distance = 0;
    float3 normal;
    uint32_t slots[4] = {};
    float weights[4] = {};
    uint32_t slotCount = 0;
    float2 uv;
    float2 wrap;  // the UV's period along u and v where it wraps around (a cylinder's side), 0 where it does not
    bool mapped = false;
};

class ShapeProbe {
public:
    // Compiles the shapes of objects, each with the values of its Params (their transforms are not used: every
    // question is in a shape's own space). Throws std::runtime_error when there is no D3D12 device, ShapeError or
    // ShaderError when the shapes do not compile.
    explicit ShapeProbe(std::vector<Object> objects);
    ~ShapeProbe();

    // The box object's shape's bounds function gives; of a shape in parts, the box around its parts' boxes.
    Aabb Bounds(uint32_t object);
    // The distance at each point.
    std::vector<float> Distances(uint32_t object, const std::vector<float3>& points);
    // The distance at every sample of each brick listed (its place in the grid: x, y, z per brick), brick by brick,
    // each in x-fastest order: (cells + 1)^3 values a brick (BrickGrid in core/Mesher.h).
    std::vector<float> BrickDistances(uint32_t object, const BrickGrid& grid, const std::vector<uint32_t>& bricks);
    // The surface at each point.
    std::vector<SurfaceSample> Surface(uint32_t object, const std::vector<float3>& points);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
