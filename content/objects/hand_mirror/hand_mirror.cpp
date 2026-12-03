#include "objects/Objects.h"

namespace Objects {

Object HandMirror(Scene& scene) {
    MaterialNames materials = {
        {"silver", scene.AddMaterial(Plain("Silver", {0.85f, 0.85f, 0.87f}, 0.2f, 1.0f))},
        {"glass", scene.AddMaterial(Plain("Mirror", {0.95f, 0.95f, 0.95f}, 0.02f, 1.0f))},
    };
    return Object("HandMirror", LoadShape("hand_mirror"), materials);
}

}  // namespace Objects
