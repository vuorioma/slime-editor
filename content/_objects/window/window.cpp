#include "objects/Objects.h"

namespace Objects {

Object Window(Scene& scene) {
    MaterialNames materials = {
        {"wall", scene.AddMaterial(Plain("Plaster", {0.85f, 0.8f, 0.72f}, 0.85f))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"paint", scene.AddMaterial(Plain("Frame white", {0.93f, 0.93f, 0.9f}, 0.45f))},
        {"glass", scene.AddMaterial(Pbr("Window glass", {.color = {0.9f, 0.95f, 0.95f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"box", scene.AddMaterial(Plain("Box green", {0.15f, 0.3f, 0.2f}, 0.6f))},
        {"flower", scene.AddMaterial(Plain("Geranium", {0.85f, 0.1f, 0.15f}, 0.6f))},
    };
    return Object("Window", LoadShape("window"), materials);
}

}  // namespace Objects
