#include "objects/Objects.h"

namespace Objects {

Object Staircase(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"rail", scene.AddMaterial(Pbr("Rail wood", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.5f, .scale = 1.0f}))},
    };
    return Object("Staircase", LoadShape("staircase"), materials);
}

}  // namespace Objects
