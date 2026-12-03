#include "objects/Objects.h"

namespace Objects {

Object Ladder(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Ladder wood", "dining_table/TableWood", 1.0f, 0.6f))},
    };
    return Object("Ladder", LoadShape("ladder"), materials);
}

}  // namespace Objects
