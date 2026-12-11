#include "objects/Objects.h"

namespace Objects {

Object Armchair(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Armchair velvet", {0.45f, 0.1f, 0.12f}, 0.85f))},
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "armchair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
    };
    return Object("Armchair", LoadShape("armchair"), materials);
}

}  // namespace Objects
