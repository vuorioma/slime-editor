#include "objects/Objects.h"

namespace Objects {

Object Backpack(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Pack orange", {0.85f, 0.35f, 0.1f}, 0.8f))},
        {"strap", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"mat", scene.AddMaterial(Plain("Mat blue", {0.15f, 0.35f, 0.6f}, 0.7f))},
        {"buckle", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("Backpack", LoadShape("backpack"), materials);
}

}  // namespace Objects
