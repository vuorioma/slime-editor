#include "objects/Objects.h"

namespace Objects {

Object Seashell(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Shell band", {0.75f, 0.45f, 0.3f}, 0.4f))},
        {"shell", scene.AddMaterial(Plain("Shell", {0.95f, 0.88f, 0.78f}, 0.35f))},
        {"lip", scene.AddMaterial(Plain("Shell pink", {0.95f, 0.7f, 0.65f}, 0.3f))},
    };
    return Object("Seashell", LoadShape("seashell"), materials);
}

}  // namespace Objects
