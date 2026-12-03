#include "objects/Objects.h"

namespace Objects {

Object Sawhorse(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Wood", "crate/CrateWood", 1.0f, 0.75f))},
        {"plank", scene.AddMaterial(Textured("Plank", "dining_table/TableWood", 1.0f, 0.6f))},
    };
    return Object("Sawhorse", LoadShape("sawhorse"), materials);
}

}  // namespace Objects
