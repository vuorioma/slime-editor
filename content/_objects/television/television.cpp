#include "objects/Objects.h"

namespace Objects {

Object Television(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Walnut", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
        {"trim", scene.AddMaterial(Plain("Brushed steel", {0.6f, 0.6f, 0.62f}, 0.35f, 1.0f))},
        {"black", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
        {"screen", scene.AddMaterial(Plain("Screen", {0.02f, 0.03f, 0.05f}, 0.05f))},
        {"led", scene.AddMaterial(Pbr("Standby", {.color = {}, .emission = {3.0f, 0.2f, 0.1f}}))},
    };
    return Object("Television", LoadShape("television"), materials);
}

}  // namespace Objects
