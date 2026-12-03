#include "objects/Objects.h"

namespace Objects {

Object Donut(Scene& scene) {
    MaterialNames materials = {
        {"dough", scene.AddMaterial(Plain("Dough", {0.8f, 0.55f, 0.25f}, 0.6f))},
        {"icing", scene.AddMaterial(Plain("Pink icing", {0.95f, 0.55f, 0.7f}, 0.25f))},
        {"red", scene.AddMaterial(Plain("Sprinkle red", {0.85f, 0.1f, 0.1f}, 0.4f))},
        {"blue", scene.AddMaterial(Plain("Sprinkle blue", {0.15f, 0.4f, 0.9f}, 0.4f))},
    };
    return Object("Donut", LoadShape("donut"), materials);
}

}  // namespace Objects
