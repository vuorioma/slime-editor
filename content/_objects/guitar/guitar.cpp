#include "objects/Objects.h"

namespace Objects {

Object Guitar(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Spruce", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.4f, .scale = 0.6f}))},
        {"dark", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
        {"ivory", scene.AddMaterial(Plain("Ivory", {0.9f, 0.86f, 0.76f}, 0.4f))},
        {"metal", scene.AddMaterial(Plain("String metal", {0.8f, 0.78f, 0.7f}, 0.25f, 1.0f))},
    };
    return Object("Guitar", LoadShape("guitar"), materials);
}

}  // namespace Objects
