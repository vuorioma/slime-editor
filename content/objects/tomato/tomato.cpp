#include "objects/Objects.h"

namespace Objects {

Object Tomato(Scene& scene) {
    MaterialNames materials = {
        {"tomato", scene.AddMaterial(Plain("Tomato", {0.75f, 0.06f, 0.03f}, 0.2f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Tomato", LoadShape("tomato"), materials);
}

}  // namespace Objects
