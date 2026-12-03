#include "objects/Objects.h"

namespace Objects {

Object Cucumber(Scene& scene) {
    MaterialNames materials = {
        {"skin", scene.AddMaterial(Plain("Cucumber skin", {0.1f, 0.3f, 0.08f}, 0.4f))},
        {"flesh", scene.AddMaterial(Plain("Cucumber flesh", {0.75f, 0.85f, 0.55f}, 0.5f))},
        {"seed", scene.AddMaterial(Plain("Cucumber seed", {0.9f, 0.9f, 0.75f}, 0.5f))},
    };
    return Object("Cucumber", LoadShape("cucumber"), materials);
}

}  // namespace Objects
