#include "objects/Objects.h"

namespace Objects {

Object TeddyBear(Scene& scene) {
    MaterialNames materials = {
        {"plush", scene.AddMaterial(Plain("Plush brown", {0.45f, 0.28f, 0.14f}, 0.95f))},
        {"pale", scene.AddMaterial(Plain("Plush tan", {0.8f, 0.65f, 0.45f}, 0.95f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("TeddyBear", LoadShape("teddy_bear"), materials);
}

}  // namespace Objects
