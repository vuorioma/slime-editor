#include "objects/Objects.h"

namespace Objects {

Object FlowerBed(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Crate wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"soil", scene.AddMaterial(Plain("Soil", {0.12f, 0.08f, 0.05f}, 0.95f))},
        {"stem", scene.AddMaterial(Plain("Tulip green", {0.2f, 0.45f, 0.15f}, 0.6f))},
        {"bloom", scene.AddMaterial(Plain("Tulip red", {0.8f, 0.07f, 0.08f}, 0.45f))},
    };
    return Object("FlowerBed", LoadShape("flower_bed"), materials);
}

}  // namespace Objects
