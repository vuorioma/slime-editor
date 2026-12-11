#include "objects/Objects.h"

namespace Objects {

Object Axe(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Tool handle", {.colorTexture = "axe/TableWood_Albedo", .roughness = 0.55f, .scale = 0.3f}))},
        {"edge", scene.AddMaterial(Plain("Polished edge", {0.85f, 0.85f, 0.87f}, 0.12f, 1.0f))},
        {"steel", scene.AddMaterial(Plain("Axe steel", {0.25f, 0.25f, 0.27f}, 0.45f, 1.0f))},
    };
    return Object("Axe", LoadShape("axe"), materials);
}

}  // namespace Objects
