#include "objects/Objects.h"

namespace Objects {

Object Pallet(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Wood", "crate/CrateWood", 1.0f, 0.75f))},
    };
    return Object("Pallet", LoadShape("pallet"), materials);
}

}  // namespace Objects
