#include "objects/Objects.h"

namespace Objects {

Object RoundShield(Scene& scene) {
    MaterialNames materials = {
        {"cream", scene.AddMaterial(Plain("Shield cream", {0.88f, 0.82f, 0.68f}, 0.6f))},
        {"red", scene.AddMaterial(Plain("Shield red", {0.6f, 0.07f, 0.05f}, 0.6f))},
        {"iron", scene.AddMaterial(Plain("Iron", {0.18f, 0.18f, 0.19f}, 0.55f, 1.0f))},
    };
    return Object("RoundShield", LoadShape("round_shield"), materials);
}

}  // namespace Objects
