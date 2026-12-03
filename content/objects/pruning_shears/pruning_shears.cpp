#include "objects/Objects.h"

namespace Objects {

Object PruningShears(Scene& scene) {
    MaterialNames materials = {
        {"steel", scene.AddMaterial(Plain("Blade steel", {0.75f, 0.75f, 0.77f}, 0.2f, 1.0f))},
        {"grip", scene.AddMaterial(Plain("Grip red", {0.8f, 0.1f, 0.08f}, 0.5f))},
    };
    return Object("PruningShears", LoadShape("pruning_shears"), materials);
}

}  // namespace Objects
