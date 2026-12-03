#include "objects/Objects.h"

namespace Objects {

Object Scissors(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
        {"grip", scene.AddMaterial(Plain("Grip blue", {0.1f, 0.3f, 0.75f}, 0.4f))},
    };
    return Object("Scissors", LoadShape("scissors"), materials);
}

}  // namespace Objects
