#include "objects/Objects.h"

namespace Objects {

Object Throne(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Dais stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"gold", scene.AddMaterial(Plain("Gold", {1.0f, 0.77f, 0.34f}, 0.25f, 1.0f))},
        {"velvet", scene.AddMaterial(Plain("Velvet", {0.5f, 0.05f, 0.08f}, 0.85f))},
        {"gem", scene.AddMaterial(Plain("Ruby", {0.7f, 0.03f, 0.08f}, 0.1f))},
    };
    return Object("Throne", LoadShape("throne"), materials);
}

}  // namespace Objects
