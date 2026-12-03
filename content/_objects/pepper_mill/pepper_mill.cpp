#include "objects/Objects.h"

namespace Objects {

Object PepperMill(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Textured("Walnut", "chair/DarkWood", 1.0f, 0.4f))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
        {"salt", scene.AddMaterial(Plain("Salt", {0.95f, 0.95f, 0.95f}, 0.7f))},
    };
    return Object("PepperMill", LoadShape("pepper_mill"), materials);
}

}  // namespace Objects
