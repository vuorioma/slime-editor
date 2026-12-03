#include "objects/Objects.h"

namespace Objects {

Object GardenGate(Scene& scene) {
    MaterialNames materials = {
        {"stone", scene.AddMaterial(Textured("Stone", "fluted_column/Concrete", 1.0f, 0.85f))},
        {"iron", scene.AddMaterial(Plain("Wrought iron", {0.05f, 0.05f, 0.05f}, 0.5f, 0.8f))},
    };
    return Object("GardenGate", LoadShape("garden_gate"), materials);
}

}  // namespace Objects
