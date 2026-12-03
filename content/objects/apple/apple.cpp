#include "objects/Objects.h"

namespace Objects {

Object Apple(Scene& scene) {
    MaterialNames materials = {
        {"apple", scene.AddMaterial(Plain("Apple", {0.65f, 0.05f, 0.05f}, 0.3f))},
        {"stem", scene.AddMaterial(Plain("Stem brown", {0.3f, 0.2f, 0.1f}, 0.8f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Apple", LoadShape("apple"), materials);
}

}  // namespace Objects
