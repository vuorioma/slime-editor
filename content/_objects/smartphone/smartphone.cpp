#include "objects/Objects.h"

namespace Objects {

Object Smartphone(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black plastic", {0.03f, 0.03f, 0.035f}, 0.45f))},
        {"screen", scene.AddMaterial(Pbr("Screen", {.color = {}, .emission = {0.5f, 0.75f, 1.1f}}))},
        {"lens", scene.AddMaterial(Pbr("Camera lens", {.color = {0.3f, 0.35f, 0.4f}, .roughness = 0.02f, .alpha = 0.0f}))},
    };
    return Object("Smartphone", LoadShape("smartphone"), materials);
}

}  // namespace Objects
