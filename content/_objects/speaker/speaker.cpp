#include "objects/Objects.h"

namespace Objects {

Object Speaker(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Walnut", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
        {"baffle", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
        {"cone", scene.AddMaterial(Plain("Cone paper", {0.12f, 0.12f, 0.12f}, 0.8f))},
        {"surround", scene.AddMaterial(Plain("Rubber", {0.04f, 0.04f, 0.04f}, 0.6f))},
        {"cap", scene.AddMaterial(Plain("Dome silver", {0.7f, 0.7f, 0.72f}, 0.25f, 1.0f))},
    };
    return Object("Speaker", LoadShape("speaker"), materials);
}

}  // namespace Objects
