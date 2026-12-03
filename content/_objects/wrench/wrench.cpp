#include "objects/Objects.h"

namespace Objects {

Object Wrench(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
    };
    return Object("Wrench", LoadShape("wrench"), materials);
}

}  // namespace Objects
