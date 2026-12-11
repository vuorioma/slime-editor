#include "objects/Objects.h"

namespace Objects {

Object Globe(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"land", scene.AddMaterial(Plain("Land", {0.35f, 0.45f, 0.2f}, 0.6f))},
        {"sea", scene.AddMaterial(Plain("Sea", {0.1f, 0.25f, 0.55f}, 0.35f))},
    };
    return Object("Globe", LoadShape("globe"), materials);
}

}  // namespace Objects
