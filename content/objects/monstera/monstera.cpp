#include "objects/Objects.h"

namespace Objects {

Object Monstera(Scene& scene) {
    MaterialNames materials = {
        {"pot", scene.AddMaterial(Plain("Pot white", {0.92f, 0.92f, 0.9f}, 0.35f))},
        {"soil", scene.AddMaterial(Plain("Soil", {0.12f, 0.08f, 0.05f}, 0.95f))},
        {"leaf", scene.AddMaterial(Plain("Monstera leaf", {0.1f, 0.35f, 0.12f}, 0.45f))},
    };
    return Object("Monstera", LoadShape("monstera"), materials);
}

}  // namespace Objects
