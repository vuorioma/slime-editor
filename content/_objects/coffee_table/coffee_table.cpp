#include "objects/Objects.h"

namespace Objects {

Object CoffeeTable(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Table wood", {.colorTexture = "dining_table/TableWood_Albedo", .roughness = 0.55f, .scale = 1.0f}))},
        {"glass", scene.AddMaterial(Pbr("Shelf glass", {.color = {0.85f, 0.95f, 0.92f}, .roughness = 0.02f, .alpha = 0.0f}))},
    };
    return Object("CoffeeTable", LoadShape("coffee_table"), materials);
}

}  // namespace Objects
