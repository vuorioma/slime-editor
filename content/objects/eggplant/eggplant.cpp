#include "objects/Objects.h"

namespace Objects {

Object Eggplant(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Eggplant skin", {0.12f, 0.03f, 0.12f}, 0.15f))},
        {"leaf", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Eggplant", LoadShape("eggplant"), materials);
}

}  // namespace Objects
