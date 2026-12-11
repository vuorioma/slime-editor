#include "objects/Objects.h"

namespace Objects {

Object WineBottle(Scene& scene) {
    MaterialNames materials = {
        {"label", scene.AddMaterial(Plain("Label paper", {0.9f, 0.86f, 0.74f}, 0.7f))},
        {"glass", scene.AddMaterial(Pbr("Bottle glass", {.color = {0.25f, 0.55f, 0.3f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"cork", scene.AddMaterial(Plain("Cork", {0.6f, 0.45f, 0.3f}, 0.8f))},
    };
    return Object("WineBottle", LoadShape("wine_bottle"), materials);
}

}  // namespace Objects
