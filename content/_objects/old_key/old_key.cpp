#include "objects/Objects.h"

namespace Objects {

Object OldKey(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Iron", {0.22f, 0.22f, 0.23f}, 0.6f, 1.0f))},
    };
    return Object("OldKey", LoadShape("old_key"), materials);
}

}  // namespace Objects
