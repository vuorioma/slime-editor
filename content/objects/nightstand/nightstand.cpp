#include "objects/Objects.h"

namespace Objects {

Object Nightstand(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Table wood", "dining_table/TableWood", 1.0f, 0.55f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
    };
    return Object("Nightstand", LoadShape("nightstand"), materials);
}

}  // namespace Objects
