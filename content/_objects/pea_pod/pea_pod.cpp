#include "objects/Objects.h"

namespace Objects {

Object PeaPod(Scene& scene) {
    MaterialNames materials = {
        {"pod", scene.AddMaterial(Plain("Pod green", {0.3f, 0.6f, 0.2f}, 0.45f))},
        {"pea", scene.AddMaterial(Plain("Pea green", {0.35f, 0.7f, 0.2f}, 0.3f))},
    };
    return Object("PeaPod", LoadShape("pea_pod"), materials);
}

}  // namespace Objects
