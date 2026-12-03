#include "objects/Objects.h"

namespace Objects {

Object RubberDuck(Scene& scene) {
    MaterialNames materials = {
        {"yellow", scene.AddMaterial(Plain("Duck yellow", {0.98f, 0.8f, 0.1f}, 0.3f))},
        {"orange", scene.AddMaterial(Plain("Beak orange", {0.95f, 0.4f, 0.05f}, 0.3f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("RubberDuck", LoadShape("rubber_duck"), materials);
}

}  // namespace Objects
