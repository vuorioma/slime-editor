#include "materials/Materials.h"

namespace {

// Bulbs glow at this multiple of their color; the demo drew them unlit at their color.
constexpr float kBulbBrightness = 4.0f;

Material Textured(const char* name, const char* texture, float textureScale, float roughness, float tint = 1.0f) {
    Material m;
    m.name = name;
    m.baseColor = {tint, tint, tint};
    m.baseColorTexture = std::string(texture) + "_Albedo";
    m.textureScale = textureScale;
    m.roughness = roughness;
    return m;
}

Material Tinted(const char* name, float3 color, const char* texture, float textureScale, float roughness) {
    Material m = Textured(name, texture, textureScale, roughness);
    m.baseColor = color;
    return m;
}

Material Plain(const char* name, float3 color, float roughness, float metallic = 0.0f) {
    Material m;
    m.name = name;
    m.baseColor = color;
    m.roughness = roughness;
    m.metallic = metallic;
    return m;
}

Material Glowing(const char* name, float3 color) {
    Material m;
    m.name = name;
    m.baseColor = {};
    m.emissive = color * kBulbBrightness;
    return m;
}

}  // namespace

MaterialIds AddMaterials(Scene& scene) {
    MaterialIds ids;
    ids.floorTiles = scene.AddMaterial(Textured("FloorTiles", "FloorTiles", 3, 0.9f));
    ids.plaster = scene.AddMaterial(Tinted("Plaster", {1, 0.96f, 0.9f}, "Plaster", 2, 0.85f));
    ids.brick = scene.AddMaterial(Textured("Brick", "Brick", 1.4f, 0.9f));
    ids.beamWood = scene.AddMaterial(Textured("BeamWood", "BeamWood", 2, 0.7f, 0.85f));
    ids.concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2, 0.85f));
    ids.marble = scene.AddMaterial(Textured("Marble", "Marble", 1, 0.25f));
    ids.crate = scene.AddMaterial(Textured("Crate", "CrateWood", 1.2f, 0.75f));
    ids.crateDark = scene.AddMaterial(Textured("CrateDark", "CrateWood", 1.2f, 0.75f, 0.88f));
    ids.metalOrange = scene.AddMaterial(Tinted("MetalOrange", {1, 0.6f, 0.3f}, "MetalPlates", 1.5f, 0.45f));
    ids.metalBlue = scene.AddMaterial(Tinted("MetalBlue", {0.5f, 0.75f, 1}, "MetalPlates", 1.5f, 0.45f));
    ids.tableWood = scene.AddMaterial(Textured("TableWood", "TableWood", 0.74f, 0.5f));
    ids.darkWood = scene.AddMaterial(Textured("DarkWood", "DarkWood", 1.5f, 0.6f));
    ids.shelfWood = scene.AddMaterial(Textured("ShelfWood", "DarkWood", 1.5f, 0.6f, 0.85f));

    ids.metalDark = scene.AddMaterial(Plain("MetalDark", {0.12f, 0.12f, 0.13f}, 0.35f, 1.0f));
    ids.cord = scene.AddMaterial(Plain("Cord", {0.1f, 0.1f, 0.1f}, 0.8f));
    ids.redPaint = scene.AddMaterial(Plain("RedPaint", {0.8f, 0.1f, 0.1f}, 0.35f));
    ids.iron = scene.AddMaterial(Plain("Iron", {0.25f, 0.24f, 0.23f}, 0.5f, 1.0f));

    ids.bulbWarm = scene.AddMaterial(Glowing("BulbWarm", {1, 0.85f, 0.6f}));
    ids.bulbCool = scene.AddMaterial(Glowing("BulbCool", {0.3f, 0.52f, 1.04f}));

    const std::pair<const char*, float3> covers[] = {
        {"BookRed", {0.55f, 0.12f, 0.1f}}, {"BookBlue", {0.12f, 0.25f, 0.5f}},   {"BookGreen", {0.15f, 0.4f, 0.2f}},
        {"BookTan", {0.7f, 0.6f, 0.35f}},  {"BookPurple", {0.35f, 0.2f, 0.4f}}, {"BookWhite", {0.75f, 0.75f, 0.7f}},
    };
    for (size_t i = 0; i < ids.bookCovers.size(); ++i) ids.bookCovers[i] = scene.AddMaterial(Plain(covers[i].first, covers[i].second, 0.7f));
    return ids;
}
