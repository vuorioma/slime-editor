#include "objects/Objects.h"

namespace Objects {

Object Anvil(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Plain("Stump", {0.3f, 0.2f, 0.12f}, 0.9f))},
        {"iron", scene.AddMaterial(Plain("Iron", {0.15f, 0.15f, 0.16f}, 0.5f, 1.0f))},
    };
    return Object("Anvil", LoadShape("anvil"), materials);
}

}  // namespace Objects
