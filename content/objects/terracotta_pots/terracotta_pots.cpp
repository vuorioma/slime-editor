#include "objects/Objects.h"

namespace Objects {

Object TerracottaPots(Scene& scene) {
    MaterialNames materials = {
        {"clay", scene.AddMaterial(Plain("Terracotta", {0.7f, 0.35f, 0.2f}, 0.85f))},
        {"soil", scene.AddMaterial(Plain("Soil", {0.22f, 0.14f, 0.08f}, 0.95f))},
        {"leaf", scene.AddMaterial(Plain("Seedling", {0.3f, 0.65f, 0.15f}, 0.5f))},
    };
    return Object("TerracottaPots", LoadShape("terracotta_pots"), materials);
}

}  // namespace Objects
