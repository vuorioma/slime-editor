#include "objects/Objects.h"

namespace Objects {

Object Rock(Scene& scene) {
    MaterialNames materials = {
        {"moss", scene.AddMaterial(Plain("Moss", {0.22f, 0.32f, 0.1f}, 0.9f))},
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f, 0.8f))},
    };
    return Object("Rock", LoadShape("rock"), materials);
}

}  // namespace Objects
