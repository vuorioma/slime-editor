#pragma once

#include "core/Math.h"

#include <algorithm>

// An axis-aligned bounding box. Infinite shapes (a plane) use Infinite(); every operation keeps an
// infinite box infinite instead of overflowing.
struct Aabb {
    static constexpr float kHuge = 1e9f;

    float3 min;
    float3 max;

    static Aabb Infinite() { return {{-kHuge, -kHuge, -kHuge}, {kHuge, kHuge, kHuge}}; }
    static Aabb FromCenter(float3 center, float3 halfSize) { return {center - halfSize, center + halfSize}; }

    float3 Center() const { return (min + max) * 0.5f; }
    float3 HalfSize() const { return (max - min) * 0.5f; }
    bool IsFinite() const { return MaxComponent(max - min) < kHuge; }

    Aabb Union(const Aabb& o) const { return {Min(min, o.min), Max(max, o.max)}; }

    // The overlap of two boxes; a degenerate box at the nearest point if they don't overlap.
    Aabb Intersect(const Aabb& o) const {
        float3 lo = Max(min, o.min);
        return {lo, Max(lo, Min(max, o.max))};
    }

    Aabb Expand(float amount) const { return Expand(float3{amount, amount, amount}); }
    Aabb Expand(float3 amount) const {
        if (!IsFinite()) return *this;
        return {min - Abs(amount), max + Abs(amount)};
    }
    Aabb Translate(float3 offset) const { return IsFinite() ? Aabb{min + offset, max + offset} : *this; }
    Aabb Scale(float s) const { return IsFinite() ? Aabb{Min(min * s, max * s), Max(min * s, max * s)} : *this; }

    // The box around this box rotated about the origin.
    Aabb Rotate(quat q) const {
        if (!IsFinite()) return *this;
        Aabb r = {{kHuge, kHuge, kHuge}, {-kHuge, -kHuge, -kHuge}};
        for (int i = 0; i < 8; ++i) {
            float3 corner = {(i & 1) ? max.x : min.x, (i & 2) ? max.y : min.y, (i & 4) ? max.z : min.z};
            float3 p = ::Rotate(q, corner);
            r.min = Min(r.min, p);
            r.max = Max(r.max, p);
        }
        return r;
    }

    // Distance from the origin to the farthest corner.
    float Radius() const {
        auto m = [](float a, float b) { return std::max(a * a, b * b); };
        return std::sqrt(m(min.x, max.x) + m(min.y, max.y) + m(min.z, max.z));
    }

    // Distance from the Y axis to the farthest corner.
    float RadiusAroundY() const {
        auto m = [](float a, float b) { return std::max(a * a, b * b); };
        return std::sqrt(m(min.x, max.x) + m(min.z, max.z));
    }

    // A box containing this one at any rotation about the axis through the origin: a cylinder bound
    // for Y, a sphere bound otherwise.
    Aabb AnyRotationAbout(float3 axis) const {
        if (!IsFinite()) return *this;
        if (std::fabs(Normalize(axis).y) > 0.9999f) {
            float r = RadiusAroundY();
            return {{-r, min.y, -r}, {r, max.y, r}};
        }
        float r = Radius();
        return FromCenter({}, {r, r, r});
    }

    // The box plus its mirror image across the chosen planes through the origin.
    Aabb Mirror(bool x, bool y, bool z) const {
        auto axis = [](float lo, float hi, bool mirror, float& outLo, float& outHi) {
            outLo = mirror ? std::min(lo, -hi) : lo;
            outHi = mirror ? std::max(hi, -lo) : hi;
        };
        Aabb r;
        axis(min.x, max.x, x, r.min.x, r.max.x);
        axis(min.y, max.y, y, r.min.y, r.max.y);
        axis(min.z, max.z, z, r.min.z, r.max.z);
        return r;
    }

    bool Contains(float3 p, float tolerance = 0.0f) const {
        return p.x >= min.x - tolerance && p.y >= min.y - tolerance && p.z >= min.z - tolerance &&
               p.x <= max.x + tolerance && p.y <= max.y + tolerance && p.z <= max.z + tolerance;
    }
};
