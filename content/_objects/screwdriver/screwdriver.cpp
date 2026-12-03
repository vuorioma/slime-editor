#include "objects/Objects.h"

namespace Objects {

Object Screwdriver(Scene& scene) {
    MaterialNames materials = {
        {"handle", scene.AddMaterial(Plain("Screwdriver handle", {0.7f, 0.06f, 0.04f}, 0.25f))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("Screwdriver", LoadShape("screwdriver"), materials);
}

}  // namespace Objects
