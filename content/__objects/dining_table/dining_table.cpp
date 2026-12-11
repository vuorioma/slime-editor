#include "objects/Objects.h"

namespace Objects {

Object DiningTable(Scene& scene) {
    uint32_t wood = scene.AddMaterial(Pbr("TableWood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.5f, .scale = 0.74f}));
    return Object("DiningTable", LoadShape("dining_table"), MaterialNames{{"wood", wood}});
}

}  // namespace Objects
