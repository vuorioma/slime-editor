#include "objects/Objects.h"

namespace Objects {

Object Signpost(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Wood", "crate/CrateWood", 1.0f, 0.75f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.75f))},
    };
    return Object("Signpost", LoadShape("signpost"), materials);
}

}  // namespace Objects
