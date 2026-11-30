#include "core/SkyMap.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>

// tinyexr decodes every OpenEXR compression; its ZIP path uses the header-only nanozlib, so no C sources are built.
#pragma warning(push, 0)
#define TINYEXR_IMPLEMENTATION
#define TINYEXR_USE_MINIZ 0
#define TINYEXR_USE_NANOZLIB 1
#define TINYEXR_USE_THREAD 1
#include <tinyexr.h>
#pragma warning(pop)

namespace {

float Luminance(float3 c) { return 0.2126f * c.x + 0.7152f * c.y + 0.0722f * c.z; }

float3 FromRgbe(const uint8_t* rgbe) {
    if (rgbe[3] == 0) return {};
    float scale = std::ldexp(1.0f, (int)rgbe[3] - 136);
    return {rgbe[0] * scale, rgbe[1] * scale, rgbe[2] * scale};
}

// One scanline of width RGBE pixels, flat or new-style run-length encoded (one run-length
// stream per channel). Returns false when the data runs out or is malformed.
bool ReadScanline(const std::vector<uint8_t>& data, size_t& pos, uint32_t width, std::vector<uint8_t>& rgbe) {
    if (pos + 4 > data.size()) return false;
    bool runLength = width >= 8 && width < 32768 && data[pos] == 2 && data[pos + 1] == 2 && !(data[pos + 2] & 0x80);
    if (!runLength) {
        if (pos + 4 * (size_t)width > data.size()) return false;
        std::copy_n(data.begin() + pos, 4 * (size_t)width, rgbe.begin());
        pos += 4 * (size_t)width;
        return true;
    }
    if (((uint32_t)data[pos + 2] << 8 | data[pos + 3]) != width) return false;
    pos += 4;
    for (uint32_t channel = 0; channel < 4; ++channel) {
        for (uint32_t x = 0; x < width;) {
            if (pos >= data.size()) return false;
            uint32_t count = data[pos++];
            bool run = count > 128;
            if (run) count -= 128;
            if (count == 0 || x + count > width || pos + (run ? 1 : count) > data.size()) return false;
            for (uint32_t i = 0; i < count; ++i) rgbe[4 * (x + i) + channel] = data[run ? pos : pos + i];
            pos += run ? 1 : count;
            x += count;
        }
    }
    return true;
}

}  // namespace

bool LoadHdr(const std::string& path, SkyMap& sky, std::string& error) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        error = path + ": cannot open";
        return false;
    }
    std::vector<uint8_t> data{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};

    // Header: text lines up to an empty one, then the resolution line.
    size_t pos = 0;
    auto readLine = [&](std::string& line) {
        line.clear();
        while (pos < data.size() && data[pos] != '\n') line += (char)data[pos++];
        if (pos >= data.size()) return false;
        ++pos;
        return true;
    };
    std::string line;
    if (!readLine(line) || line.rfind("#?", 0) != 0) {
        error = path + ": not a Radiance .hdr file";
        return false;
    }
    while (readLine(line) && !line.empty()) {
        if (line.rfind("FORMAT=", 0) == 0 && line != "FORMAT=32-bit_rle_rgbe") {
            error = path + ": unsupported " + line;
            return false;
        }
    }
    int width = 0, height = 0;
    if (!readLine(line) || sscanf_s(line.c_str(), "-Y %d +X %d", &height, &width) != 2 || width <= 0 || height <= 0) {
        error = path + ": unsupported resolution line '" + line + "'";
        return false;
    }

    sky.width = (uint32_t)width;
    sky.height = (uint32_t)height;
    sky.texels.resize((size_t)width * height);
    std::vector<uint8_t> rgbe(4 * (size_t)width);
    for (uint32_t y = 0; y < sky.height; ++y) {
        if (!ReadScanline(data, pos, sky.width, rgbe)) {
            error = path + ": bad scanline " + std::to_string(y);
            return false;
        }
        for (uint32_t x = 0; x < sky.width; ++x) sky.At(x, y) = FromRgbe(&rgbe[4 * (size_t)x]);
    }
    return true;
}

bool LoadExr(const std::string& path, SkyMap& sky, std::string& error) {
    float* rgba = nullptr;
    int width = 0, height = 0;
    const char* message = nullptr;
    if (LoadEXR(&rgba, &width, &height, path.c_str(), &message) != TINYEXR_SUCCESS) {
        error = path + ": " + (message ? message : "cannot read");
        FreeEXRErrorMessage(message);
        return false;
    }
    sky.width = (uint32_t)width;
    sky.height = (uint32_t)height;
    sky.texels.resize((size_t)width * height);
    for (size_t i = 0; i < sky.texels.size(); ++i) sky.texels[i] = {rgba[4 * i], rgba[4 * i + 1], rgba[4 * i + 2]};
    free(rgba);
    return true;
}

bool LoadSkyMap(const std::string& path, SkyMap& sky, std::string& error) {
    auto endsWith = [&](const char* suffix) {
        size_t n = strlen(suffix);
        return path.size() >= n && _stricmp(path.c_str() + path.size() - n, suffix) == 0;
    };
    if (endsWith(".hdr")) return LoadHdr(path, sky, error);
    if (endsWith(".exr")) return LoadExr(path, sky, error);
    error = path + ": not a .hdr or .exr file";
    return false;
}

float3 SkyDirection(float2 uv) {
    float phi = 2.0f * kPi * (uv.x - 0.5f);
    float theta = kPi * uv.y;
    return {std::sin(theta) * std::sin(phi), std::cos(theta), -std::sin(theta) * std::cos(phi)};
}

float2 SkyUv(float3 d) {
    return {std::atan2(d.x, -d.z) / (2.0f * kPi) + 0.5f, std::acos(std::clamp(d.y, -1.0f, 1.0f)) / kPi};
}

float TexelSolidAngle(const SkyMap& sky, uint32_t y) {
    float theta = kPi * ((float)y + 0.5f) / (float)sky.height;
    return (2.0f * kPi / (float)sky.width) * (kPi / (float)sky.height) * std::sin(theta);
}

SkySun ExtractSun(SkyMap& sky, float threshold) {
    // Irradiance taken out, and the direction weighted by it.
    float3 irradiance;
    float3 direction;
    for (uint32_t y = 0; y < sky.height; ++y) {
        float solidAngle = TexelSolidAngle(sky, y);
        for (uint32_t x = 0; x < sky.width; ++x) {
            float3& texel = sky.At(x, y);
            float luminance = Luminance(texel);
            if (luminance <= threshold) continue;
            float3 removed = texel * (1.0f - threshold / luminance);
            texel -= removed;
            irradiance += removed * solidAngle;
            float2 uv = {((float)x + 0.5f) / (float)sky.width, ((float)y + 0.5f) / (float)sky.height};
            direction += SkyDirection(uv) * (Luminance(removed) * solidAngle);
        }
    }
    SkySun sun;
    if (Dot(direction, direction) == 0.0f) return sun;
    sun.direction = Normalize(direction);
    // A light of color c reflects c from a white surface facing it, where irradiance E reflects E / pi.
    sun.color = irradiance / kPi;
    return sun;
}

std::array<float3, 9> SkyIrradiance(const SkyMap& sky) {
    // Real spherical harmonics up to band 2 with +Y as the pole: normalization constants, and the
    // cosine lobe's band factors (pi, 2pi/3, pi/4) over pi for the engine's light convention.
    constexpr float k[9] = {0.282095f, 0.488603f, 0.488603f, 0.488603f, 1.092548f, 1.092548f, 1.092548f, 0.315392f, 0.546274f};
    constexpr float band[9] = {1.0f, 2.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f};

    std::array<float3, 9> sums = {};
    for (uint32_t y = 0; y < sky.height; ++y) {
        float solidAngle = TexelSolidAngle(sky, y);
        for (uint32_t x = 0; x < sky.width; ++x) {
            float3 d = SkyDirection({((float)x + 0.5f) / (float)sky.width, ((float)y + 0.5f) / (float)sky.height});
            float basis[9] = {1.0f, d.x, d.y, d.z, d.x * d.y, d.y * d.z, d.z * d.x, 3.0f * d.y * d.y - 1.0f, d.z * d.z - d.x * d.x};
            float3 radiance = sky.At(x, y) * solidAngle;
            for (int i = 0; i < 9; ++i) sums[i] += radiance * basis[i];
        }
    }
    std::array<float3, 9> coefficients;
    for (int i = 0; i < 9; ++i) coefficients[i] = sums[i] * (band[i] * k[i] * k[i]);
    return coefficients;
}

SkyMap Downsample(const SkyMap& sky) {
    SkyMap next;
    next.width = std::max(sky.width / 2, 1u);
    next.height = std::max(sky.height / 2, 1u);
    next.texels.resize((size_t)next.width * next.height);
    for (uint32_t y = 0; y < next.height; ++y) {
        for (uint32_t x = 0; x < next.width; ++x) {
            uint32_t x0 = std::min(2 * x, sky.width - 1), x1 = std::min(2 * x + 1, sky.width - 1);
            uint32_t y0 = std::min(2 * y, sky.height - 1), y1 = std::min(2 * y + 1, sky.height - 1);
            next.At(x, y) = (sky.At(x0, y0) + sky.At(x1, y0) + sky.At(x0, y1) + sky.At(x1, y1)) * 0.25f;
        }
    }
    return next;
}
