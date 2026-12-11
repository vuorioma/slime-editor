#include "objects/Objects.h"

namespace Objects {

Object Owl(Scene& scene) {
    MaterialNames materials = {
        {"branch", scene.AddMaterial(Pbr("Branch bark", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"feather", scene.AddMaterial(Plain("Owl feather", {0.45f, 0.32f, 0.2f}, 0.85f))},
        {"face", scene.AddMaterial(Plain("Owl face", {0.85f, 0.78f, 0.62f}, 0.85f))},
        {"eye", scene.AddMaterial(Plain("Owl eye", {0.95f, 0.7f, 0.1f}, 0.15f))},
        {"pupil", scene.AddMaterial(Plain("Eye black", {0.02f, 0.02f, 0.02f}, 0.1f))},
        {"beak", scene.AddMaterial(Plain("Beak", {0.35f, 0.3f, 0.25f}, 0.4f))},
    };
    return Object("Owl", LoadShape("owl"), materials);
}

}  // namespace Objects
