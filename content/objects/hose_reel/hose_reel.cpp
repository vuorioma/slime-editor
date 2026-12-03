#include "objects/Objects.h"

namespace Objects {

Object HoseReel(Scene& scene) {
    MaterialNames materials = {
        {"plastic", scene.AddMaterial(Plain("Garden green", {0.12f, 0.45f, 0.15f}, 0.45f))},
        {"hose", scene.AddMaterial(Plain("Hose yellow", {0.85f, 0.7f, 0.1f}, 0.5f))},
        {"steel", scene.AddMaterial(Plain("Tool steel", {0.45f, 0.46f, 0.48f}, 0.35f, 1.0f))},
        {"nozzle", scene.AddMaterial(Plain("Nozzle orange", {0.9f, 0.4f, 0.05f}, 0.4f))},
    };
    return Object("HoseReel", LoadShape("hose_reel"), materials);
}

}  // namespace Objects
