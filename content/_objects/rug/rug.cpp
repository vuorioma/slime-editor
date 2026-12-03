#include "objects/Objects.h"

namespace Objects {

Object Rug(Scene& scene) {
    MaterialNames materials = {
        {"medallion", scene.AddMaterial(Plain("Rug gold", {0.85f, 0.65f, 0.25f}, 0.95f))},
        {"blue", scene.AddMaterial(Plain("Rug blue", {0.1f, 0.15f, 0.35f}, 0.95f))},
        {"cream", scene.AddMaterial(Plain("Rug cream", {0.9f, 0.85f, 0.72f}, 0.95f))},
        {"red", scene.AddMaterial(Plain("Rug red", {0.55f, 0.08f, 0.08f}, 0.95f))},
    };
    return Object("Rug", LoadShape("rug"), materials);
}

}  // namespace Objects
