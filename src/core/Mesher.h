#pragma once

// Meshes a signed distance field by marching cubes (core/MarchingCubesTables.h), sampled on a grid in bricks: a
// coarse pass asks for the distance at each brick's center, and only the bricks the surface may cross are sampled
// cell by cell, so a fine grid over a large shape stays within memory. Neighboring bricks share the samples on their
// common face, and a vertex on an edge two cells share is made once. Each triangle faces the way the distance grows,
// and the mesh is closed where the field's surface is (but at the grid's edges, where it is cut).
// The distances come from the caller (ShapeProbe asks the GPU): nothing here evaluates a shape.

#include "core/Aabb.h"
#include "core/Math.h"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

// A brick of a sampling grid: its samples are origin + (brick * cells + i) * voxel for i from 0 to cells on each
// axis, so neighbors share the samples on their common face.
struct BrickGrid {
    float3 origin;
    float voxel = 0.01f;
    uint32_t cells = 8;  // per brick, along each axis: (cells + 1)^3 samples
};

struct MeshSettings {
    float voxel = 0.005f;   // the cell's size, in the shape's meters
    float padding = 0.0f;   // added around the shape's box, besides a cell
    uint32_t cells = 8;     // per brick, along each axis
    // The most cells along the grid's longest side: a finer voxel is coarsened to this, so that a mistaken setting
    // does not ask for billions of samples.
    uint32_t maxCells = 4096;
};

struct TriangleMesh {
    std::vector<float3> positions;
    std::vector<uint32_t> indices;  // three a triangle
};

// The distance at each point.
using PointDistances = std::function<std::vector<float>(const std::vector<float3>& points)>;
// The distance at every sample of each brick listed (x, y, z per brick), brick by brick, x fastest.
using BrickDistances = std::function<std::vector<float>(const BrickGrid& grid, const std::vector<uint32_t>& bricks)>;
// Told how far along the meshing is, from 0 to 1.
using MeshProgress = std::function<void(float done)>;

// The surface (distance 0) of the field within bounds, grown by a cell and the padding.
TriangleMesh MarchingCubes(const Aabb& bounds, const MeshSettings& settings, const PointDistances& points, const BrickDistances& bricks,
                           const MeshProgress& progress = {});
