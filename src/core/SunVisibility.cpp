#include "core/SunVisibility.h"

#include "core/SdfCodegen.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>

namespace {

constexpr char kSunFileMagic[4] = {'S', 'D', 'F', 'S'};

uint64_t Fnv1a(const void* data, size_t size, uint64_t hash) {
    auto bytes = (const uint8_t*)data;
    for (size_t i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 0x100000001B3ull;
    return hash;
}

template <class T>
uint64_t Hash(const T& value, uint64_t hash) {
    return Fnv1a(&value, sizeof(T), hash);
}

// A shape by its generated Slang: the same code, the same shape.
uint64_t HashShape(const Shape& shape, uint64_t hash) {
    SdfSlang slang = GenerateSdfSlang(shape);
    hash = Fnv1a(slang.type.data(), slang.type.size(), hash);
    return Fnv1a(slang.value.data(), slang.value.size(), hash);
}

}  // namespace

SunVisibilityGrid SunVisibilityGridFor(const Aabb& bounds, float voxelSize) {
    SunVisibilityGrid grid;
    grid.voxelSize = voxelSize;
    float3 pad = {voxelSize, voxelSize, voxelSize};
    grid.origin = bounds.min - pad;
    float3 extent = bounds.max - bounds.min + pad * 2.0f;
    auto voxels = [&](float s) { return std::max(1u, (uint32_t)std::ceil(s / voxelSize)); };
    grid.size = {voxels(extent.x), voxels(extent.y), voxels(extent.z)};
    return grid;
}

SunVisibilityGrid SunVisibilityGridWithin(const Aabb& bounds, float voxelSize, uint64_t maxBytes) {
    SunVisibilityGrid grid = SunVisibilityGridFor(bounds, voxelSize);
    // The voxel count goes with the inverse cube of their size: grow it by the cube root of the
    // excess, then by a little more until the padded, rounded-up grid fits.
    while (grid.Bytes() > maxBytes) {
        double excess = (double)grid.Bytes() / maxBytes;
        voxelSize *= std::max(1.001f, (float)std::cbrt(excess));
        grid = SunVisibilityGridFor(bounds, voxelSize);
    }
    return grid;
}

Aabb StaticBounds(const Scene& scene) {
    std::vector<Transform> world = scene.WorldTransforms();
    Aabb bounds = {{Aabb::kHuge, Aabb::kHuge, Aabb::kHuge}, {-Aabb::kHuge, -Aabb::kHuge, -Aabb::kHuge}};
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.shape || !object.visible || object.movable) continue;
        Aabb box = scene.WorldBounds(object, world[i]);
        if (box.IsFinite()) bounds = bounds.Union(box);
    }
    return bounds;
}

uint64_t SunVisibilityKey(const Scene& scene, float3 sunDirection, float voxelSize) {
    uint64_t hash = Hash(kSunVisibilityVersion, 0xCBF29CE484222325ull);
    hash = Hash(voxelSize, hash);
    hash = Hash(sunDirection, hash);
    // The shape files by their text, and the text of what they import.
    for (const ShapeModule& module : scene.ShapeModules()) hash = Fnv1a(module.source.data(), module.source.size(), hash);
    std::vector<Transform> world = scene.WorldTransforms();
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.shape || !object.visible || object.movable) continue;
        hash = HashShape(object.shape->shape, hash);
        if (object.shape->file) {
            hash = Hash(object.shape->index, hash);
            for (const auto& [name, value] : object.shape->params) hash = Hash(value, Fnv1a(name.data(), name.size(), hash));
        }
        hash = Hash(world[i].position, hash);
        hash = Hash(world[i].rotation, hash);
        hash = Hash(world[i].scale, hash);
    }
    return hash;
}

bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(kSunFileMagic, 4);
    out.write((const char*)&kSunVisibilityVersion, sizeof(kSunVisibilityVersion));
    out.write((const char*)&key, sizeof(key));
    out.write((const char*)&visibility.grid, sizeof(visibility.grid));
    out.write((const char*)visibility.voxels.data(), (std::streamsize)visibility.voxels.size());
    return (bool)out;
}

bool ReadSunVisibility(const std::string& path, uint64_t key, SunVisibility& visibility, std::string& error) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "no file";
        return false;
    }
    char magic[4];
    uint32_t version = 0;
    uint64_t fileKey = 0;
    SunVisibility result;
    if (!in.read(magic, 4) || !in.read((char*)&version, sizeof(version)) || !in.read((char*)&fileKey, sizeof(fileKey)) ||
        !in.read((char*)&result.grid, sizeof(result.grid)) || memcmp(magic, kSunFileMagic, 4) != 0) {
        error = "not a sun visibility file";
        return false;
    }
    if (version != kSunVisibilityVersion || fileKey != key) {
        error = "baked for another scene, sun or version";
        return false;
    }
    result.voxels.resize(result.grid.VoxelCount() * kSunVisibilityChannels);
    if (!in.read((char*)result.voxels.data(), (std::streamsize)result.voxels.size())) {
        error = "truncated";
        return false;
    }
    visibility = std::move(result);
    return true;
}
