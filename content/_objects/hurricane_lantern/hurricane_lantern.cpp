#include "objects/Objects.h"

namespace Objects {

Object HurricaneLantern(Scene& scene) {
    MaterialNames materials = {
        {"red", scene.AddMaterial(Plain("Lantern red", {0.6f, 0.07f, 0.05f}, 0.35f, 0.2f))},
        {"metal", scene.AddMaterial(Plain("Lantern metal", {0.3f, 0.3f, 0.32f}, 0.4f, 1.0f))},
        {"glass", scene.AddMaterial(Glass("Lantern glass", {0.95f, 0.95f, 0.9f}, 0.5f))},
        {"flame", scene.AddMaterial(Glowing("Flame", {9.0f, 4.5f, 1.2f}))},
    };
    return Object("HurricaneLantern", LoadShape("hurricane_lantern"), materials);
}

}  // namespace Objects
