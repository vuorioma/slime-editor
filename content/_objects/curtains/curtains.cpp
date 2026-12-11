#include "objects/Objects.h"

namespace Objects {

Object Curtains(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"fabric", scene.AddMaterial(Plain("Curtain green", {0.15f, 0.35f, 0.25f}, 0.85f))},
        {"tie", scene.AddMaterial(Plain("Tie gold", {0.85f, 0.65f, 0.25f}, 0.6f))},
    };
    return Object("Curtains", LoadShape("curtains"), materials);
}

}  // namespace Objects
