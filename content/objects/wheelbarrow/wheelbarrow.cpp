#include "objects/Objects.h"

namespace Objects {

Object Wheelbarrow(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Barrow green", {0.1f, 0.35f, 0.15f}, 0.4f, 0.3f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"rubber", scene.AddMaterial(Plain("Dark", {0.04f, 0.04f, 0.04f}, 0.6f))},
        {"grip", scene.AddMaterial(Plain("Grip red", {0.6f, 0.05f, 0.04f}, 0.6f))},
    };
    return Object("Wheelbarrow", LoadShape("wheelbarrow"), materials);
}

}  // namespace Objects
