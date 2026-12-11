#include "objects/Objects.h"

namespace Objects {

Object BreadLoaf(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Board wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 0.5f}))},
        {"flour", scene.AddMaterial(Plain("Flour", {0.88f, 0.82f, 0.7f}, 0.95f))},
        {"crust", scene.AddMaterial(Plain("Crust", {0.62f, 0.38f, 0.16f}, 0.75f))},
    };
    return Object("BreadLoaf", LoadShape("bread_loaf"), materials);
}

}  // namespace Objects
