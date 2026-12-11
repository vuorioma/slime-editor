#include "objects/Objects.h"

namespace Objects {

Object CoatRack(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"felt", scene.AddMaterial(Plain("Felt grey", {0.25f, 0.25f, 0.27f}, 0.9f))},
        {"scarf", scene.AddMaterial(Plain("Scarf red", {0.6f, 0.08f, 0.08f}, 0.9f))},
    };
    return Object("CoatRack", LoadShape("coat_rack"), materials);
}

}  // namespace Objects
