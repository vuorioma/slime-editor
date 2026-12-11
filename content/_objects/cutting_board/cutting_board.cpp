#include "objects/Objects.h"

namespace Objects {

Object CuttingBoard(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Board wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.5f}))},
    };
    return Object("CuttingBoard", LoadShape("cutting_board"), materials);
}

}  // namespace Objects
