#include "core/MaterialSet.h"

MaterialSet MaterialSet::Single(uint32_t id) {
    MaterialSet s;
    s.ids[0] = id;
    s.weights[0] = 1.0f;
    s.count = 1;
    return s;
}

MaterialSet MaterialSet::Blend(const MaterialSet& a, const MaterialSet& b, float t) {
    if (t <= 0.0f) return a;
    if (t >= 1.0f) return b;
    MaterialSet r;
    for (uint32_t i = 0; i < a.count; ++i) r.Add(a.ids[i], a.weights[i] * (1.0f - t));
    for (uint32_t i = 0; i < b.count; ++i) r.Add(b.ids[i], b.weights[i] * t);
    r.Normalize();
    return r;
}

float MaterialSet::WeightOf(uint32_t id) const {
    for (uint32_t i = 0; i < count; ++i)
        if (ids[i] == id) return weights[i];
    return 0.0f;
}

void MaterialSet::Add(uint32_t id, float weight) {
    for (uint32_t i = 0; i < count; ++i) {
        if (ids[i] == id) {
            weights[i] += weight;
            return;
        }
    }
    if (count < kMaxEntries) {
        ids[count] = id;
        weights[count] = weight;
        ++count;
        return;
    }
    uint32_t smallest = 0;
    for (uint32_t i = 1; i < count; ++i)
        if (weights[i] < weights[smallest]) smallest = i;
    if (weight > weights[smallest]) {
        ids[smallest] = id;
        weights[smallest] = weight;
    }
}

void MaterialSet::Normalize() {
    float total = 0.0f;
    for (uint32_t i = 0; i < count; ++i) total += weights[i];
    if (total <= 0.0f) return;
    for (uint32_t i = 0; i < count; ++i) weights[i] /= total;
}
