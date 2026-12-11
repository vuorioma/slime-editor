#include "objects/Objects.h"

namespace Objects {

Object Sandcastle(Scene& scene) {
    MaterialNames materials = {
        {"sand", scene.AddMaterial(Plain("Sand", {0.85f, 0.72f, 0.5f}, 0.9f))},
        {"water", scene.AddMaterial(Pbr("Moat water", {.color = {0.5f, 0.75f, 0.85f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"stick", scene.AddMaterial(Plain("Stick", {0.5f, 0.35f, 0.2f}, 0.8f))},
        {"flag", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
    };
    return Object("Sandcastle", LoadShape("sandcastle"), materials);
}

}  // namespace Objects
