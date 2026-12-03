#include "objects/Objects.h"

namespace Objects {

Object StepLadder(Scene& scene) {
    MaterialNames materials = {
        {"aluminium", scene.AddMaterial(Plain("Aluminium", {0.8f, 0.81f, 0.83f}, 0.35f, 1.0f))},
        {"rubber", scene.AddMaterial(Plain("Rubber", {0.04f, 0.04f, 0.04f}, 0.9f))},
    };
    return Object("StepLadder", LoadShape("step_ladder"), materials);
}

}  // namespace Objects
