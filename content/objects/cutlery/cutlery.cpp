#include "objects/Objects.h"

namespace Objects {

Object Cutlery(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Cutlery steel", {0.75f, 0.75f, 0.77f}, 0.2f, 1.0f))},
        {"handle", scene.AddMaterial(Plain("Knife handle", {0.1f, 0.07f, 0.05f}, 0.4f))},
    };
    return Object("Cutlery", LoadShape("cutlery"), materials);
}

}  // namespace Objects
