#include "objects/Objects.h"

namespace Objects {

Object FryingPan(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.18f, 0.18f, 0.19f}, 0.55f, 1.0f))},
        {"wood", scene.AddMaterial(Textured("Pan handle", "chair/DarkWood", 0.3f, 0.6f))},
    };
    return Object("FryingPan", LoadShape("frying_pan"), materials);
}

}  // namespace Objects
