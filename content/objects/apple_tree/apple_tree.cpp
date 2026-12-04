#include "objects/Objects.h"

#include "core/Primitives.h"

namespace Objects {

namespace {

// The tree's materials, by the names its shape paints with.
MaterialNames AppleTreeMaterials(Scene& scene) {
    return {
        {"bark", scene.AddMaterial(Textured("AppleBark", "apple_tree/BarkPine002", 1.0f, 0.9f, 0.8f))},
        {"leaves", scene.AddMaterial(Textured("AppleLeaves", "apple_tree/Hedge001", 1.5f, 0.75f))},
        {"grass", scene.AddMaterial(Textured("AppleGrass", "apple_tree/Grass005", 2.0f, 0.95f))},
        {"apple", scene.AddMaterial(Plain("Apple", {0.62f, 0.06f, 0.04f}, 0.35f))},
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
        Object("AppleForestGround", Primitives::Box({size, 0.5f, size}), {materials.byName.at("grass")}).At({0, -0.25f, 0})};
    // One tree without its grass disc, placed in each cell: moved by up to 2 m and turned any way. It paints no grass,
    // and an Object may name only the materials its shape paints.
    ShapeConstants constants = {{"ground", 0}};
    MaterialNames treeMaterials = materials;
    treeMaterials.byName.erase("grass");
    Object tree("AppleTree", LoadShape("apple_tree", constants), treeMaterials);
    tree.constants = constants;
    for (uint32_t x = 0; x < trees; ++x)
        for (uint32_t z = 0; z < trees; ++z) {
            float3 cell = {((float)x - (trees - 1) * 0.5f) * kAppleForestCell, 0, ((float)z - (trees - 1) * 0.5f) * kAppleForestCell};
            float3 jitter = {2.0f * CellHash(x, z, 0), 0, 2.0f * CellHash(x, z, 1)};
            forest.push_back(tree.At(cell + jitter, 180.0f * CellHash(x, z, 2)));
        }
    return forest;
}

}  // namespace Objects
