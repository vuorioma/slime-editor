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
// The channels, each in an atlas of its own and baked only when the scene needs it (BakeChannels):
// - The AO distance, always, with the sun visibility beside it when the scene has a sun.
// - Tint, with a sun and transparent static Objects (Scene::ShadowTint): the color of the sun's light that they let
//   through, the sun visibility then holding the opaque Objects' shadow alone. The AO distance is the opaque Objects' in
//   any case, and a sample inside a transparent Object is in the open: an Object in a glass case is lit through the glass.
// - Point visibility, with baked point lights (Light::baked) that cast shadows: four slots, and each such light's shadow
//   through the static Objects in its slot (BakedLightSlots). Lights whose ranges overlap get different slots, so no
//   sample needs two lights in one.
// - Directional visibility, with a baked directional light that casts shadows; a scene has one at most.
// - Light, with emissive static Objects or baked point lights that found no slot: the light reaching each sample from
//   them, as a color (R11G11B10 float) and its main direction (RGB10A2: where most of it comes from, as a vector as
//   long as the share that comes from there). The emissive Objects' surfaces are found in patches (csFindEmitters,
//   GpuEmitter), and each sample sends kEmitterRays (march.slang) rays to patches picked by how much light they could
//   bring it.
// The sun and the baked lights with a visibility are shaded from it, as live lights are: their highlights are exact,
// and dynamic Objects shadow them with a live ray of their own. Live point lights may move, so nothing of theirs is
// baked.

#include "common/Shared.h"
#include "core/Scene.h"

#include <string>
#include <vector>

// Bump when the bake changes: older cache files are then baked again.
static constexpr uint32_t kSunVisibilityVersion = 21;
static constexpr float kSunVisibilityVoxelSize = 0.05f;
// Bytes per sample of the first atlas: sun visibility, then AO distance (kAoBakeBelow and kAoBakeAbove in Shared.h);
// the AO distance alone without a sun.
constexpr uint32_t SunVisibilityChannels(bool sun) { return sun ? 2 : 1; }
// And of the tint channel, the visibility channels, and the light channel (its color, then its direction).
static constexpr uint32_t kSunTintChannels = 4;
static constexpr uint32_t kPointVisibilityBytes = 4;  // kBakedLightSlots
static constexpr uint32_t kDirectionalVisibilityBytes = 1;
static constexpr uint32_t kBakedLightBytes = 4;
static constexpr uint32_t kBakedDirectionBytes = 4;
// The most emitter patches a bake finds; past that, the rest light nothing.
static constexpr uint32_t kMaxEmitters = 1u << 18;
// The most a bake may take on the GPU, the brick map and every channel's atlas counted; scenes with more surface get
// coarser voxels. So a scene that bakes light and tint has coarser voxels than one that bakes the sun alone.
static constexpr uint64_t kSunVisibilityMaxBytes = 512ull << 20;
// Of which the brick map at most: its entries go with the scene's volume, not its surface.
static constexpr uint64_t kSunVisibilityMaxMapBytes = 64ull << 20;
// The most bricks along an axis of the map: D3D12_REQ_TEXTURE3D_U_V_OR_W_DIMENSION.
static constexpr uint32_t kSunVisibilityMaxAxis = 2048;

// The channels a bake has, beside the first atlas.
struct BakeChannels {
    bool sun = false;
    bool tint = false;
    bool pointVisibility = false;
    bool directionalVisibility = false;
    bool light = false;

    // The bytes a sample takes in all of them.
    uint32_t BytesPerVoxel() const {
        return SunVisibilityChannels(sun) + (tint ? kSunTintChannels : 0) + (pointVisibility ? kPointVisibilityBytes : 0) +
               (directionalVisibility ? kDirectionalVisibilityBytes : 0) + (light ? kBakedLightBytes + kBakedDirectionBytes : 0);
    }
};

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
    // The map's and the atlases' bytes, bytesPerVoxel a sample (BakeChannels::BytesPerVoxel).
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
// values of their Params, their world transforms and their materials' light), the sun direction, the baked lights
// (all of them), the static Objects' shadow tints, the voxel size asked for and kSunVisibilityVersion. The voxel size
// the budget allows is the bake's own, kept in its file.
uint64_t SunVisibilityKey(const Scene& scene, float3 sunDirection, float voxelSize);

// The slot of each baked point light (in the order of scene.lights) in the point visibility channel: kBakedLightSlots
// slots, given brightest first, each light the lowest one no light whose range overlaps its own has. A light that
// casts no shadow needs none (kBakedSlotUnshadowed); one that finds none free is baked into the light channel instead
// (kBakedSlotInLight).
std::vector<uint32_t> BakedLightSlots(const Scene& scene);
// The channels the scene bakes, with a sun or without.
BakeChannels BakeChannelsFor(const Scene& scene, bool sun);
// Whether a static Object with an emissive material is in the scene, whose surfaces csFindEmitters finds.
bool BakesEmitters(const Scene& scene);
// Whether a static Object is transparent, for the tint channel.
bool BakesTint(const Scene& scene);

struct SunVisibility {
    SunVisibilityGrid grid;
    std::vector<uint32_t> map;  // a brick map entry per brick, x fastest
    // The atlases, over grid.AtlasSize(), x fastest: SunVisibilityChannels a sample (sun 0 in shadow, 255 in full
    // sun; AO distance), and each other channel's bytes a sample, empty when not baked.
    std::vector<uint8_t> voxels;
    std::vector<uint8_t> tintVoxels;
    std::vector<uint8_t> pointVisibilityVoxels;
    std::vector<uint8_t> directionalVisibilityVoxels;
    std::vector<uint8_t> bakedLightVoxels;  // the light channel's color
    std::vector<uint8_t> bakedDirectionVoxels;  // and its direction
};

// Groups the patches csFindEmitters found, each one's group the Object entry it is on: sorts them by entry (and by
// position, so a bake comes out the same however the GPU ordered them), drops the ones that give no light, sets each
// one's group to its group's index and its cumulative share of the group's power, and returns the groups.
std::vector<GpuEmitterGroup> GroupEmitters(std::vector<GpuEmitter>& emitters);

// A header (magic, version, key, grid), the brick map, the first atlas's bytes a sample and the atlas, and whether the
// tint channel's atlas follows, then it; the same for the point and directional visibility, and the light channel's
// color and its direction.
bool WriteSunVisibility(const std::string& path, const SunVisibility& visibility, uint64_t key);
// False, with the reason, when the file is missing, unreadable, or for another key or version.
bool ReadSunVisibility(const std::string& path, uint64_t key, SunVisibility& visibility, std::string& error);
