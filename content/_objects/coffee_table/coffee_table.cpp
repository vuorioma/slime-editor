#include "objects/Objects.h"

namespace Objects {

Object CoffeeTable(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Table wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"glass", scene.AddMaterial(Glass("Shelf glass", {0.85f, 0.95f, 0.92f}, 0.3f))},
    };
    return Object("CoffeeTable", LoadShape("coffee_table"), materials);
}

}  // namespace Objects
