#pragma once

// Baked sun visibility: a world-space grid over the static Objects. Each sample holds the soft sun shadow of a ray from
// it through the static Objects, and their distance from it for ambient occlusion, baked by csBakeSunVisibility in
// slang/march/march.slang. Shading reads the grid at the surface point; dynamic Objects (Object::dynamic) get a live
// ray of their own.
//
// The grid is kept in bricks of kBakeBrickCells cells a side (Shared.h). Shading reads only the samples near the static
// Objects' surfaces, and most of a scene's bricks have none: open air, where every sample is in the sun and beyond the
// AO distance's range, or deep inside an Object. Those are an entry in the brick map alone (kBakeOutside, kBakeInside);
// the others keep their kBakeBrickSamples samples a side in atlases. csClassifyBakeBricks sorts the bricks first, and
// the budget then decides the voxel size from how many keep their samples.
//
// A scene with point lights that cast shadows bakes one more channel, in an atlas of its own: the soft shadow through
// the static Objects of the nearest such light in range (the one shading shadows, kShadowedPointLights in
// march.slang), 1 where none is in range. Lights do not move, so the nearest one is fixed per sample.
//
// A scene with transparent static Objects (Scene::ShadowTint) bakes a tint channel as well, four bytes a sample: the
// color of the sun's light that the transparent Objects let through, and in the fourth byte the share of the point
// light channel's light. The sun and point light channels then hold the opaque Objects' shadows alone. The AO
// distance is the opaque Objects' in any case, and a sample inside a transparent Object is in the open: an Object in a
// glass case is lit through the glass.

#include "common/Shared.h"
#include "core/Scene.h"

#include <string>
#include <vector>

// Bump when the bake changes: older cache files are then baked again.
static constexpr uint32_t kSunVisibilityVersion = 11;
static constexpr float kSunVisibilityVoxelSize = 0.05f;
// Bytes per sample: sun visibility, then AO distance (kAoBakeBelow and kAoBakeAbove in Shared.h).
static constexpr uint32_t kSunVisibilityChannels = 2;
// And of the point light channel and the tint channel, when baked.
static constexpr uint32_t kSunLightChannels = 1;
static constexpr uint32_t kSunTintChannels = 4;
// The most a bake may take on the GPU, the brick map and every channel's atlas counted; scenes with more surface get
// coarser voxels. So a scene that bakes point lights and tint has coarser voxels than one that bakes the sun alone.
static constexpr uint64_t kSunVisibilityMaxBytes = 512ull << 20;
// Of which the brick map at most: its entries go with the scene's volume, not its surface.
static constexpr uint64_t kSunVisibilityMaxMapBytes = 64ull << 20;
// The most bricks along an axis of the map: D3D12_REQ_TEXTURE3D_U_V_OR_W_DIMENSION.
static constexpr uint32_t kSunVisibilityMaxAxis = 2048;

// The bytes a sample takes in every channel a bake has.
constexpr uint32_t SunVisibilityBytesPerVoxel(bool lights, bool tint) {
    return kSunVisibilityChannels + (lights ? kSunLightChannels : 0) + (tint ? kSunTintChannels : 0);
}

struct SunVisibilityGrid {
    float3 origin;  // the first sample's world position
    float voxelSize = 0.0f;  // between neighboring samples
    uint3 bricks;   // per axis, kBakeBrickCells cells each: bricks * kBakeBrickCells + 1 samples
    uint32_t brickCount = 0;  // bricks that keep their samples, in the atlases

    uint64_t MapEntries() const { return (uint64_t)bricks.x * bricks.y * bricks.z; }
    uint64_t MapBytes() const { return MapEntries() * 4; }
    // The atlases' size in bricks, slot s at (s % kBakeAtlasBricks, s / kBakeAtlasBricks % kBakeAtlasBricks,
    // s / kBakeAtlasBricks^2); a brick at least, so the atlases exist with no brick to hold.
    uint3 AtlasBricks() const;
    uint3 AtlasSize() const;  // in samples
    uint64_t AtlasSamples() const;
    // The map's and the atlases' bytes, bytesPerVoxel a sample (SunVisibilityBytesPerVoxel).
    uint64_t Bytes(uint32_t bytesPerVoxel) const { return MapBytes() + AtlasSamples() * bytesPerVoxel; }
};

// The grid around bounds with a voxel to spare on every side, no brick kept yet.
SunVisibilityGrid SunVisibilityGridFor(const Aabb& bounds, float voxelSize);
// The same with voxelSize, or with the finest larger voxels whose brick map takes at most maxMapBytes and has at most
// kSunVisibilityMaxAxis bricks along each axis.
SunVisibilityGrid SunVisibilityGridWithin(const Aabb& bounds, float voxelSize, uint64_t maxMapBytes = kSunVisibilityMaxMapBytes);
// For a grid whose bricks were counted (brickCount) and take more than maxBytes: a larger voxel size whose bricks should
// fit. The bricks are near surfaces, so their count goes with the inverse square of the voxel size.
float CoarserSunVisibilityVoxelSize(const SunVisibilityGrid& grid, uint32_t bytesPerVoxel, uint64_t maxBytes = kSunVisibilityMaxBytes);

// Identifies a bake: the static Objects (their shapes, by the text of the shape files and what they import, the
// values of their Params and their world transforms), the sun direction, the point lights that cast shadows (where
// they are, their range and bulb), the static Objects' shadow tints, the voxel size asked for and
// kSunVisibilityVersion. The voxel size the budget allows is the bake's own, kept in its file.
uint64_t SunVisibilityKey(const Scene& scene, float3 sunDirection, float voxelSize);

// Whether the scene bakes the point light channel: it has a point light that casts shadows.
bool BakesPointLights(const Scene& scene);
// Whether the scene bakes the tint channel: a static Object is transparent.
bool BakesTint(const Scene& scene);

struct SunVisibility {
    SunVisibilityGrid grid;
    std::vector<uint32_t> map;  // a brick map entry per brick, x fastest
    // The atlases, over grid.AtlasSize(), x fastest: kSunVisibilityChannels a sample (sun 0 in shadow, 255 in full
    // sun), the point light channel's one, empty when not baked, and the tint channel's kSunTintChannels, likewise.
    std::vector<uint8_t> voxels;
    std::vector<uint8_t> lightVoxels;
    std::vector<uint8_t> tintVoxels;
};

// A header (magic, version, key, grid), the brick map, the sun atlas, and whether the point light channel's atlas
// follows, then it; the same for the tint channel.
bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key);
// False, with the reason, when the file is missing, unreadable, or for another key or version.
bool ReadSunVisibility(const std::string& path, uint64_t key, SunVisibility& visibility, std::string& error);
