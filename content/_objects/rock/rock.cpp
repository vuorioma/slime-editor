#include "objects/Objects.h"

namespace Objects {

Object Rock(Scene& scene) {
    MaterialNames materials = {
        {"moss", scene.AddMaterial(Plain("Moss", {0.22f, 0.32f, 0.1f}, 0.9f))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.8f, 0.8f, 0.8f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
    };
    return Object("Rock", LoadShape("rock"), materials);
}

}  // namespace Objects
