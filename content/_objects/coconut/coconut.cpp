#include "objects/Objects.h"

namespace Objects {

Object Coconut(Scene& scene) {
    MaterialNames materials = {
        {"husk", scene.AddMaterial(Plain("Coconut husk", {0.35f, 0.22f, 0.12f}, 0.9f))},
        {"eye", scene.AddMaterial(Plain("Coconut eye", {0.12f, 0.08f, 0.05f}, 0.7f))},
        {"flesh", scene.AddMaterial(Plain("Coconut flesh", {0.95f, 0.94f, 0.9f}, 0.5f))},
    };
    return Object("Coconut", LoadShape("coconut"), materials);
}

}  // namespace Objects
