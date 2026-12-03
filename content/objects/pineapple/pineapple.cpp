#include "objects/Objects.h"

namespace Objects {

Object Pineapple(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Pineapple skin", {0.7f, 0.5f, 0.15f}, 0.7f))},
        {"leaf", scene.AddMaterial(Plain("Pineapple leaf", {0.18f, 0.4f, 0.2f}, 0.6f))},
    };
    return Object("Pineapple", LoadShape("pineapple"), materials);
}

}  // namespace Objects
