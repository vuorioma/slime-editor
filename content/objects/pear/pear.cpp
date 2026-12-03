#include "objects/Objects.h"

namespace Objects {

Object Pear(Scene& scene) {
    MaterialNames materials = {
        {"pear", scene.AddMaterial(Plain("Pear", {0.75f, 0.72f, 0.2f}, 0.45f))},
        {"stem", scene.AddMaterial(Plain("Stem brown", {0.3f, 0.2f, 0.1f}, 0.8f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Pear", LoadShape("pear"), materials);
}

}  // namespace Objects
