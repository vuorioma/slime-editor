#include "objects/Objects.h"

namespace Objects {

Object Balcony(Scene& scene) {
    MaterialNames materials = {
        {"wall", scene.AddMaterial(Plain("Plaster", {0.85f, 0.8f, 0.72f}, 0.85f))},
        {"stone", scene.AddMaterial(Pbr("Stone", {.colorTexture = "balcony/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
    };
    return Object("Balcony", LoadShape("balcony"), materials);
}

}  // namespace Objects
