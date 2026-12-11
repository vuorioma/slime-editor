#include "objects/Objects.h"

namespace Objects {

Object BirdBath(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.75f, 0.75f, 0.75f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"water", scene.AddMaterial(Pbr("Bath water", {.color = {0.6f, 0.8f, 0.85f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"bird", scene.AddMaterial(Plain("Robin", {0.45f, 0.3f, 0.2f}, 0.8f))},
        {"beak", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
    };
    return Object("BirdBath", LoadShape("bird_bath"), materials);
}

}  // namespace Objects
