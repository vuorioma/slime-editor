#pragma once

// Baked sun visibility (ENGINE.md): a dense world-space grid over the static Objects. Each voxel
// holds the soft sun shadow of a ray from its center through the static Objects, and their
// distance from it for ambient occlusion, baked by csBakeSunVisibility in shaders/march/march.slang. Shading traces the first
// kSunContactDistance of its shadow ray live (every Object, for contact detail), then reads the
// grid where that ray ends; movable Objects (Object::movable) get a live ray of their own.

#include "common/Shared.h"
#include "core/Scene.h"

#include <string>
#include <vector>

// Bump when the bake changes: older cache files are then baked again.
static constexpr uint32_t kSunVisibilityVersion = 2;
static constexpr float kSunVisibilityVoxelSize = 0.05f;
static constexpr float kSunContactDistance = 0.5f;
// Bytes per voxel: sun visibility, then AO distance (kAoBakeBelow and kAoBakeAbove in Shared.h).
static constexpr uint32_t kSunVisibilityChannels = 2;

struct SunVisibilityGrid {
    float3 origin;  // world-space corner
    float voxelSize = 0.0f;
    uint3 size;     // voxels per axis

    uint64_t VoxelCount() const { return (uint64_t)size.x * size.y * size.z; }
};

// The grid around bounds with a voxel to spare on every side.
SunVisibilityGrid SunVisibilityGridFor(const Aabb& bounds, float voxelSize);

// The box around the static Objects' shapes, those with finite bounds; empty (min > max) for none.
Aabb StaticBounds(const Scene& scene);

// Identifies a bake: the static Objects (their trees, by generated code, and world transforms), the
// sun direction, the voxel size and kSunVisibilityVersion.
uint64_t SunVisibilityKey(const Scene& scene, float3 sunDirection, float voxelSize);

struct SunVisibility {
    SunVisibilityGrid grid;
    std::vector<uint8_t> voxels;  // kSunVisibilityChannels per voxel, x fastest; sun 0 in shadow, 255 in full sun
};

// A header (magic, version, key, grid) and the voxels.
bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key);
// False, with the reason, when the file is missing, unreadable, or for another key or version.
bool ReadSunVisibility(const std::string& path, uint64_t key, SunVisibility& visibility, std::string& error);
