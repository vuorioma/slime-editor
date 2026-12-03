#include "objects/Objects.h"

namespace Objects {

Object PicnicTable(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Weathered wood", "crate/CrateWood", 1.0f, 0.75f))},
    };
    return Object("PicnicTable", LoadShape("picnic_table"), materials);
}

}  // namespace Objects
