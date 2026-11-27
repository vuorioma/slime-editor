#pragma once

// Builders for the common kinds of Material, for content/materials/ and for scenes that define
// their own. Texture is a stem from the texture library: Textured("Brick", "Brick", ...) uses
// Brick_Albedo.

#include "core/Scene.h"

// A base color texture, darkened by tint.
Material Textured(const char* name, const char* texture, float textureScale, float roughness, float tint = 1.0f);

// A base color texture, multiplied by color.
Material Tinted(const char* name, float3 color, const char* texture, float textureScale, float roughness);

// A single color, no texture.
Material Plain(const char* name, float3 color, float roughness, float metallic = 0.0f);

// Black, lit only by its own emissive glow.
Material Glowing(const char* name, float3 emissive);
