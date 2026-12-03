#include "objects/Objects.h"

namespace Objects {

Object Stapler(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.04f, 0.04f, 0.045f}, 0.35f))},
        {"steel", scene.AddMaterial(Plain("Chrome", {0.8f, 0.8f, 0.82f}, 0.15f, 1.0f))},
    };
    return Object("Stapler", LoadShape("stapler"), materials);
}

}  // namespace Objects
