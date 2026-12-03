#include "objects/Objects.h"

namespace Objects {

Object Stool(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Table wood", "dining_table/TableWood", 1.0f, 0.55f))},
    };
    return Object("Stool", LoadShape("stool"), materials);
}

}  // namespace Objects
