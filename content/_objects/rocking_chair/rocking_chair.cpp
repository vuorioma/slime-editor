#include "objects/Objects.h"

namespace Objects {

Object RockingChair(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Dark wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.5f}))},
    };
    return Object("RockingChair", LoadShape("rocking_chair"), materials);
}

}  // namespace Objects
