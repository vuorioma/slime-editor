#include "objects/Objects.h"

namespace Objects {

Object Umbrella(Scene& scene) {
    MaterialNames materials = {
        {"canopy", scene.AddMaterial(Plain("Umbrella canopy", {0.7f, 0.06f, 0.06f}, 0.6f))},
        {"metal", scene.AddMaterial(Plain("Umbrella metal", {0.7f, 0.7f, 0.72f}, 0.3f, 1.0f))},
        {"handle", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
    };
    return Object("Umbrella", LoadShape("umbrella"), materials);
}

}  // namespace Objects
