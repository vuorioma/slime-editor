#include "objects/Objects.h"

namespace Objects {

Object Plunger(Scene& scene) {
    MaterialNames materials = {
        {"rubber", scene.AddMaterial(Plain("Red rubber", {0.6f, 0.05f, 0.04f}, 0.55f))},
        {"wood", scene.AddMaterial(Pbr("Handle wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.3f}))},
    };
    return Object("Plunger", LoadShape("plunger"), materials);
}

}  // namespace Objects
