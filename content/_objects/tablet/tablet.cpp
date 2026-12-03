#include "objects/Objects.h"

namespace Objects {

Object Tablet(Scene& scene) {
    MaterialNames materials = {
        {"stand", scene.AddMaterial(Plain("Stand grey", {0.55f, 0.56f, 0.58f}, 0.4f, 1.0f))},
        {"screen", scene.AddMaterial(Plain("Screen", {0.02f, 0.03f, 0.05f}, 0.05f))},
        {"body", scene.AddMaterial(Plain("Tablet silver", {0.7f, 0.7f, 0.72f}, 0.3f, 1.0f))},
        {"camera", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.35f))},
    };
    return Object("Tablet", LoadShape("tablet"), materials);
}

}  // namespace Objects
