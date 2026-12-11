#include "objects/Objects.h"

namespace Objects {

Object Scarecrow(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Crate wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"sack", scene.AddMaterial(Plain("Sackcloth", {0.65f, 0.55f, 0.38f}, 0.95f))},
        {"dark", scene.AddMaterial(Plain("Dark", {0.04f, 0.04f, 0.04f}, 0.6f))},
        {"straw", scene.AddMaterial(Plain("Straw", {0.78f, 0.65f, 0.3f}, 0.9f))},
        {"shirt", scene.AddMaterial(Plain("Plaid red", {0.5f, 0.1f, 0.08f}, 0.9f))},
    };
    return Object("Scarecrow", LoadShape("scarecrow"), materials);
}

}  // namespace Objects
