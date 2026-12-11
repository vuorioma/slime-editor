#include "objects/Objects.h"

#include "core/Primitives.h"

namespace Objects {

namespace {

// The tree's materials, by the names its shape paints with.
MaterialNames AppleTreeMaterials(Scene& scene) {
    return {
        {"bark", scene.AddMaterial(Pbr("AppleBark", {.color = {0.8f, 0.8f, 0.8f}, .colorTexture = "apple_tree/BarkPine002_Albedo", .roughness = 0.9f, .scale = 1.0f}))},
        {"leaves", scene.AddMaterial(Pbr("AppleLeaves", {.colorTexture = "apple_tree/Hedge001_Albedo", .roughness = 0.75f, .scale = 1.5f}))},
        {"lawn", scene.AddMaterial(Pbr("AppleGrass", {.colorTexture = "apple_tree/Grass005_Albedo", .roughness = 0.95f, .scale = 2.0f}))},
        {"apple-skin", scene.AddMaterial(Plain("Apple", {0.62f, 0.06f, 0.04f}, 0.35f))},
        {"stem", scene.AddMaterial(Plain("Apple stem", {0.2f, 0.13f, 0.07f}, 0.8f))},
    };
}

// A number in [-1, 1] for a forest cell and a draw, the same each time.
float CellHash(uint32_t x, uint32_t z, uint32_t draw) {
    uint32_t h = x * 374761393u + z * 668265263u + draw * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (float)(h & 16777215u) / 8388607.5f - 1.0f;
}

}  // namespace

Object AppleTree(Scene& scene) {
    return Object("AppleTree", LoadShape("apple_tree"), AppleTreeMaterials(scene));
}

std::vector<Object> AppleForest(Scene& scene, uint32_t trees) {
    MaterialNames materials = AppleTreeMaterials(scene);
    float size = kAppleForestCell * (float)trees;
    // A square of grass, its top at Y = 0.
    std::vector<Object> forest = {
        Object("AppleForestGround", Primitives::Box({size, 0.5f, size}), {materials.byName.at("lawn")}).At({0, -0.25f, 0})};
    // One tree without its grass disc, placed in each cell: moved by up to 2 m and turned any way.
    Object tree("AppleTree", LoadShape("apple_tree"), {{"ground", 0}}, materials);
    for (uint32_t x = 0; x < trees; ++x)
        for (uint32_t z = 0; z < trees; ++z) {
            float3 cell = {((float)x - (trees - 1) * 0.5f) * kAppleForestCell, 0, ((float)z - (trees - 1) * 0.5f) * kAppleForestCell};
            float3 jitter = {2.0f * CellHash(x, z, 0), 0, 2.0f * CellHash(x, z, 1)};
            forest.push_back(tree.At(cell + jitter, 180.0f * CellHash(x, z, 2)));
        }
    return forest;
}

}  // namespace Objects
