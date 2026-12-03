#include "objects/Objects.h"

namespace Objects {

Object IroningBoard(Scene& scene) {
    MaterialNames materials = {
        {"cover", scene.AddMaterial(Plain("Board cover", {0.55f, 0.7f, 0.85f}, 0.9f))},
        {"steel", scene.AddMaterial(Plain("Wire", {0.75f, 0.76f, 0.78f}, 0.25f, 1.0f))},
        {"iron", scene.AddMaterial(Plain("Iron blue", {0.15f, 0.3f, 0.6f}, 0.3f))},
    };
    return Object("IroningBoard", LoadShape("ironing_board"), materials);
}

}  // namespace Objects
