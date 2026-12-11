#include "objects/Objects.h"

namespace Objects {

Object PepperMill(Scene& scene) {
    MaterialNames materials = {
        {"wood", scene.AddMaterial(Pbr("Walnut", {.colorTexture = "chair/DarkWood_Albedo", .roughness = 0.4f, .scale = 1.0f}))},
        {"steel", scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.77f}, 0.25f, 1.0f))},
        {"salt", scene.AddMaterial(Plain("Salt", {0.95f, 0.95f, 0.95f}, 0.7f))},
    };
    return Object("PepperMill", LoadShape("pepper_mill"), materials);
}

}  // namespace Objects
