#include "objects/Objects.h"

namespace Objects {

Object Desk(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Table wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("Desk", LoadShape("desk"), materials);
}

}  // namespace Objects
