#include "objects/Objects.h"

namespace Objects {

Object CuttingBoard(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Board wood", "dining_table/TableWood", 0.5f, 0.55f))},
    };
    return Object("CuttingBoard", LoadShape("cutting_board"), materials);
}

}  // namespace Objects
