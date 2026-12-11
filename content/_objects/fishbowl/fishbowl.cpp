#include "objects/Objects.h"

namespace Objects {

Object Fishbowl(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Pbr("Bowl glass", {.color = {0.9f, 0.95f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
    };
    return Object("Fishbowl", LoadShape("fishbowl"), materials);
}

}  // namespace Objects
