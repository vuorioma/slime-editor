#pragma once

// Builders of Materials, for the object library and for scenes that define their own. A texture is a stem from the
// texture library: "crate/CrateWood_Albedo" is the object crate's CrateWood_Albedo.

#include "core/Scene.h"

#include <string>

// The values of a .slime material (slime/docs/SKILL.md, Part 5), with its defaults: a texture, when given, multiplies
// its value. Emission glows only above 0, and alpha makes it transparent only below 1.
struct PbrValues {
    float3 color = {1, 1, 1};
    std::string colorTexture;
    float roughness = 0.6f;
    float metallic = 0.0f;
    float3 emission = {};
    std::string emissionTexture;
    float alpha = 1.0f;
    float scale = 1.0f;  // the meters one repeat of its textures covers
};
Material Pbr(const char* name, const PbrValues& values);

// A single color, no texture.
Material Plain(const char* name, float3 color, float roughness, float metallic = 0.0f);
