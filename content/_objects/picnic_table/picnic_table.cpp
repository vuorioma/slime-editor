#include "objects/Objects.h"

namespace Objects {

Object PicnicTable(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Weathered wood", {.colorTexture = "crate/CrateWood_Albedo", .roughness = 0.75f, .scale = 1.0f}))},
    };
    return Object("PicnicTable", LoadShape("picnic_table"), materials);
}

}  // namespace Objects
