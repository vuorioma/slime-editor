#include "objects/Objects.h"

namespace Objects {

Object Plunger(Scene& scene) {
    MaterialNames materials = {
        {"rubber", scene.AddMaterial(Plain("Red rubber", {0.6f, 0.05f, 0.04f}, 0.55f))},
        {"wood", scene.AddMaterial(Textured("Handle wood", "dining_table/TableWood", 0.3f, 0.5f))},
    };
    return Object("Plunger", LoadShape("plunger"), materials);
}

}  // namespace Objects
