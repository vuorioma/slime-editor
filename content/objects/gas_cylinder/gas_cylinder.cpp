#include "objects/Objects.h"

namespace Objects {

Object GasCylinder(Scene& scene) {
    MaterialNames materials = {
        {"paint", scene.AddMaterial(Plain("Cylinder green", {0.1f, 0.4f, 0.2f}, 0.4f, 0.3f))},
        {"brass", scene.AddMaterial(Plain("Brass", {0.85f, 0.65f, 0.3f}, 0.3f, 1.0f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.62f, 0.63f, 0.65f}, 0.3f, 1.0f))},
    };
    return Object("GasCylinder", LoadShape("gas_cylinder"), materials);
}

}  // namespace Objects
