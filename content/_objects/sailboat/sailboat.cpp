#include "objects/Objects.h"

namespace Objects {

Object Sailboat(Scene& scene) {
    MaterialNames materials = {
        {"hull", scene.AddMaterial(Plain("White", {0.92f, 0.92f, 0.9f}, 0.5f))},
        {"keel", scene.AddMaterial(Plain("Keel", {0.1f, 0.15f, 0.3f}, 0.4f))},
        {"mast", scene.AddMaterial(Plain("Aluminium", {0.8f, 0.81f, 0.83f}, 0.35f, 1.0f))},
        {"sail", scene.AddMaterial(Plain("Sailcloth", {0.95f, 0.94f, 0.9f}, 0.8f))},
    };
    return Object("Sailboat", LoadShape("sailboat"), materials);
}

}  // namespace Objects
