#include "objects/Objects.h"

namespace Objects {

Object Fishbowl(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Glass("Bowl glass", {0.9f, 0.95f, 0.95f}, 0.3f))},
    };
    return Object("Fishbowl", LoadShape("fishbowl"), materials);
}

}  // namespace Objects
