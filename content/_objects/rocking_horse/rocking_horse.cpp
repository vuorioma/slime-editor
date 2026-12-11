#include "objects/Objects.h"

namespace Objects {

Object RockingHorse(Scene& scene) {
    MaterialNames materials = {
        {"rocker", scene.AddMaterial(Pbr("Rocker wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.5f, .scale = 0.5f}))},
        {"wood", scene.AddMaterial(Pbr("Toy wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.5f}))},
        {"mane", scene.AddMaterial(Plain("Yarn", {0.15f, 0.1f, 0.06f}, 0.95f))},
        {"saddle", scene.AddMaterial(Plain("Saddle red", {0.6f, 0.06f, 0.05f}, 0.5f))},
    };
    return Object("RockingHorse", LoadShape("rocking_horse"), materials);
}

}  // namespace Objects
