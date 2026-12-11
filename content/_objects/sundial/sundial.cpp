#include "objects/Objects.h"

namespace Objects {

Object Sundial(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.color = {0.75f, 0.75f, 0.75f}, .colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"bronze", scene.AddMaterial(Plain("Bronze", {0.55f, 0.38f, 0.2f}, 0.4f, 1.0f))},
    };
    return Object("Sundial", LoadShape("sundial"), materials);
}

}  // namespace Objects
