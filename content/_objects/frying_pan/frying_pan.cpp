#include "objects/Objects.h"

namespace Objects {

Object FryingPan(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Cast iron", {0.18f, 0.18f, 0.19f}, 0.55f, 1.0f))},
        {"wood", scene.AddMaterial(Pbr("Pan handle", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.6f, .scale = 0.3f}))},
    };
    return Object("FryingPan", LoadShape("frying_pan"), materials);
}

}  // namespace Objects
