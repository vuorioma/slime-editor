#include "objects/Objects.h"

namespace Objects {

Object WarningSign(Scene& scene) {
    MaterialNames materials = {
        {"concrete", scene.AddMaterial(Textured("Concrete", "fluted_column/Concrete", 1.0f, 0.85f))},
        {"metal", scene.AddMaterial(Plain("Galvanized", {0.65f, 0.66f, 0.68f}, 0.4f, 1.0f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.45f))},
        {"yellow", scene.AddMaterial(Plain("Sign yellow", {0.95f, 0.75f, 0.05f}, 0.4f))},
    };
    return Object("WarningSign", LoadShape("warning_sign"), materials);
}

}  // namespace Objects
