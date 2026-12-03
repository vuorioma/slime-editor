#include "objects/Objects.h"

namespace Objects {

Object Cushion(Scene& scene) {
    MaterialNames materials = {
        {"fabric", scene.AddMaterial(Plain("Cushion mustard", {0.8f, 0.6f, 0.15f}, 0.9f))},
        {"piping", scene.AddMaterial(Plain("Piping", {0.15f, 0.12f, 0.1f}, 0.8f))},
    };
    return Object("Cushion", LoadShape("cushion"), materials);
}

}  // namespace Objects
