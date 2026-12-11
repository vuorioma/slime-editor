#include "objects/Objects.h"

namespace Objects {

Object Canoe(Scene& scene) {
    MaterialNames materials = {
        {"hull", scene.AddMaterial(Plain("Canoe green", {0.1f, 0.35f, 0.2f}, 0.3f))},
        {"wood", scene.AddMaterial(Pbr("Boat wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
    };
    return Object("Canoe", LoadShape("canoe"), materials);
}

}  // namespace Objects
