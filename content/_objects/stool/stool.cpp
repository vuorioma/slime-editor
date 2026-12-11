#include "objects/Objects.h"

namespace Objects {

Object Stool(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Table wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
    };
    return Object("Stool", LoadShape("stool"), materials);
}

}  // namespace Objects
