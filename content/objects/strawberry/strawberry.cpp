#include "objects/Objects.h"

namespace Objects {

Object Strawberry(Scene& scene) {
    MaterialNames materials = {
        {"seed", scene.AddMaterial(Plain("Strawberry seed", {0.95f, 0.85f, 0.4f}, 0.5f))},
        {"berry", scene.AddMaterial(Plain("Strawberry", {0.8f, 0.05f, 0.08f}, 0.3f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Strawberry", LoadShape("strawberry"), materials);
}

}  // namespace Objects
