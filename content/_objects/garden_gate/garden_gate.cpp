#include "objects/Objects.h"

namespace Objects {

Object GardenGate(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Pbr("Stone", {.colorTexture = "fluted_column/Concrete_Albedo", .roughness = 0.85f, .scale = 1.0f}))},
        {"iron", scene.AddMaterial(Plain("Wrought iron", {0.05f, 0.05f, 0.05f}, 0.5f, 0.8f))},
    };
    return Object("GardenGate", LoadShape("garden_gate"), materials);
}

}  // namespace Objects
