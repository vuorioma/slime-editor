#include "objects/Objects.h"

namespace Objects {

Object Avocado(Scene& scene) {
    MaterialNames materials = {
        {"flesh", scene.AddMaterial(Plain("Avocado flesh", {0.65f, 0.8f, 0.3f}, 0.4f))},
        {"pale", scene.AddMaterial(Plain("Avocado pale", {0.9f, 0.9f, 0.45f}, 0.4f))},
        {"skin", scene.AddMaterial(Plain("Avocado skin", {0.08f, 0.12f, 0.05f}, 0.6f))},
        {"stone", scene.AddMaterial(Plain("Avocado stone", {0.4f, 0.22f, 0.1f}, 0.3f))},
    };
    return Object("Avocado", LoadShape("avocado"), materials);
}

}  // namespace Objects
