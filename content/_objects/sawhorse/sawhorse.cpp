#include "objects/Objects.h"

namespace Objects {

Object Sawhorse(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
        {"plank", scene.AddMaterial(Pbr("Plank", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.6f, .scale = 1.0f}))},
    };
    return Object("Sawhorse", LoadShape("sawhorse"), materials);
}

}  // namespace Objects
