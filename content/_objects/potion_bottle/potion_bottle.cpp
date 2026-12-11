#include "objects/Objects.h"

namespace Objects {

Object PotionBottle(Scene& scene) {
    MaterialNames materials = {
        {"glass", scene.AddMaterial(Pbr("Flask glass", {.color = {0.95f, 0.97f, 0.97f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"potion", scene.AddMaterial(Pbr("Potion glow", {.color = {}, .emission = {0.6f, 3.0f, 0.8f}}))},
        {"cork", scene.AddMaterial(Plain("Cork", {0.6f, 0.45f, 0.3f}, 0.8f))},
        {"string", scene.AddMaterial(Plain("String", {0.85f, 0.8f, 0.65f}, 0.9f))},
        {"tag", scene.AddMaterial(Plain("Tag", {0.9f, 0.85f, 0.7f}, 0.8f))},
    };
    return Object("PotionBottle", LoadShape("potion_bottle"), materials);
}

}  // namespace Objects
