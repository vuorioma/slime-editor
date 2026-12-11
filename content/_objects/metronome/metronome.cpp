#include "objects/Objects.h"

namespace Objects {

Object Metronome(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Case wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.5f, .scale = 0.4f}))},
        {"scale", scene.AddMaterial(Plain("Scale", {0.92f, 0.9f, 0.85f}, 0.5f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.7f, 0.71f, 0.72f}, 0.25f, 1.0f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.88f, 0.68f, 0.3f}, 0.2f, 1.0f))},
    };
    return Object("Metronome", LoadShape("metronome"), materials);
}

}  // namespace Objects
