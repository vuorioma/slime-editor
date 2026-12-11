#include "Volume.h"

#include "Dds.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>

namespace {

bool PowerOfTwo(uint32_t n) { return n != 0 && (n & (n - 1)) == 0; }

}  // namespace

void EvenOut(std::vector<uint16_t>& texels) {
    if (texels.empty()) return;
    std::vector<uint64_t> below(65537, 0);  // below[v]: how many texels are less than v
    for (uint16_t v : texels) ++below[v + 1];
    for (size_t v = 1; v < below.size(); ++v) below[v] += below[v - 1];
    // A value's rank is the middle of the ranks its texels take, so an even field stays as it was.
    double n = (double)texels.size();
    std::vector<uint16_t> rank(65536);
    for (size_t v = 0; v < 65536; ++v) rank[v] = (uint16_t)std::lround((below[v] + below[v + 1]) * 0.5 / n * 65535.0);
    for (uint16_t& v : texels) v = rank[v];
}

std::vector<uint16_t> HalveVolume(const std::vector<uint16_t>& texels, uint32_t width, uint32_t height, uint32_t depth) {
    uint32_t w = std::max(width / 2, 1u), h = std::max(height / 2, 1u), d = std::max(depth / 2, 1u);
    std::vector<uint16_t> half((size_t)w * h * d);
    for (uint32_t z = 0; z < d; ++z)
        for (uint32_t y = 0; y < h; ++y)
            for (uint32_t x = 0; x < w; ++x) {
                uint32_t sum = 0, count = 0;
                for (uint32_t k = 0; k < 8; ++k) {
                    uint32_t sx = std::min(2 * x + (k & 1), width - 1), sy = std::min(2 * y + ((k >> 1) & 1), height - 1),
                             sz = std::min(2 * z + (k >> 2), depth - 1);
                    sum += texels[((size_t)sz * height + sy) * width + sx];
                    ++count;
                }
                half[((size_t)z * h + y) * w + x] = (uint16_t)((sum + count / 2) / count);
            }
    return half;
}

std::vector<GpuVolumeBlock> VolumeBlocks(const std::vector<uint16_t>& texels, uint32_t width, uint32_t height, uint32_t depth) {
    uint32_t size[3] = {width, height, depth}, count[3], side[3];
    for (int a = 0; a < 3; ++a) {
        count[a] = std::max(size[a] / kVolumeBlock, 1u);
        side[a] = size[a] / count[a];
    }
    auto at = [&](uint32_t x, uint32_t y, uint32_t z) { return (int)texels[((size_t)(z % depth) * height + y % height) * width + x % width]; };
    auto index = [&](uint32_t x, uint32_t y, uint32_t z) { return ((size_t)z * count[1] + y) * count[0] + x; };
    // Each block's own: the least and most texel, and the largest difference along each axis to the next texel.
    struct Own {
        int lo = 65535, hi = 0, dx = 0, dy = 0, dz = 0;
    };
    std::vector<Own> own((size_t)count[0] * count[1] * count[2]);
    for (uint32_t z = 0; z < depth; ++z)
        for (uint32_t y = 0; y < height; ++y)
            for (uint32_t x = 0; x < width; ++x) {
                Own& o = own[index(x / side[0], y / side[1], z / side[2])];
                int v = at(x, y, z);
                o.lo = std::min(o.lo, v);
                o.hi = std::max(o.hi, v);
                o.dx = std::max(o.dx, std::abs(at(x + 1, y, z) - v));
                o.dy = std::max(o.dy, std::abs(at(x, y + 1, z) - v));
                o.dz = std::max(o.dz, std::abs(at(x, y, z + 1) - v));
            }
    // And the blocks about it.
    std::vector<GpuVolumeBlock> blocks(own.size());
    for (uint32_t z = 0; z < count[2]; ++z)
        for (uint32_t y = 0; y < count[1]; ++y)
            for (uint32_t x = 0; x < count[0]; ++x) {
                Own all;
                for (uint32_t k = 0; k < 27; ++k) {
                    const Own& o = own[index((x + count[0] + k % 3 - 1) % count[0], (y + count[1] + k / 3 % 3 - 1) % count[1],
                                             (z + count[2] + k / 9 - 1) % count[2])];
                    all.lo = std::min(all.lo, o.lo);
                    all.hi = std::max(all.hi, o.hi);
                    all.dx = std::max(all.dx, o.dx);
                    all.dy = std::max(all.dy, o.dy);
                    all.dz = std::max(all.dz, o.dz);
                }
                double gx = all.dx * (double)width, gy = all.dy * (double)height, gz = all.dz * (double)depth;
                blocks[index(x, y, z)] = {all.lo / 65535.0f, all.hi / 65535.0f, (float)(std::sqrt(gx * gx + gy * gy + gz * gz) / 65535.0), 0.0f};
            }
    return blocks;
}

bool LoadVolume(const std::string& path, VolumeImage& volume, std::string& error) {
    DdsVolume dds;
    if (!LoadDdsVolume(path, dds, error)) return false;
    if (!PowerOfTwo(dds.width) || !PowerOfTwo(dds.height) || !PowerOfTwo(dds.depth)) {
        error = std::format("{} is {}x{}x{}: each side of a volume is a power of two", path, dds.width, dds.height, dds.depth);
        return false;
    }
    volume.width = dds.width;
    volume.height = dds.height;
    volume.depth = dds.depth;
    EvenOut(dds.texels);
    volume.blocks = VolumeBlocks(dds.texels, dds.width, dds.height, dds.depth);
    volume.levels.clear();
    volume.levels.push_back(std::move(dds.texels));
    uint32_t w = dds.width, h = dds.height, d = dds.depth;
    while (w > 1 || h > 1 || d > 1) {
        volume.levels.push_back(HalveVolume(volume.levels.back(), w, h, d));
        w = std::max(w / 2, 1u);
        h = std::max(h / 2, 1u);
        d = std::max(d / 2, 1u);
    }
    return true;
}

void Volumes::Init(ID3D12Device* device, DescriptorHeap& heap, Uploader& uploader) {
    m_device = device;
    m_heap = &heap;
    m_uploader = &uploader;
}

Volumes::~Volumes() {
    if (!m_heap) return;
    for (const auto& [path, ref] : m_loaded) {
        m_heap->Free(ref.texture);
        m_heap->Free(ref.blocks);
    }
}

VolumeRef Volumes::Load(const std::string& path) {
    auto found = m_loaded.find(path);
    if (found != m_loaded.end()) return found->second;
    VolumeImage image;
    std::string error;
    if (!LoadVolume(path, image, error)) throw ShapeError(error);

    ComPtr<ID3D12Resource> texture = CreateTexture3D(m_device, image.width, image.height, image.depth, DXGI_FORMAT_R16_UNORM,
                                                     D3D12_RESOURCE_STATE_COPY_DEST, D3D12_RESOURCE_FLAG_NONE, (uint16_t)image.levels.size());
    std::vector<Uploader::Subresource> subresources;
    uint32_t w = image.width, h = image.height, d = image.depth;
    for (const std::vector<uint16_t>& level : image.levels) {
        subresources.push_back({(const uint8_t*)level.data(), w * 2, h, d});
        w = std::max(w / 2, 1u);
        h = std::max(h / 2, 1u);
        d = std::max(d / 2, 1u);
    }
    m_uploader->UploadTexture(texture.Get(), subresources, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE | D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE);
    VolumeRef ref;
    ref.texture = m_heap->Allocate();
    CreateTextureSrv(m_device, texture.Get(), m_heap->Cpu(ref.texture));
    m_textures.push_back(texture);
    uint64_t bytes = image.blocks.size() * sizeof(GpuVolumeBlock);
    ComPtr<ID3D12Resource> blocks = CreateBuffer(m_device, bytes, D3D12_HEAP_TYPE_DEFAULT);
    m_uploader->UploadBuffer(blocks.Get(), image.blocks.data(), bytes);
    ref.blocks = m_heap->Allocate();
    CreateStructuredSrv(m_device, blocks.Get(), (uint32_t)image.blocks.size(), sizeof(GpuVolumeBlock), m_heap->Cpu(ref.blocks));
    m_textures.push_back(blocks);
    m_loaded.emplace(path, ref);
    printf("Volume: %s, %ux%ux%u\n", std::filesystem::path(path).filename().string().c_str(), image.width, image.height, image.depth);
    return ref;
}

VolumeBindings Volumes::Bind(const ShapeLayout& layout, const std::string& shapeFolder, const std::string& sceneFolder) {
    VolumeBindings bindings;
    for (const std::string& name : layout.Volumes()) {
        std::string path = FindVolume(name, shapeFolder, sceneFolder);
        if (path.empty())
            throw ShapeError(std::format("no volume '{}': looked for {}.dds in volumes/ beside the shape, beside the scene and in content/volumes/",
                                         name, name));
        bindings[name] = Load(path);
    }
    return bindings;
}
