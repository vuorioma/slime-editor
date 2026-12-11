#include "objects/Objects.h"

namespace Objects {

Object Rowboat(Scene& scene) {
    MaterialNames materials = {
        {"hull", scene.AddMaterial(Pbr("Boat wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"trim", scene.AddMaterial(Pbr("Dark trim", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
        {"seat", scene.AddMaterial(Pbr("Boat wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"oar", scene.AddMaterial(Pbr("Boat wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
    };
    return Object("Rowboat", LoadShape("rowboat"), materials);
}

}  // namespace Objects
