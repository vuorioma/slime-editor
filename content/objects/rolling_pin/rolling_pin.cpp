#include "objects/Objects.h"

namespace Objects {

Object RollingPin(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Beech", "dining_table/TableWood", 1.0f, 0.55f))},
    };
    return Object("RollingPin", LoadShape("rolling_pin"), materials);
}

}  // namespace Objects
