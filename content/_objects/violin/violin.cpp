#include "objects/Objects.h"

namespace Objects {

Object Violin(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Violin wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.3f, .scale = 0.4f}))},
        {"ebony", scene.AddMaterial(Plain("Ebony", {0.02f, 0.02f, 0.02f}, 0.3f))},
        {"bridge", scene.AddMaterial(Plain("Maple", {0.85f, 0.7f, 0.5f}, 0.6f))},
        {"string", scene.AddMaterial(Plain("String", {0.8f, 0.78f, 0.7f}, 0.25f, 1.0f))},
        {"hair", scene.AddMaterial(Plain("Bow hair", {0.95f, 0.94f, 0.9f}, 0.8f))},
    };
    return Object("Violin", LoadShape("violin"), materials);
}

}  // namespace Objects
