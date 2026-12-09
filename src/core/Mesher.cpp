#include "core/Mesher.h"

#include "core/MarchingCubesTables.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>

namespace {

// Bricks the fine pass asks for at once.
constexpr size_t kBricksPerBatch = 4096;

}  // namespace

TriangleMesh MarchingCubes(const Aabb& bounds, const MeshSettings& settings, const PointDistances& points, const BrickDistances& bricks,
                           const MeshProgress& progress) {
    TriangleMesh mesh;
    if (!(bounds.min.x <= bounds.max.x && bounds.min.y <= bounds.max.y && bounds.min.z <= bounds.max.z)) return mesh;
    uint32_t cells = std::max(settings.cells, 1u);
    float voxel = std::max(settings.voxel, 1e-5f);
    float grow = settings.padding + voxel;
    float3 lo = bounds.min - float3{grow, grow, grow};
    float3 size = bounds.max - bounds.min + float3{2 * grow, 2 * grow, 2 * grow};
    float longest = std::max(size.x, std::max(size.y, size.z));
    if (longest / voxel > (float)settings.maxCells) voxel = longest / (float)settings.maxCells;

    // The grid: n cells along each axis, in bricks of cells.
    uint32_t n[3] = {(uint32_t)std::ceil(size.x / voxel), (uint32_t)std::ceil(size.y / voxel), (uint32_t)std::ceil(size.z / voxel)};
    uint32_t b[3];
    for (int a = 0; a < 3; ++a) {
        n[a] = std::max(n[a], 1u);
        b[a] = (n[a] + cells - 1) / cells;
        n[a] = b[a] * cells;
    }
    BrickGrid grid = {lo, voxel, cells};

    // The coarse pass: a brick is kept when the surface may cross it, its center no farther from the surface than
    // its corners are from its center (a little more, for distances that are not exact).
    std::vector<float3> centers;
    centers.reserve((size_t)b[0] * b[1] * b[2]);
    float half = 0.5f * cells * voxel;
    for (uint32_t z = 0; z < b[2]; ++z)
        for (uint32_t y = 0; y < b[1]; ++y)
            for (uint32_t x = 0; x < b[0]; ++x)
                centers.push_back(lo + float3{(x * cells + 0.5f * cells) * voxel, (y * cells + 0.5f * cells) * voxel, (z * cells + 0.5f * cells) * voxel});
    std::vector<float> coarse = points(centers);
    float reach = half * std::sqrt(3.0f) * 1.5f + voxel;
    std::vector<uint32_t> kept;
    for (uint32_t z = 0, i = 0; z < b[2]; ++z)
        for (uint32_t y = 0; y < b[1]; ++y)
            for (uint32_t x = 0; x < b[0]; ++x, ++i)
                if (std::abs(coarse[i]) <= reach) kept.insert(kept.end(), {x, y, z});

    // The fine pass, a batch of bricks at a time. A vertex is made once per grid edge: its key is the edge's lower
    // sample and its axis.
    uint32_t side = cells + 1;
    size_t perBrick = (size_t)side * side * side;
    uint64_t rowSamples = (uint64_t)n[0] + 1, sliceSamples = rowSamples * ((uint64_t)n[1] + 1);
    std::unordered_map<uint64_t, uint32_t> vertexOfEdge;
    size_t brickCount = kept.size() / 3;
    for (size_t first = 0; first < brickCount; first += kBricksPerBatch) {
        size_t count = std::min(kBricksPerBatch, brickCount - first);
        std::vector<uint32_t> batch(kept.begin() + (ptrdiff_t)(first * 3), kept.begin() + (ptrdiff_t)((first + count) * 3));
        std::vector<float> samples = bricks(grid, batch);
        for (size_t k = 0; k < count; ++k) {
            const float* s = samples.data() + k * perBrick;
            uint32_t bx = batch[k * 3], by = batch[k * 3 + 1], bz = batch[k * 3 + 2];
            auto at = [&](uint32_t x, uint32_t y, uint32_t z) { return s[((size_t)z * side + y) * side + x]; };
            for (uint32_t cz = 0; cz < cells; ++cz)
                for (uint32_t cy = 0; cy < cells; ++cy)
                    for (uint32_t cx = 0; cx < cells; ++cx) {
                        float value[8];
                        int cube = 0;
                        for (int c = 0; c < 8; ++c) {
                            value[c] = at(cx + kCubeCorners[c][0], cy + kCubeCorners[c][1], cz + kCubeCorners[c][2]);
                            if (value[c] <= 0.0f) cube |= 1 << c;
                        }
                        uint16_t edges = kCubeEdgeFlags[cube];
                        if (!edges) continue;
                        // The cell's corner in grid samples.
                        uint32_t gx = bx * cells + cx, gy = by * cells + cy, gz = bz * cells + cz;
                        uint32_t vertex[12] = {};
                        for (int e = 0; e < 12; ++e) {
                            if (!(edges & (1 << e))) continue;
                            int c0 = kCubeEdges[e][0], c1 = kCubeEdges[e][1];
                            // The edge from its lower corner, along the axis its corners differ on.
                            int axis = kCubeCorners[c0][0] != kCubeCorners[c1][0] ? 0 : kCubeCorners[c0][1] != kCubeCorners[c1][1] ? 1 : 2;
                            int lower = kCubeCorners[c0][axis] < kCubeCorners[c1][axis] ? c0 : c1;
                            uint64_t ex = gx + kCubeCorners[lower][0], ey = gy + kCubeCorners[lower][1], ez = gz + kCubeCorners[lower][2];
                            uint64_t key = ((ez * sliceSamples + ey * rowSamples + ex) * 3) + (uint64_t)axis;
                            auto [it, added] = vertexOfEdge.try_emplace(key, (uint32_t)mesh.positions.size());
                            if (added) {
                                // Where the distance is 0 between the edge's two samples, from the lower one.
                                int upper = lower == c0 ? c1 : c0;
                                float a = value[lower], d = value[upper];
                                float t = a == d ? 0.5f : std::clamp(a / (a - d), 0.0f, 1.0f);
                                float3 p = {(float)ex, (float)ey, (float)ez};
                                (&p.x)[axis] += t;
                                mesh.positions.push_back(lo + p * voxel);
                            }
                            vertex[e] = it->second;
                        }
                        // The table's triangles face the inside: reversed, they face out. Every one is kept, even of no
                        // area (two of its vertices on one sample), so that the mesh stays closed edge to edge.
                        for (int t = 0; t < 15 && kCubeTriangles[cube][t] >= 0; t += 3) {
                            uint32_t i0 = vertex[kCubeTriangles[cube][t]], i1 = vertex[kCubeTriangles[cube][t + 1]],
                                     i2 = vertex[kCubeTriangles[cube][t + 2]];
                            mesh.indices.insert(mesh.indices.end(), {i0, i2, i1});
                        }
                    }
        }
        if (progress) progress((float)(first + count) / (float)brickCount);
    }
    return mesh;
}
