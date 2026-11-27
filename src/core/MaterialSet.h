#pragma once

#include <cstdint>

// The material at a point: up to four (id, weight) pairs, weights summing to 1. Inside an SdfTree
// the ids are material slots; an Object maps them to material IDs (see ShapeComponent).
// Mirrors MaterialSet in shaders/sdf/core.slang.
struct MaterialSet {
    static constexpr uint32_t kMaxEntries = 4;

    uint32_t ids[kMaxEntries] = {};
    float weights[kMaxEntries] = {};
    uint32_t count = 0;

    static MaterialSet Single(uint32_t id);

    // a weighted by 1 - t plus b weighted by t. Equal ids merge; past four entries the smallest
    // weights are dropped and the rest renormalized.
    static MaterialSet Blend(const MaterialSet& a, const MaterialSet& b, float t);

    // Each id replaced by map[id]; entries that land on the same id merge.
    template <class Map>
    MaterialSet Remap(const Map& map) const {
        MaterialSet r;
        for (uint32_t i = 0; i < count; ++i) r.Add(map(ids[i]), weights[i]);
        r.Normalize();
        return r;
    }

    float WeightOf(uint32_t id) const;

private:
    void Add(uint32_t id, float weight);  // keeps the largest four
    void Normalize();
};
