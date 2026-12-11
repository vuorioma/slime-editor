#include "objects/Objects.h"

namespace Objects {

Object MoonLamp(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"glow", scene.AddMaterial(Pbr("Moon glow", {.color = {}, .emission = {3.0f, 2.7f, 1.6f}}))},
    };
    return Object("MoonLamp", LoadShape("moon_lamp"), materials);
}

}  // namespace Objects
