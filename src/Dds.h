#pragma once

#include "Common.h"

#include <dxgiformat.h>

#include <string>

// A 2D texture read from a DDS file with a DX10 header, as texconv writes them: one image, all of
// its mips, in a block-compressed (BC1-BC7) or 32-bit format.
struct DdsImage {
    struct Mip {
        uint64_t offset;    // into data
        uint32_t rowPitch;  // bytes per row of blocks (or pixels)
        uint32_t rows;      // rows of blocks (or pixels)
    };

    DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN;
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<Mip> mips;
    std::vector<uint8_t> data;
};

// Returns false and sets error when the file can't be read or isn't a supported DDS.
bool LoadDds(const std::string& path, DdsImage& image, std::string& error);

// A 3D texture of one 16-bit channel (R16_UNORM) read from a DDS file with a DX10 header, as grunge writes them: its
// first level, x fastest, then y, then z.
struct DdsVolume {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t depth = 0;
    std::vector<uint16_t> texels;
};

// Returns false and sets error when the file can't be read or isn't such a volume.
bool LoadDdsVolume(const std::string& path, DdsVolume& volume, std::string& error);
