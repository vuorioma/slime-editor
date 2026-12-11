#include "objects/Objects.h"

namespace Objects {

Object Hourglass(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"glass", scene.AddMaterial(Pbr("Hourglass glass", {.color = {0.97f, 0.97f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"sand", scene.AddMaterial(Plain("Sand", {0.85f, 0.7f, 0.45f}, 0.9f))},
    };
    return Object("Hourglass", LoadShape("hourglass"), materials);
}

}  // namespace Objects
