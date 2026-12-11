#pragma once

// Volumes (slang/sdf/volume.slang): tileable 3D textures of a continuous field, which a shape's displace moves its
// surface by and a material's (volume) paints by. A volume is a .dds file of one 16-bit channel (R16_UNORM) in a
// volumes/ folder (FindVolume, core/Shape.h), as grunge writes them, with no mips. Loading evens its values out, makes
// its mips and its blocks, so a new volume needs no build.

#include "Common.h"
#include "DescriptorHeap.h"
#include "GpuResources.h"
#include "common/Shared.h"
#include "core/Shape.h"

#include <d3d12.h>

#include <map>
#include <string>
#include <vector>

// A volume as it loads, before the GPU has it.
struct VolumeImage {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t depth = 0;
    // Each level, the finest first, down to one texel: x fastest, then y, then z.
    std::vector<std::vector<uint16_t>> levels;
    // Its blocks (VolumeBlocks), x fastest, then y, then z.
    std::vector<GpuVolumeBlock> blocks;
};

// Reads the volume at path, evens it out and makes its levels and blocks. Each side must be a power of two. Returns
// false and sets error when it cannot.
bool LoadVolume(const std::string& path, VolumeImage& volume, std::string& error);

// The steps of LoadVolume, for the tests.
//
// Evens the values out: each becomes its rank among them all, from 0 to 65535, so that a share c of the texels lies
// above 1 - c, and a displace's or a (volume)'s :coverage is how much of the surface it covers, whatever the field.
void EvenOut(std::vector<uint16_t>& texels);
// The level below: each texel the mean of a 2x2x2 block, so no level has a seam at the tile's border. Sides halve,
// down to 1.
std::vector<uint16_t> HalveVolume(const std::vector<uint16_t>& texels, uint32_t width, uint32_t height, uint32_t depth);
// The blocks of a level (GpuVolumeBlock in common/Shared.h): a side's size over kVolumeBlock of them along it, or one
// for a side smaller than that, each with the least and the most of the texels in it and in the blocks about it, and
// the steepest slope between two neighbouring texels there, per repeat. The tile wraps on every side. What the field
// blended by a cubic B-spline is anywhere within kVolumeReach texels of a block, as the blend is a weighted mean of the
// texels and its slope a weighted mean of their differences.
std::vector<GpuVolumeBlock> VolumeBlocks(const std::vector<uint16_t>& texels, uint32_t width, uint32_t height, uint32_t depth);

// The volumes on the GPU, each file once: Texture3D<float>s with their levels, and StructuredBuffer<GpuVolumeBlock>s of
// their blocks, which shaders read by descriptor index.
class Volumes {
public:
    void Init(ID3D12Device* device, DescriptorHeap& heap, Uploader& uploader);
    // Gives every descriptor back to the heap. The GPU must be done with the volumes.
    ~Volumes();

    // The volume of the file at path, loading it the first time. Throws ShapeError when it cannot be read.
    VolumeRef Load(const std::string& path);
    // The volumes a shape's Volume fields read, found by name from its folder and the scene's (FindVolume). Throws
    // ShapeError for a name no folder has.
    VolumeBindings Bind(const ShapeLayout& layout, const std::string& shapeFolder, const std::string& sceneFolder);

    uint32_t Count() const { return (uint32_t)m_textures.size(); }

private:
    ID3D12Device* m_device = nullptr;
    DescriptorHeap* m_heap = nullptr;
    Uploader* m_uploader = nullptr;
    std::map<std::string, VolumeRef> m_loaded;  // by path
    std::vector<ComPtr<ID3D12Resource>> m_textures;  // and the blocks' buffers
};
