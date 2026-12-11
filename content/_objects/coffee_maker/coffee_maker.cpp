#include "objects/Objects.h"

namespace Objects {

Object CoffeeMaker(Scene& scene) {
    MaterialNames materials = {
        {"body", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"steel", scene.AddMaterial(Plain("Brushed steel", {0.7f, 0.71f, 0.72f}, 0.3f, 1.0f))},
        {"glass", scene.AddMaterial(Pbr("Glass", {.color = {0.95f, 0.97f, 0.97f}, .roughness = 0.02f, .alpha = 0.0f}))},
        {"coffee", scene.AddMaterial(Plain("Coffee", {0.12f, 0.06f, 0.03f}, 0.08f))},
        {"switch", scene.AddMaterial(Pbr("Switch red", {.color = {}, .emission = {2.0f, 0.2f, 0.1f}}))},
    };
    return Object("CoffeeMaker", LoadShape("coffee_maker"), materials);
}

}  // namespace Objects
