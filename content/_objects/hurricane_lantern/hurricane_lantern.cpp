#include "objects/Objects.h"

namespace Objects {

Object HurricaneLantern(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Lantern red", {0.6f, 0.07f, 0.05f}, 0.35f, 0.2f))},
        {"metal", scene.AddMaterial(Plain("Lantern metal", {0.3f, 0.3f, 0.32f}, 0.4f, 1.0f))},
        {"glass", scene.AddMaterial(Pbr("Lantern glass", {.color = {0.95f, 0.95f, 0.9f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"flame", scene.AddMaterial(Pbr("Flame", {.color = {}, .emission = {9.0f, 4.5f, 1.2f}}))},
    };
    return Object("HurricaneLantern", LoadShape("hurricane_lantern"), materials);
}

}  // namespace Objects
