#include "objects/Objects.h"

namespace Objects {

Object PottedPlant(Scene& scene) {
    MaterialNames materials = {
        {"terracotta", scene.AddMaterial(Plain("Terracotta", {0.65f, 0.32f, 0.18f}, 0.8f))},
        {"soil", scene.AddMaterial(Plain("Soil", {0.12f, 0.08f, 0.05f}, 0.95f))},
        {"leaf", scene.AddMaterial(Plain("Spider plant leaf", {0.3f, 0.55f, 0.18f}, 0.55f))},
    };
    return Object("PottedPlant", LoadShape("potted_plant"), materials);
}

}  // namespace Objects
