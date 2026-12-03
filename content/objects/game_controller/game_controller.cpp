#include "objects/Objects.h"

namespace Objects {

Object GameController(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Controller grey", {0.12f, 0.12f, 0.14f}, 0.45f))},
        {"pad", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
        {"green", scene.AddMaterial(Plain("Button green", {0.1f, 0.6f, 0.2f}, 0.2f))},
        {"red", scene.AddMaterial(Plain("Button red", {0.75f, 0.08f, 0.08f}, 0.2f))},
        {"blue", scene.AddMaterial(Plain("Button blue", {0.1f, 0.3f, 0.8f}, 0.2f))},
        {"yellow", scene.AddMaterial(Plain("Button yellow", {0.9f, 0.75f, 0.1f}, 0.2f))},
    };
    return Object("GameController", LoadShape("game_controller"), materials);
}

}  // namespace Objects
