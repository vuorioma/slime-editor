#include "objects/Objects.h"

namespace Objects {

Object Bicycle(Scene& scene) {
    MaterialNames materials = {
        {"tire", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
        {"frame", scene.AddMaterial(Plain("Frame blue", {0.06f, 0.2f, 0.55f}, 0.3f, 0.4f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("Bicycle", LoadShape("bicycle"), materials);
}

}  // namespace Objects
