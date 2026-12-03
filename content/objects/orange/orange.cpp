#include "objects/Objects.h"

namespace Objects {

Object Orange(Scene& scene) {
    MaterialNames materials = {
        {"peel", scene.AddMaterial(Plain("Orange peel", {0.95f, 0.45f, 0.05f}, 0.45f))},
        {"stem", scene.AddMaterial(Plain("Stem brown", {0.3f, 0.2f, 0.1f}, 0.8f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Orange", LoadShape("orange"), materials);
}

}  // namespace Objects
