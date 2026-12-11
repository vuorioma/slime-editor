#include "objects/Objects.h"

namespace Objects {

Object Lighthouse(Scene& scene) {
    MaterialNames materials = {
        {"rock", scene.AddMaterial(Pbr("Rock", {.color = {0.6f, 0.6f, 0.6f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 2.0f}))},
        {"white", scene.AddMaterial(Plain("Beach white", {0.94f, 0.94f, 0.92f}, 0.4f))},
        {"red", scene.AddMaterial(Plain("Beach red", {0.8f, 0.08f, 0.06f}, 0.4f))},
        {"dark", scene.AddMaterial(Plain("Lantern black", {0.05f, 0.05f, 0.05f}, 0.4f, 0.6f))},
        {"glass", scene.AddMaterial(Pbr("Lantern glass", {.color = {0.95f, 0.97f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"lamp", scene.AddMaterial(Pbr("Lighthouse lamp", {.color = {}, .emission = {12.0f, 10.0f, 6.0f}}))},
    };
    return Object("Lighthouse", LoadShape("lighthouse"), materials);
}

}  // namespace Objects
