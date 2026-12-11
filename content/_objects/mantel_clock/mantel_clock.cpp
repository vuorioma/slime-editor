#include "objects/Objects.h"

namespace Objects {

Object MantelClock(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"face", scene.AddMaterial(Plain("Clock face", {0.95f, 0.93f, 0.88f}, 0.5f))},
        {"black", scene.AddMaterial(Plain("Black", {0.02f, 0.02f, 0.02f}, 0.4f))},
    };
    return Object("MantelClock", LoadShape("mantel_clock"), materials);
}

}  // namespace Objects
