#include "core/MaterialBuilders.h"

Material Textured(const char* name, const char* texture, float textureScale, float roughness, float tint) {
    Material m;
    m.name = name;
    m.baseColor = {tint, tint, tint};
    m.baseColorTexture = std::string(texture) + "_Albedo";
    m.textureScale = textureScale;
    m.roughness = roughness;
    return m;
}

Material Pbr(const char* name, const char* texture, float textureScale, float tint) {
    Material m = Textured(name, texture, textureScale, 1.0f, tint);
    m.metallic = 1.0f;
    m.ormTexture = std::string(texture) + "_ORM";
    m.normalTexture = std::string(texture) + "_Normal";
    return m;
}

Material Tinted(const char* name, float3 color, const char* texture, float textureScale, float roughness) {
    Material m = Textured(name, texture, textureScale, roughness);
    m.baseColor = color;
    return m;
}

Material Plain(const char* name, float3 color, float roughness, float metallic) {
    Material m;
    m.name = name;
    m.baseColor = color;
    m.roughness = roughness;
    m.metallic = metallic;
    return m;
}

Material Glowing(const char* name, float3 emissive) {
    Material m;
    m.name = name;
    m.baseColor = {};
    m.emissive = emissive;
    return m;
}

Material Glass(const char* name, float3 tint, float tintDistance, float roughness) {
    Material m;
    m.name = name;
    m.roughness = roughness;
    m.transmission = 1.0f;
    m.attenuationColor = tint;
    m.attenuationDistance = tintDistance;
    return m;
}
