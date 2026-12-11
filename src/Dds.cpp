#include "Dds.h"

#include <algorithm>
#include <cstring>
#include <fstream>

namespace {

constexpr uint32_t kMagic = 0x20534444;  // "DDS "
constexpr uint32_t kFourCCDx10 = 0x30315844;  // "DX10"
constexpr uint32_t kPixelFormatFourCC = 0x4;
constexpr uint32_t kDimensionTexture2D = 3;
constexpr uint32_t kDimensionTexture3D = 4;

struct PixelFormat {
    uint32_t size, flags, fourCC, rgbBitCount, rMask, gMask, bMask, aMask;
};

struct Header {
    uint32_t size, flags, height, width, pitchOrLinearSize, depth, mipMapCount, reserved1[11];
    PixelFormat pixelFormat;
    uint32_t caps, caps2, caps3, caps4, reserved2;
};
static_assert(sizeof(Header) == 124);

struct HeaderDx10 {
    uint32_t dxgiFormat, resourceDimension, miscFlag, arraySize, miscFlags2;
};

// Bytes per 4x4 block for block-compressed formats, 0 otherwise.
uint32_t BlockBytes(DXGI_FORMAT format) {
    switch (format) {
    case DXGI_FORMAT_BC1_UNORM:
    case DXGI_FORMAT_BC1_UNORM_SRGB:
    case DXGI_FORMAT_BC4_UNORM:
    case DXGI_FORMAT_BC4_SNORM:
        return 8;
    case DXGI_FORMAT_BC2_UNORM:
    case DXGI_FORMAT_BC2_UNORM_SRGB:
    case DXGI_FORMAT_BC3_UNORM:
    case DXGI_FORMAT_BC3_UNORM_SRGB:
    case DXGI_FORMAT_BC5_UNORM:
    case DXGI_FORMAT_BC5_SNORM:
    case DXGI_FORMAT_BC6H_UF16:
    case DXGI_FORMAT_BC6H_SF16:
    case DXGI_FORMAT_BC7_UNORM:
    case DXGI_FORMAT_BC7_UNORM_SRGB:
        return 16;
    default:
        return 0;
    }
}

bool Is32Bit(DXGI_FORMAT format) {
    return format == DXGI_FORMAT_R8G8B8A8_UNORM || format == DXGI_FORMAT_R8G8B8A8_UNORM_SRGB ||
           format == DXGI_FORMAT_B8G8R8A8_UNORM || format == DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
}

// The file's bytes and its headers, checked to be a DDS file with a DX10 header; false with error set otherwise.
bool ReadHeaders(const std::string& path, std::vector<uint8_t>& bytes, Header& header, HeaderDx10& dx10, std::string& error) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        error = "cannot open " + path;
        return false;
    }
    bytes.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    uint32_t magic = 0;
    if (bytes.size() >= 4 + sizeof(Header)) {
        memcpy(&magic, bytes.data(), 4);
        memcpy(&header, bytes.data() + 4, sizeof(Header));
    }
    if (magic != kMagic || header.size != sizeof(Header)) {
        error = path + " is not a DDS file";
        return false;
    }
    if (!(header.pixelFormat.flags & kPixelFormatFourCC) || header.pixelFormat.fourCC != kFourCCDx10 ||
        bytes.size() < 4 + sizeof(Header) + sizeof(HeaderDx10)) {
        error = path + " has no DX10 header (write it with texconv -dx10)";
        return false;
    }
    memcpy(&dx10, bytes.data() + 4 + sizeof(Header), sizeof(HeaderDx10));
    return true;
}

}  // namespace

bool LoadDdsVolume(const std::string& path, DdsVolume& volume, std::string& error) {
    std::vector<uint8_t> bytes;
    Header header = {};
    HeaderDx10 dx10 = {};
    if (!ReadHeaders(path, bytes, header, dx10, error)) return false;
    if (dx10.resourceDimension != kDimensionTexture3D || dx10.dxgiFormat != DXGI_FORMAT_R16_UNORM) {
        error = path + " is not a 3D texture of one 16-bit channel (R16_UNORM)";
        return false;
    }
    volume.width = header.width;
    volume.height = header.height;
    volume.depth = std::max(header.depth, 1u);
    size_t count = (size_t)volume.width * volume.height * volume.depth;
    size_t start = 4 + sizeof(Header) + sizeof(HeaderDx10);
    if (bytes.size() < start + count * 2) {
        error = path + " is truncated";
        return false;
    }
    volume.texels.resize(count);
    memcpy(volume.texels.data(), bytes.data() + start, count * 2);
    return true;
}

bool LoadDds(const std::string& path, DdsImage& image, std::string& error) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        error = "cannot open " + path;
        return false;
    }
    std::vector<uint8_t> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    size_t headersSize = 4 + sizeof(Header) + sizeof(HeaderDx10);
    uint32_t magic = 0;
    Header header = {};
    HeaderDx10 dx10 = {};
    if (bytes.size() >= 4 + sizeof(Header)) {
        memcpy(&magic, bytes.data(), 4);
        memcpy(&header, bytes.data() + 4, sizeof(Header));
    }
    if (magic != kMagic || header.size != sizeof(Header)) {
        error = path + " is not a DDS file";
        return false;
    }
    if (!(header.pixelFormat.flags & kPixelFormatFourCC) || header.pixelFormat.fourCC != kFourCCDx10 || bytes.size() < headersSize) {
        error = path + " has no DX10 header (write it with texconv -dx10)";
        return false;
    }
    memcpy(&dx10, bytes.data() + 4 + sizeof(Header), sizeof(HeaderDx10));
    if (dx10.resourceDimension != kDimensionTexture2D || dx10.arraySize != 1) {
        error = path + " is not a single 2D texture";
        return false;
    }

    image.format = (DXGI_FORMAT)dx10.dxgiFormat;
    image.width = header.width;
    image.height = header.height;
    uint32_t blockBytes = BlockBytes(image.format);
    if (blockBytes == 0 && !Is32Bit(image.format)) {
        error = path + " has an unsupported format";
        return false;
    }

    uint32_t mipCount = std::max(header.mipMapCount, 1u);
    uint64_t offset = 0;
    image.mips.clear();
    for (uint32_t mip = 0; mip < mipCount; ++mip) {
        uint32_t w = std::max(image.width >> mip, 1u), h = std::max(image.height >> mip, 1u);
        DdsImage::Mip m;
        m.offset = offset;
        m.rowPitch = blockBytes ? std::max((w + 3) / 4, 1u) * blockBytes : w * 4;
        m.rows = blockBytes ? std::max((h + 3) / 4, 1u) : h;
        image.mips.push_back(m);
        offset += (uint64_t)m.rowPitch * m.rows;
    }
    if (bytes.size() < headersSize + offset) {
        error = path + " is truncated";
        return false;
    }
    image.data.assign(bytes.begin() + headersSize, bytes.begin() + headersSize + offset);
    return true;
}
