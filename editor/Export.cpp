#include "Export.h"

#include "ShapeProbe.h"
#include "core/Gltf.h"

#include <meshoptimizer.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <exception>
#include <format>
#include <tuple>

namespace {

// Items alike, meshed once: the same shape with the same values.
std::string MeshKey(const ExportItem& item) {
    std::string key = item.shape.Path() + "|";
    for (const auto& [field, value] : item.params) {
        key += field + "=";
        for (uint32_t c = 0; c < value.count; ++c) key += std::format("{},", value.v[c]);
    }
    return key;
}

uint32_t Bits(float x) {
    uint32_t bits;
    memcpy(&bits, &x, sizeof(bits));
    return bits;
}

// A triangle's UVs: the shape's own where all three corners have one and they run on without a jump (a wrapped one,
// such as around a cylinder's side, unwrapped to the first corner's period); else a projection on the plane the
// triangle faces most.
void TriangleUvs(const float3 p[3], const SurfaceSample* s[3], float2 uv[3]) {
    bool mapped = s[0]->mapped && s[1]->mapped && s[2]->mapped;
    if (mapped) {
        for (int k = 0; k < 3; ++k) {
            uv[k] = s[k]->uv;
            if (k == 0) continue;
            if (s[k]->wrap.x > 0.0f) uv[k].x -= std::round((uv[k].x - uv[0].x) / s[k]->wrap.x) * s[k]->wrap.x;
            if (s[k]->wrap.y > 0.0f) uv[k].y -= std::round((uv[k].y - uv[0].y) / s[k]->wrap.y) * s[k]->wrap.y;
        }
        // Corners on different parts, or across a seam the wrap does not cover, jump: far apart in UV, near in space.
        for (int k = 0; k < 3 && mapped; ++k) {
            int j = (k + 1) % 3;
            float2 d = uv[k] - uv[j];
            float apart = std::sqrt(d.x * d.x + d.y * d.y);
            if (apart > 4.0f * Length(p[k] - p[j]) + 1e-4f) mapped = false;
        }
        if (mapped) return;
    }
    float3 n = Cross(p[1] - p[0], p[2] - p[0]);
    float3 a = {std::abs(n.x), std::abs(n.y), std::abs(n.z)};
    for (int k = 0; k < 3; ++k) {
        if (a.x >= a.y && a.x >= a.z) uv[k] = {p[k].z, p[k].y};
        else if (a.y >= a.z) uv[k] = {p[k].x, p[k].z};
        else uv[k] = {p[k].x, p[k].y};
    }
}

// Simplifies each primitive of mesh toward its share of the triangles options allow, its borders locked: where one slot
// meets another, and the UV seams, which split its vertices, are borders. Returns the triangles left.
size_t Simplify(GltfMesh& mesh, const ExportOptions& options) {
    size_t total = 0;
    for (const GltfPrimitive& primitive : mesh.primitives) total += primitive.indices.size() / 3;
    double keep = options.keep;
    if (options.triangles > 0 && total > options.triangles) keep = std::min(keep, (double)options.triangles / (double)total);
    size_t triangles = 0;
    for (GltfPrimitive& primitive : mesh.primitives) {
        size_t target = (size_t)((double)primitive.indices.size() * keep) / 3 * 3;
        if (keep < 1.0 && primitive.indices.size() > 3) {
            std::vector<uint32_t> simplified(primitive.indices.size());
            size_t count = meshopt_simplify(simplified.data(), primitive.indices.data(), primitive.indices.size(), &mesh.positions[0].x,
                                            mesh.positions.size(), sizeof(float3), target, options.error, meshopt_SimplifyLockBorder, nullptr);
            simplified.resize(count);
            primitive.indices = std::move(simplified);
        }
        triangles += primitive.indices.size() / 3;
    }
    // The vertices no triangle uses any longer go, the rest keep their order.
    std::vector<uint32_t> remap(mesh.positions.size(), UINT32_MAX);
    for (const GltfPrimitive& primitive : mesh.primitives)
        for (uint32_t index : primitive.indices) remap[index] = 0;
    uint32_t kept = 0;
    for (uint32_t& slot : remap)
        if (slot != UINT32_MAX) slot = kept++;
    if (kept == mesh.positions.size()) return triangles;
    auto compact = [&](auto& values) {
        if (values.size() != remap.size()) return;
        for (size_t v = 0; v < remap.size(); ++v)
            if (remap[v] != UINT32_MAX) values[remap[v]] = values[v];
        values.resize(kept);
    };
    compact(mesh.positions);
    compact(mesh.normals);
    compact(mesh.uvs);
    compact(mesh.colors);
    for (GltfMesh::Custom& custom : mesh.custom) compact(custom.values);
    for (GltfPrimitive& primitive : mesh.primitives)
        for (uint32_t& index : primitive.indices) index = remap[index];
    return triangles;
}

}  // namespace

ExportResult Export(const std::vector<ExportItem>& items, const MeshSettings& settings, const std::string& path, const MeshProgress& progress,
                    const ExportOptions& options) {
    ExportResult result;
    try {
        // The meshes to make: one per shape and values.
        std::map<std::string, size_t> meshOfKey;
        std::vector<size_t> itemOfMesh;  // the first item of each
        std::vector<Object> objects;
        for (size_t i = 0; i < items.size(); ++i) {
            auto [it, added] = meshOfKey.try_emplace(MeshKey(items[i]), objects.size());
            if (added) {
                itemOfMesh.push_back(i);
                objects.push_back(Object(items[i].name, items[i].shape, items[i].params, std::vector<uint32_t>{}));
            }
            result.meshOfItem.push_back(it->second);
            result.transforms.push_back(items[i].transform);
        }
        if (objects.empty()) {
            result.error = "nothing to export";
            return result;
        }
        ShapeProbe probe(objects);

        std::vector<GltfMesh> meshes;
        std::vector<size_t> meshTriangles;
        std::vector<GltfMaterial> materials;
        std::map<std::string, uint32_t> materialOf;  // by the shape's path and the slot's name
        for (uint32_t m = 0; m < objects.size(); ++m) {
            const ExportItem& item = items[itemOfMesh[m]];
            auto meshProgress = [&](float done) {
                if (progress) progress((m + done) / (float)objects.size());
            };
            TriangleMesh raw = MarchingCubes(
                probe.Bounds(m), settings, [&](const std::vector<float3>& points) { return probe.Distances(m, points); },
                [&](const BrickGrid& grid, const std::vector<uint32_t>& bricks) { return probe.BrickDistances(m, grid, bricks); }, meshProgress);
            std::vector<SurfaceSample> surface = probe.Surface(m, raw.positions);

            // Each slot's material: the one the file defines, with its textures' images, or the slot's colour. Made once per
            // file, for the slots a triangle is painted with.
            const std::vector<std::string>& slots = item.shape.MaterialSlots();
            size_t slotCount = std::max<size_t>(slots.size(), 1);
            std::vector<Material> slotMaterials(slotCount);
            std::vector<GltfMaterial> slotGltf(slotCount);
            for (size_t s = 0; s < slotCount; ++s) {
                std::string slot = s < slots.size() ? slots[s] : "default";
                if (const ShapeMaterial* defined = item.shape.DefinedMaterial(slot)) {
                    slotMaterials[s] = MaterialOf(slot, *defined);
                    auto file = [&](const char* key) {
                        auto it = defined->values.find(key);
                        return it != defined->values.end() ? it->second.file : std::string();
                    };
                    slotGltf[s].baseColorTexture = file("color");
                    slotGltf[s].ormTexture = file("orm");
                    slotGltf[s].normalTexture = file("normal");
                    slotGltf[s].emissiveTexture = file("emission");
                    continue;
                }
                slotMaterials[s].name = slot;
                slotMaterials[s].baseColor = {0.7f, 0.7f, 0.7f};
                auto color = item.colors.find(slot);
                if (color != item.colors.end()) slotMaterials[s].baseColor = color->second;
            }
            std::vector<float3> slotColor(slotCount);
            for (size_t s = 0; s < slotCount; ++s) slotColor[s] = slotMaterials[s].baseColor;
            auto slotMaterial = [&](size_t s) {
                const Material& m = slotMaterials[s];
                auto [it, added] = materialOf.try_emplace(item.shape.Path() + "|" + m.name, (uint32_t)materials.size());
                if (added) {
                    GltfMaterial g = slotGltf[s];
                    g.name = m.name;
                    g.baseColor = {m.baseColor.x, m.baseColor.y, m.baseColor.z, 1.0f};
                    g.metallic = m.metallic;
                    g.roughness = m.roughness;
                    g.emissive = m.emissive;
                    materials.push_back(std::move(g));
                }
                return it->second;
            };

            GltfMesh out;
            out.name = item.name;
            size_t groups = (slotCount + 3) / 4;
            out.custom.resize(groups);
            for (size_t g = 0; g < groups; ++g) out.custom[g].name = std::format("_SLOT_WEIGHTS{}", g);
            std::vector<int> primitiveOfSlot(slotCount, -1);
            // A corner of a triangle is an output vertex: the mesh's vertex with its slot and UV, made once.
            std::map<std::tuple<uint32_t, size_t, uint32_t, uint32_t>, uint32_t> vertexOf;
            for (size_t t = 0; t + 2 < raw.indices.size(); t += 3) {
                uint32_t v[3] = {raw.indices[t], raw.indices[t + 1], raw.indices[t + 2]};
                float3 p[3] = {raw.positions[v[0]], raw.positions[v[1]], raw.positions[v[2]]};
                const SurfaceSample* s[3] = {&surface[v[0]], &surface[v[1]], &surface[v[2]]};
                // The triangle's slot: the most weight at its corners.
                std::vector<float> weight(slotCount, 0.0f);
                for (const SurfaceSample* corner : s)
                    for (uint32_t k = 0; k < corner->slotCount; ++k)
                        if (corner->slots[k] < slotCount) weight[corner->slots[k]] += corner->weights[k];
                size_t slot = (size_t)(std::max_element(weight.begin(), weight.end()) - weight.begin());
                if (primitiveOfSlot[slot] < 0) {
                    primitiveOfSlot[slot] = (int)out.primitives.size();
                    out.primitives.push_back({slotMaterial(slot), {}});
                }
                // In repeats of the slot's textures, as the renderer reads them.
                float2 uv[3];
                TriangleUvs(p, s, uv);
                float scale = slotMaterials[slot].textureScale;
                for (float2& corner : uv) corner = {corner.x / scale, corner.y / scale};
                for (int k = 0; k < 3; ++k) {
                    auto [it, added] = vertexOf.try_emplace({v[k], slot, Bits(uv[k].x), Bits(uv[k].y)}, (uint32_t)out.positions.size());
                    if (added) {
                        out.positions.push_back(p[k]);
                        out.normals.push_back(s[k]->normal);
                        out.uvs.push_back(uv[k]);
                        std::vector<float> weights(groups * 4, 0.0f);
                        float3 color = {};
                        float total = 0.0f;
                        for (uint32_t j = 0; j < s[k]->slotCount; ++j) {
                            uint32_t id = s[k]->slots[j];
                            if (id >= slotCount) continue;
                            weights[id] += s[k]->weights[j];
                            color = color + slotColor[id] * s[k]->weights[j];
                            total += s[k]->weights[j];
                        }
                        if (total > 0.0f) color = color / total;
                        else color = slotColor[slot];
                        out.colors.push_back({color.x, color.y, color.z, 1.0f});
                        for (size_t g = 0; g < groups; ++g)
                            out.custom[g].values.push_back({weights[g * 4], weights[g * 4 + 1], weights[g * 4 + 2], weights[g * 4 + 3]});
                    }
                    out.primitives[primitiveOfSlot[slot]].indices.push_back(it->second);
                }
            }
            // The preview draws what is written: the simplified triangles, on the mesh's own vertices.
            size_t written = Simplify(out, options);
            TriangleMesh drawn;
            drawn.positions = out.positions;
            for (const GltfPrimitive& primitive : out.primitives) drawn.indices.insert(drawn.indices.end(), primitive.indices.begin(), primitive.indices.end());
            meshTriangles.push_back(written);
            meshes.push_back(std::move(out));
            result.meshes.push_back(std::move(drawn));
        }
        for (size_t i = 0; i < items.size(); ++i) result.triangles += meshTriangles[result.meshOfItem[i]];

        if (!path.empty()) {
            std::vector<GltfNode> nodes;
            for (size_t i = 0; i < items.size(); ++i) {
                const Transform& t = items[i].transform;
                nodes.push_back({items[i].name, (uint32_t)result.meshOfItem[i], t.position, t.rotation, t.scale});
            }
            WriteGlb(path, meshes, materials, nodes, result.error);
        }
    } catch (const std::exception& error) {
        result.error = error.what();
    }
    return result;
}
