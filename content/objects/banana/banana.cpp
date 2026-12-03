#include "objects/Objects.h"

namespace Objects {

Object Banana(Scene& scene) {
    MaterialNames materials = {
        {"peel", scene.AddMaterial(Plain("Banana peel", {0.92f, 0.76f, 0.15f}, 0.45f))},
        {"stem", scene.AddMaterial(Plain("Banana stem", {0.25f, 0.2f, 0.08f}, 0.7f))},
    };
    return Object("Banana", LoadShape("banana"), materials);
}

}  // namespace Objects
