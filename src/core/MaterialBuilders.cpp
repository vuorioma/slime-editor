#include "core/MaterialBuilders.h"

Material Pbr(const char* name, const PbrValues& values) {
    Material m;
    m.name = name;
    m.baseColor = values.color;
    m.baseColorTexture = values.colorTexture;
    m.roughness = values.roughness;
    m.metallic = values.metallic;
    m.emissive = values.emission;
    m.emissiveTexture = values.emissionTexture;
    m.alpha = values.alpha;
    m.textureScale = values.scale;
    return m;
}

Material Plain(const char* name, float3 color, float roughness, float metallic) {
    return Pbr(name, {.color = color, .roughness = roughness, .metallic = metallic});
}
