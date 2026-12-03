#include "objects/Objects.h"

namespace Objects {

Object Rowboat(Scene& scene) {
    MaterialNames materials = {
        {"hull", scene.AddMaterial(Textured("Boat wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"trim", scene.AddMaterial(Textured("Dark trim", "chair/DarkWood", 1.0f, 0.6f))},
        {"seat", scene.AddMaterial(Textured("Boat wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"oar", scene.AddMaterial(Textured("Boat wood", "dining_table/TableWood", 1.0f, 0.55f))},
    };
    return Object("Rowboat", LoadShape("rowboat"), materials);
}

}  // namespace Objects
