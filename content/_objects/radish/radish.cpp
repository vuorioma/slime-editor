#include "objects/Objects.h"

namespace Objects {

Object Radish(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Radish white", {0.95f, 0.93f, 0.9f}, 0.5f))},
        {"red", scene.AddMaterial(Plain("Radish red", {0.75f, 0.05f, 0.15f}, 0.25f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
        {"string", scene.AddMaterial(Plain("String", {0.85f, 0.8f, 0.65f}, 0.9f))},
    };
    return Object("Radish", LoadShape("radish"), materials);
}

}  // namespace Objects
