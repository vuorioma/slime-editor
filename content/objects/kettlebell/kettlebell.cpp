#include "objects/Objects.h"

namespace Objects {

Object Kettlebell(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Band yellow", {0.9f, 0.75f, 0.1f}, 0.4f))},
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.06f, 0.06f, 0.06f}, 0.55f, 0.7f))},
    };
    return Object("Kettlebell", LoadShape("kettlebell"), materials);
}

}  // namespace Objects
