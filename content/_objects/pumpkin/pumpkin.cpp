#include "objects/Objects.h"

namespace Objects {

Object Pumpkin(Scene& scene) {
    MaterialNames materials = {
        {"pumpkin", scene.AddMaterial(Plain("Pumpkin", {0.9f, 0.42f, 0.06f}, 0.5f))},
        {"stem", scene.AddMaterial(Plain("Pumpkin stem", {0.35f, 0.33f, 0.15f}, 0.8f))},
    };
    return Object("Pumpkin", LoadShape("pumpkin"), materials);
}

}  // namespace Objects
