#include "objects/Objects.h"

namespace Objects {

Object CookingPot(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Pot steel", {0.7f, 0.7f, 0.72f}, 0.25f, 1.0f))},
        {"knob", scene.AddMaterial(Plain("Black knob", {0.05f, 0.05f, 0.05f}, 0.5f))},
    };
    return Object("CookingPot", LoadShape("cooking_pot"), materials);
}

}  // namespace Objects
