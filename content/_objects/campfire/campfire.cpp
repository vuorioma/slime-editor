#include "objects/Objects.h"

namespace Objects {

Object Campfire(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.7f, 0.7f, 0.7f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"wood", scene.AddMaterial(Plain("Bark", {0.22f, 0.15f, 0.1f}, 0.9f))},
        {"ember", scene.AddMaterial(Pbr("Embers", {.color = {}, .emission = {6.0f, 1.5f, 0.2f}}))},
        {"flame", scene.AddMaterial(Pbr("Campfire flame", {.color = {}, .emission = {10.0f, 4.0f, 0.8f}}))},
    };
    return Object("Campfire", LoadShape("campfire"), materials);
}

}  // namespace Objects
