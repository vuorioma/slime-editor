#include "objects/Objects.h"

namespace Objects {

Object Bollard(Scene& scene) {
    MaterialNames materials = {
        {"band", scene.AddMaterial(Plain("Reflective white", {0.95f, 0.95f, 0.95f}, 0.25f))},
        {"iron", scene.AddMaterial(Plain("Wrought iron", {0.05f, 0.05f, 0.05f}, 0.5f, 0.8f))},
    };
    return Object("Bollard", LoadShape("bollard"), materials);
}

}  // namespace Objects
