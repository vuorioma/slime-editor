#include "core/SunVisibility.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <utility>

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

}  // namespace

uint3 SunVisibilityGrid::AtlasBricks() const {
    uint32_t count = std::max(brickCount, 1u);
    uint32_t row = kBakeAtlasBricks, slice = kBakeAtlasBricks * kBakeAtlasBricks;
    return {std::min(count, row), std::min((count + row - 1) / row, row), (count + slice - 1) / slice};
}

uint3 SunVisibilityGrid::AtlasSize() const {
    uint3 atlas = AtlasBricks();
    return {atlas.x * kBakeBrickSamples, atlas.y * kBakeBrickSamples, atlas.z * kBakeBrickSamples};
}

uint64_t SunVisibilityGrid::AtlasSamples() const {
    uint3 size = AtlasSize();
    return (uint64_t)size.x * size.y * size.z;
}

SunVisibilityGrid SunVisibilityGridFor(const Aabb& bounds, float voxelSize) {
    SunVisibilityGrid grid;
    grid.voxelSize = voxelSize;
    float3 pad = {voxelSize, voxelSize, voxelSize};
    grid.origin = bounds.min - pad;
    float3 extent = bounds.max - bounds.min + pad * 2.0f;
    auto bricks = [&](float s) { return std::max(1u, (uint32_t)std::ceil(s / (voxelSize * kBakeBrickCells))); };
    grid.bricks = {bricks(extent.x), bricks(extent.y), bricks(extent.z)};
    return grid;
}

SunVisibilityGrid SunVisibilityGridWithin(const Aabb& bounds, float voxelSize, uint64_t maxMapBytes) {
    SunVisibilityGrid grid = SunVisibilityGridFor(bounds, voxelSize);
    // The map's entries go with the inverse cube of the voxel size: grow it by the cube root of the excess, then by a
    // little more until the padded, rounded-up grid fits.
    while (grid.MapBytes() > maxMapBytes) {
        double excess = (double)grid.MapBytes() / maxMapBytes;
        voxelSize *= std::max(1.001f, (float)std::cbrt(excess));
        grid = SunVisibilityGridFor(bounds, voxelSize);
    }
    // And no axis longer than a 3D texture may be.
    while (std::max({grid.bricks.x, grid.bricks.y, grid.bricks.z}) > kSunVisibilityMaxAxis) {
        voxelSize *= std::max(1.001f, (float)std::max({grid.bricks.x, grid.bricks.y, grid.bricks.z}) / kSunVisibilityMaxAxis);
        grid = SunVisibilityGridFor(bounds, voxelSize);
    }
    return grid;
}

float CoarserSunVisibilityVoxelSize(const SunVisibilityGrid& grid, uint32_t bytesPerVoxel, uint64_t maxBytes) {
    // The map grows coarser too, so the atlases get what it leaves of the budget at least.
    double atlas = (double)grid.AtlasSamples() * bytesPerVoxel;
    double room = std::max((double)maxBytes - (double)grid.MapBytes(), (double)maxBytes / 2);
    return grid.voxelSize * std::max(1.05f, (float)std::sqrt(atlas / room) * 1.05f);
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
        if (!object.shape || !object.visible || object.dynamic) continue;
        hash = Hash(object.shapeIndex, hash);
        for (const auto& [name, value] : object.params) hash = Hash(value, Fnv1a(name.data(), name.size(), hash));
        hash = Hash(world[i].position, hash);
        hash = Hash(world[i].rotation, hash);
        hash = Hash(world[i].scale, hash);
        hash = Hash(scene.ShadowTint(object), hash);
        for (uint32_t id : object.materials) hash = Hash(scene.materials[id].emissive, hash);
    }
    for (const Light& light : scene.lights) {
        if (light.baked) {
            hash = Hash(light.type, hash);
            hash = Hash(light.position, hash);
            hash = Hash(light.direction, hash);
            hash = Hash(light.color, hash);
            hash = Hash(light.range, hash);
            hash = Hash(light.bulbRadius, hash);
            hash = Hash(light.castsShadows, hash);
            continue;
        }
    }
    return hash;
}

bool BakesEmitters(const Scene& scene) {
    for (const Object& object : scene.objects) {
        if (!object.shape || !object.visible || object.dynamic) continue;
        for (uint32_t id : object.materials) {
            float3 e = scene.materials[id].emissive;
            if (e.x > 0.0f || e.y > 0.0f || e.z > 0.0f) return true;
        }
    }
    return false;
}

std::vector<uint32_t> BakedLightSlots(const Scene& scene) {
    std::vector<const Light*> baked;
    for (const Light& light : scene.lights)
        if (light.baked && light.type == Light::Type::Point) baked.push_back(&light);
    std::vector<uint32_t> slots(baked.size(), kBakedSlotUnshadowed);
    // Brightest first: the light a scene shows most gets a slot, and the faintest go into the light channel.
    auto brightness = [](const Light& light) { return std::max({light.color.x, light.color.y, light.color.z}) * light.range * light.range; };
    std::vector<size_t> order;
    for (size_t i = 0; i < baked.size(); ++i)
        if (baked[i]->castsShadows) order.push_back(i);
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) { return brightness(*baked[a]) > brightness(*baked[b]); });
    for (size_t i : order) {
        bool taken[kBakedLightSlots] = {};
        for (size_t j = 0; j < baked.size(); ++j) {
            if (slots[j] >= kBakedLightSlots) continue;
            if (Length(baked[i]->position - baked[j]->position) < baked[i]->range + baked[j]->range) taken[slots[j]] = true;
        }
        slots[i] = kBakedSlotInLight;
        for (uint32_t slot = 0; slot < kBakedLightSlots; ++slot) {
            if (taken[slot]) continue;
            slots[i] = slot;
            break;
        }
    }
    return slots;
}

BakeChannels BakeChannelsFor(const Scene& scene, bool sun) {
    BakeChannels channels;
    channels.sun = sun;
    channels.tint = sun && BakesTint(scene);
    std::vector<uint32_t> slots = BakedLightSlots(scene);
    for (uint32_t slot : slots) {
        if (slot < kBakedLightSlots) channels.pointVisibility = true;
        if (slot == kBakedSlotInLight) channels.light = true;
    }
    for (const Light& light : scene.lights)
        if (light.baked && light.type == Light::Type::Directional && light.castsShadows) channels.directionalVisibility = true;
    channels.light = channels.light || BakesEmitters(scene);
    return channels;
}

bool BakesTint(const Scene& scene) {
    for (const Object& object : scene.objects) {
        if (!object.shape || !object.visible || object.dynamic) continue;
        float3 tint = scene.ShadowTint(object);
        if (tint.x > 0.0f || tint.y > 0.0f || tint.z > 0.0f) return true;
    }
    return false;
}

std::vector<GpuEmitterGroup> GroupEmitters(std::vector<GpuEmitter>& emitters) {
    auto luminance = [](float3 c) { return 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z; };
    std::erase_if(emitters, [&](const GpuEmitter& e) { return !(luminance(e.radiance) * e.area > 0.0f); });
    std::sort(emitters.begin(), emitters.end(), [](const GpuEmitter& a, const GpuEmitter& b) {
        if (a.group != b.group) return a.group < b.group;
        if (a.position.x != b.position.x) return a.position.x < b.position.x;
        if (a.position.y != b.position.y) return a.position.y < b.position.y;
        return a.position.z < b.position.z;
    });
    std::vector<GpuEmitterGroup> groups;
    for (size_t first = 0; first < emitters.size();) {
        size_t end = first;
        while (end < emitters.size() && emitters[end].group == emitters[first].group) ++end;
        GpuEmitterGroup group = {};
        group.first = (uint32_t)first;
        group.count = (uint32_t)(end - first);
        float3 center = {};
        float total = 0.0f;
        for (size_t i = first; i < end; ++i) {
            center = center + emitters[i].position;
            group.power = group.power + emitters[i].radiance * emitters[i].area;
            total += luminance(emitters[i].radiance) * emitters[i].area;
        }
        group.center = center / (float)(end - first);
        float running = 0.0f;
        for (size_t i = first; i < end; ++i) {
            GpuEmitter& e = emitters[i];
            group.radius = std::max(group.radius, Length(e.position - group.center) + std::sqrt(e.area));
            running += luminance(e.radiance) * e.area;
            e.cumulative = i + 1 == end ? 1.0f : running / total;
            e.group = (uint32_t)groups.size();
        }
        groups.push_back(group);
        first = end;
    }
    return groups;
}

bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(kSunFileMagic, 4);
    out.write((const char*)&kSunVisibilityVersion, sizeof(kSunVisibilityVersion));
    out.write((const char*)&key, sizeof(key));
    out.write((const char*)&visibility.grid, sizeof(visibility.grid));
    out.write((const char*)visibility.map.data(), (std::streamsize)(visibility.map.size() * sizeof(uint32_t)));
    uint8_t channels = (uint8_t)(visibility.voxels.size() / std::max<uint64_t>(visibility.grid.AtlasSamples(), 1));
    out.write((const char*)&channels, 1);
    out.write((const char*)visibility.voxels.data(), (std::streamsize)visibility.voxels.size());
    for (const std::vector<uint8_t>* channel : {&visibility.tintVoxels, &visibility.pointVisibilityVoxels, &visibility.directionalVisibilityVoxels,
                                                &visibility.bakedLightVoxels, &visibility.bakedDirectionVoxels}) {
        uint8_t baked = channel->empty() ? 0 : 1;
        out.write((const char*)&baked, 1);
        out.write((const char*)channel->data(), (std::streamsize)channel->size());
    }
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
        memcmp(magic, kSunFileMagic, 4) != 0) {
        error = "not a sun visibility file";
        return false;
    }
    if (version != kSunVisibilityVersion || fileKey != key) {
        error = "baked for another scene, sun or version";
        return false;
    }
    error = "truncated";
    if (!in.read((char*)&result.grid, sizeof(result.grid))) return false;
    const SunVisibilityGrid& grid = result.grid;
    if (grid.MapBytes() > kSunVisibilityMaxMapBytes || grid.AtlasSamples() > kSunVisibilityMaxBytes) {
        error = "not a sun visibility file";
        return false;
    }
    result.map.resize(grid.MapEntries());
    uint8_t channels = 0;
    if (!in.read((char*)result.map.data(), (std::streamsize)grid.MapBytes()) || !in.read((char*)&channels, 1)) return false;
    if (channels != SunVisibilityChannels(false) && channels != SunVisibilityChannels(true)) {
        error = "not a sun visibility file";
        return false;
    }
    result.voxels.resize(grid.AtlasSamples() * channels);
    if (!in.read((char*)result.voxels.data(), (std::streamsize)result.voxels.size())) return false;
    for (auto [channel, bytes] : {std::pair{&result.tintVoxels, kSunTintChannels}, std::pair{&result.pointVisibilityVoxels, kPointVisibilityBytes},
                                  std::pair{&result.directionalVisibilityVoxels, kDirectionalVisibilityBytes},
                                  std::pair{&result.bakedLightVoxels, kBakedLightBytes},
                                  std::pair{&result.bakedDirectionVoxels, kBakedDirectionBytes}}) {
        uint8_t baked = 0;
        if (!in.read((char*)&baked, 1)) return false;
        if (!baked) continue;
        channel->resize(grid.AtlasSamples() * bytes);
        if (!in.read((char*)channel->data(), (std::streamsize)channel->size())) return false;
    }
    error.clear();
    visibility = std::move(result);
    return true;
}
