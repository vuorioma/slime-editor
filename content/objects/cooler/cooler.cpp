#include "objects/Objects.h"

namespace Objects {

Object Cooler(Scene& scene) {
    MaterialNames materials = {
        {"blue", scene.AddMaterial(Plain("Cooler blue", {0.1f, 0.35f, 0.7f}, 0.35f))},
        {"white", scene.AddMaterial(Plain("Cooler white", {0.92f, 0.92f, 0.9f}, 0.35f))},
        {"grey", scene.AddMaterial(Plain("Cooler grey", {0.45f, 0.46f, 0.48f}, 0.4f))},
    };
    return Object("Cooler", LoadShape("cooler"), materials);
}

}  // namespace Objects
