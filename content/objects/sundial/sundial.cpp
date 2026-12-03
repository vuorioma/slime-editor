#include "objects/Objects.h"

namespace Objects {

Object Sundial(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.75f))},
        {"bronze", scene.AddMaterial(Plain("Bronze", {0.55f, 0.38f, 0.2f}, 0.4f, 1.0f))},
    };
    return Object("Sundial", LoadShape("sundial"), materials);
}

}  // namespace Objects
