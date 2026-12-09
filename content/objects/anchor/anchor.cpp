#include "objects/Objects.h"

namespace Objects {

Object Anchor(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Iron", {0.22f, 0.22f, 0.23f}, 0.6f, 1.0f))},
    };
    return Object("Anchor", LoadShape("anchor"), materials);
}

}  // namespace Objects
