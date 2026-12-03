// The desert's ground height in C++, for placing Objects on it: the same math as shapes/desert_noise.slang, which a
// change there must follow.

#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace desert {

inline float Lattice(int32_t x, int32_t z) {
    uint32_t h = (uint32_t)x * 374761393u + (uint32_t)z * 668265263u;
    h = (h ^ (h >> 13u)) * 1274126177u;
    h ^= h >> 16u;
    return (float)(h & 16777215u) / 8388607.5f - 1.0f;
}

inline float Noise(float x, float z) {
    float fx = std::floor(x), fz = std::floor(z);
    int32_t ix = (int32_t)fx, iz = (int32_t)fz;
    float u = x - fx, v = z - fz;
    float su = u * u * (3 - 2 * u), sv = v * v * (3 - 2 * v);
    float c00 = Lattice(ix, iz), c10 = Lattice(ix + 1, iz);
    float c01 = Lattice(ix, iz + 1), c11 = Lattice(ix + 1, iz + 1);
    float low = c00 + (c10 - c00) * su;
    float high = c01 + (c11 - c01) * su;
    return low + (high - low) * sv;
}

inline float Fractal(float x, float z, float frequency, uint32_t octaves) {
    float sum = 0, weight = 0, amplitude = 1;
    float fx = x * frequency, fz = z * frequency;
    for (uint32_t i = 0; i < octaves; ++i) {
        sum += amplitude * Noise(fx, fz);
        weight += amplitude;
        amplitude *= 0.5f;
        fx *= 2;
        fz *= 2;
    }
    return sum / weight;
}

inline float Smooth(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3 - 2 * t);
}

// 0 on the hardpan, 1 in the dunes.
inline float DuneField(float x, float z) { return Smooth((Fractal(x - 4100, z + 2300, 1.0f / 3000, 2) + 0.15f) / 0.5f); }

inline float Height(float x, float z) {
    float swell = 45 * Fractal(x + 1700, z - 900, 1.0f / 5000, 3);
    float field = DuneField(x, z);
    const float kCos = 0.94f, kSin = 0.34f;
    float u = (x * kCos + z * kSin) / 220 + 0.5f * Fractal(x, z, 1.0f / 1100, 2);
    float f = u - std::floor(u);
    float profile = f < 0.78f ? Smooth(f / 0.78f) : 1 - Smooth((f - 0.78f) / 0.22f);
    float dunes = 16 * field * (0.65f + 0.35f * Fractal(x + 300, z + 800, 1.0f / 1600, 2)) * profile;
    float v = (z * kCos - x * kSin) / 38 + 0.4f * Fractal(x - 50, z + 70, 1.0f / 300, 2);
    float small = 1.6f * (0.3f + 0.7f * field) * (0.5f - 0.5f * std::cos(6.28318531f * v));
    return swell + dunes + small;
}

// The lowest ground within radius of (x, z), from its center and a ring of points: where a wide Object's base goes.
inline float LowestAround(float x, float z, float radius) {
    float lowest = Height(x, z);
    for (int i = 0; i < 16; ++i) {
        float a = 6.28318531f * (float)i / 16;
        lowest = std::min(lowest, Height(x + radius * std::cos(a), z + radius * std::sin(a)));
        lowest = std::min(lowest, Height(x + 0.5f * radius * std::cos(a), z + 0.5f * radius * std::sin(a)));
    }
    return lowest;
}

}  // namespace desert
