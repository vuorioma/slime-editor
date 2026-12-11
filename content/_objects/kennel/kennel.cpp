#include "objects/Objects.h"

namespace Objects {

Object Kennel(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"roof", scene.AddMaterial(Plain("Roof red", {0.55f, 0.12f, 0.08f}, 0.6f))},
        {"sign", scene.AddMaterial(Plain("Sign white", {0.9f, 0.9f, 0.86f}, 0.6f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.25f, 1.0f))},
    };
    return Object("Kennel", LoadShape("kennel"), materials);
}

}  // namespace Objects
