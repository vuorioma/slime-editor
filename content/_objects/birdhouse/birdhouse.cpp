#include "objects/Objects.h"

namespace Objects {

Object Birdhouse(Scene& scene) {
    MaterialNames materials = {
        {"pole", scene.AddMaterial(Plain("Pole green", {0.15f, 0.25f, 0.15f}, 0.5f))},
        {"wood", scene.AddMaterial(Pbr("Weathered wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"perch", scene.AddMaterial(Plain("Perch", {0.4f, 0.28f, 0.15f}, 0.7f))},
        {"roof", scene.AddMaterial(Plain("Roof red", {0.55f, 0.12f, 0.08f}, 0.6f))},
    };
    return Object("Birdhouse", LoadShape("birdhouse"), materials);
}

}  // namespace Objects
