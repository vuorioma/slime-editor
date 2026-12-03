#include "objects/Objects.h"

namespace Objects {

Object Carrot(Scene& scene) {
    MaterialNames materials = {
        {"carrot", scene.AddMaterial(Plain("Carrot", {0.9f, 0.38f, 0.05f}, 0.6f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Carrot", LoadShape("carrot"), materials);
}

}  // namespace Objects
