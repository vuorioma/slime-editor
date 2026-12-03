#include "objects/Objects.h"

namespace Objects {

Object Lemon(Scene& scene) {
    MaterialNames materials = {
        {"peel", scene.AddMaterial(Plain("Lemon peel", {0.95f, 0.82f, 0.15f}, 0.4f))},
        {"stem", scene.AddMaterial(Plain("Leaf green", {0.16f, 0.4f, 0.1f}, 0.55f))},
    };
    return Object("Lemon", LoadShape("lemon"), materials);
}

}  // namespace Objects
