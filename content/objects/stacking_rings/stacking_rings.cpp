#include "objects/Objects.h"

namespace Objects {

Object StackingRings(Scene& scene) {
    MaterialNames materials = {
        {"white", scene.AddMaterial(Plain("Toy white", {0.93f, 0.93f, 0.9f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Toy red", {0.8f, 0.08f, 0.06f}, 0.35f))},
        {"orange", scene.AddMaterial(Plain("Toy orange", {0.95f, 0.45f, 0.05f}, 0.35f))},
        {"yellow", scene.AddMaterial(Plain("Toy yellow", {0.95f, 0.8f, 0.1f}, 0.35f))},
        {"green", scene.AddMaterial(Plain("Toy green", {0.15f, 0.6f, 0.2f}, 0.35f))},
        {"blue", scene.AddMaterial(Plain("Toy blue", {0.1f, 0.3f, 0.8f}, 0.35f))},
        {"violet", scene.AddMaterial(Plain("Toy violet", {0.5f, 0.2f, 0.7f}, 0.35f))},
    };
    return Object("StackingRings", LoadShape("stacking_rings"), materials);
}

}  // namespace Objects
