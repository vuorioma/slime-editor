#include "objects/Objects.h"

namespace Objects {

Object Cherries(Scene& scene) {
    MaterialNames materials = {
        {"cherry", scene.AddMaterial(Plain("Cherry", {0.45f, 0.02f, 0.05f}, 0.12f))},
        {"stem", scene.AddMaterial(Plain("Stem brown", {0.3f, 0.2f, 0.1f}, 0.8f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Cherries", LoadShape("cherries"), materials);
}

}  // namespace Objects
