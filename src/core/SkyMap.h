#pragma once

// An equirectangular sky: radiance by direction, read from a Radiance .hdr or OpenEXR .exr file. The sun is cut
// out of the image into a directional light, and the rest is projected to spherical harmonics
// for diffuse sky light. The march shader samples the same mapping (slang/march/march.slang).

#include "core/Math.h"

#include <array>
#include <string>
#include <vector>

struct SkyMap {
    uint32_t width = 0;
    uint32_t height = 0;
    std::vector<float3> texels;  // linear radiance, row by row from straight up to straight down

    float3& At(uint32_t x, uint32_t y) { return texels[(size_t)y * width + x]; }
    const float3& At(uint32_t x, uint32_t y) const { return texels[(size_t)y * width + x]; }
};

// Returns false and sets error when the file can't be read or isn't a supported .hdr
// (RGBE, -Y height +X width, flat or new-style run-length scanlines).
bool LoadHdr(const std::string& path, SkyMap& sky, std::string& error);

// Returns false and sets error when the file can't be read as an OpenEXR image with R, G and B
// (or a single Y) channels, in any of the format's compressions. Alpha is dropped.
bool LoadExr(const std::string& path, SkyMap& sky, std::string& error);

// LoadHdr or LoadExr by the file's extension.
bool LoadSkyMap(const std::string& path, SkyMap& sky, std::string& error);

// u runs once around the horizon (u = 0.5 looks down -Z, u = 0.75 down +X), v from up (0) to down (1).
float3 SkyDirection(float2 uv);
float2 SkyUv(float3 direction);

// Solid angle in steradians covered by one texel of row y.
float TexelSolidAngle(const SkyMap& sky, uint32_t y);

// A directional light in the engine's convention: color is what a white surface facing it reflects.
struct SkySun {
    float3 direction = {0, 1, 0};  // towards the sun
    float3 color;                  // zero when the sky has no texel brighter than the threshold
};

// Takes every texel brighter (in luminance) than threshold down to it, and returns the light taken
// as a directional light from the light's mean direction. The sky texture then doesn't light
// surfaces a second time, and its blurred mips don't smear the sun across the sky.
SkySun ExtractSun(SkyMap& sky, float threshold);

// Irradiance as nine spherical harmonic coefficients, already convolved with the cosine lobe and
// scaled to the engine's light convention: white diffuse under the sky reflects
//   c0 + c1 x + c2 y + c3 z + c4 xy + c5 yz + c6 zx + c7 (3y^2 - 1) + c8 (z^2 - x^2)
// for the surface normal (x, y, z). A uniform sky of radiance L gives L.
std::array<float3, 9> SkyIrradiance(const SkyMap& sky);

// The next mip: each texel the mean of a 2x2 block. Odd sizes round down; the last row or column
// of an odd-sized level is dropped.
SkyMap Downsample(const SkyMap& sky);
