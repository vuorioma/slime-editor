#include "objects/Objects.h"

namespace Objects {

Object RollingPin(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Beech", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
    };
    return Object("RollingPin", LoadShape("rolling_pin"), materials);
}

}  // namespace Objects
