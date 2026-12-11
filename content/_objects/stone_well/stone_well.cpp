#include "objects/Objects.h"

namespace Objects {

Object StoneWell(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.75f, 0.75f, 0.75f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"water", scene.AddMaterial(Plain("Well water", {0.02f, 0.04f, 0.05f}, 0.05f))},
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"roof", scene.AddMaterial(Plain("Shingles", {0.35f, 0.22f, 0.15f}, 0.8f))},
        {"rope", scene.AddMaterial(Plain("Rope", {0.75f, 0.68f, 0.5f}, 0.9f))},
    };
    return Object("StoneWell", LoadShape("stone_well"), materials);
}

}  // namespace Objects
