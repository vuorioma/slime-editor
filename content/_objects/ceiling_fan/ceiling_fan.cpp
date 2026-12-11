#include "objects/Objects.h"

namespace Objects {

Object CeilingFan(Scene& scene) {
    MaterialNames materials = {
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"glass", scene.AddMaterial(Pbr("Bowl glass", {.color = {0.95f, 0.92f, 0.85f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"bulb", scene.AddMaterial(Pbr("Fan bulb", {.color = {}, .emission = {8.0f, 7.0f, 5.0f}}))},
        {"blade", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
    };
    return Object("CeilingFan", LoadShape("ceiling_fan"), materials);
}

}  // namespace Objects
