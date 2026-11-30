#pragma once

// Baked sun visibility: a dense world-space grid over the static Objects. Each voxel
// holds the soft sun shadow of a ray from its center through the static Objects, and their
// distance from it for ambient occlusion, baked by csBakeSunVisibility in slang/march/march.slang. Shading reads the
// grid at the surface point; dynamic Objects (Object::dynamic) get a live ray of their own.
//
// A scene with point lights that cast shadows bakes one more channel on the same grid, in a texture of its own: the
// soft shadow through the static Objects of the nearest such light in range (the one shading shadows, kShadowed-
// PointLights in march.slang), 1 where none is in range. Lights do not move, so the nearest one is fixed per voxel.
//
// A scene with transparent static Objects (Scene::ShadowTint) bakes a tint channel as well, four bytes a voxel: the
// color of the sun's light that the transparent Objects let through, and in the fourth byte the share of the point
// light channel's light. The sun and point light channels then hold the opaque Objects' shadows alone.

#include "common/Shared.h"
#include "core/Scene.h"

#include <string>
#include <vector>

// Bump when the bake changes: older cache files are then baked again.
static constexpr uint32_t kSunVisibilityVersion = 6;
static constexpr float kSunVisibilityVoxelSize = 0.05f;
// Bytes per voxel: sun visibility, then AO distance (kAoBakeBelow and kAoBakeAbove in Shared.h).
static constexpr uint32_t kSunVisibilityChannels = 2;
// The most a bake's sun and AO channels may take on the GPU (its cache file is a little smaller); larger scenes get
// coarser voxels. The point light and tint channels are not counted, so that baking them leaves the sun's voxels as
// fine as they were.
static constexpr uint32_t kSunTintChannels = 4;
static constexpr uint64_t kSunVisibilityMaxBytes = 512ull << 20;
// The most voxels along an axis: D3D12_REQ_TEXTURE3D_U_V_OR_W_DIMENSION.
static constexpr uint32_t kSunVisibilityMaxAxis = 2048;

struct SunVisibilityGrid {
    float3 origin;  // world-space corner
    float voxelSize = 0.0f;
    uint3 size;     // voxels per axis

    uint64_t VoxelCount() const { return (uint64_t)size.x * size.y * size.z; }
    uint64_t Bytes() const { return VoxelCount() * kSunVisibilityChannels; }
};

// The grid around bounds with a voxel to spare on every side.
SunVisibilityGrid SunVisibilityGridFor(const Aabb& bounds, float voxelSize);
// The same with voxelSize, or with the finest larger voxels whose grid takes at most maxBytes and has at most
// kSunVisibilityMaxAxis voxels along each axis.
SunVisibilityGrid SunVisibilityGridWithin(const Aabb& bounds, float voxelSize, uint64_t maxBytes);

// Identifies a bake: the static Objects (their shapes, by the text of the shape files and what they import, the
// values of their Params and their world transforms), the sun direction, the point lights that cast shadows (where
// they are, their range and bulb), the static Objects' shadow tints, the voxel size and kSunVisibilityVersion.
uint64_t SunVisibilityKey(const Scene& scene, float3 sunDirection, float voxelSize);

// Whether the scene bakes the point light channel: it has a point light that casts shadows.
bool BakesPointLights(const Scene& scene);
// Whether the scene bakes the tint channel: a static Object is transparent.
bool BakesTint(const Scene& scene);

struct SunVisibility {
    SunVisibilityGrid grid;
    std::vector<uint8_t> voxels;  // kSunVisibilityChannels per voxel, x fastest; sun 0 in shadow, 255 in full sun
    std::vector<uint8_t> lightVoxels;  // one per voxel, x fastest, the point light channel; empty when not baked
    std::vector<uint8_t> tintVoxels;   // kSunTintChannels per voxel, x fastest, the tint channel; empty when not baked
};

// A header (magic, version, key, grid), the voxels, and whether the point light channel follows, then it; the same for
// the tint channel.
bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key);
// False, with the reason, when the file is missing, unreadable, or for another key or version.
bool ReadSunVisibility(const std::string& path, uint64_t key, SunVisibility& visibility, std::string& error);
