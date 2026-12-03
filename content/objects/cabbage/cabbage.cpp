#include "objects/Objects.h"

namespace Objects {

Object Cabbage(Scene& scene) {
    MaterialNames materials = {
        {"heart", scene.AddMaterial(Plain("Cabbage heart", {0.55f, 0.7f, 0.35f}, 0.5f))},
        {"leaf", scene.AddMaterial(Plain("Cabbage leaf", {0.25f, 0.5f, 0.2f}, 0.55f))},
    };
    return Object("Cabbage", LoadShape("cabbage"), materials);
}

}  // namespace Objects
