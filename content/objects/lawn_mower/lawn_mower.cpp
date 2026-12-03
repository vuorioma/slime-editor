#include "objects/Objects.h"

namespace Objects {

Object LawnMower(Scene& scene) {
    MaterialNames materials = {
        {"deck", scene.AddMaterial(Plain("Mower red", {0.75f, 0.08f, 0.06f}, 0.3f, 0.5f))},
        {"tyre", scene.AddMaterial(Plain("Tyre", {0.04f, 0.04f, 0.04f}, 0.85f))},
        {"hub", scene.AddMaterial(Plain("Hub yellow", {0.9f, 0.75f, 0.1f}, 0.4f))},
        {"engine", scene.AddMaterial(Plain("Tool steel", {0.45f, 0.46f, 0.48f}, 0.35f, 1.0f))},
        {"black", scene.AddMaterial(Plain("Black", {0.05f, 0.05f, 0.05f}, 0.5f))},
    };
    return Object("LawnMower", LoadShape("lawn_mower"), materials);
}

}  // namespace Objects
