#include "objects/Objects.h"

namespace Objects {

Object Plate(Scene& scene) {
    MaterialNames materials = {
        {"glaze", scene.AddMaterial(Plain("Blue glaze", {0.12f, 0.25f, 0.6f}, 0.2f))},
        {"porcelain", scene.AddMaterial(Plain("Porcelain", {0.93f, 0.93f, 0.9f}, 0.25f))},
    };
    return Object("Plate", LoadShape("plate"), materials);
}

}  // namespace Objects
