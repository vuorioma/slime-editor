#include "objects/Objects.h"

namespace Objects {

Object Cauldron(Scene& scene) {
    MaterialNames materials = {
        {"iron", scene.AddMaterial(Plain("Iron", {0.18f, 0.18f, 0.19f}, 0.55f, 1.0f))},
        {"brew", scene.AddMaterial(Pbr("Brew glow", {.color = {}, .emission = {0.4f, 2.4f, 0.5f}}))},
        {"log", scene.AddMaterial(Plain("Log", {0.25f, 0.16f, 0.1f}, 0.9f))},
        {"fire", scene.AddMaterial(Pbr("Fire", {.color = {}, .emission = {10.0f, 4.0f, 0.8f}}))},
    };
    return Object("Cauldron", LoadShape("cauldron"), materials);
}

}  // namespace Objects
