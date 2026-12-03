#include "objects/Objects.h"

namespace Objects {

Object Pizza(Scene& scene) {
    MaterialNames materials = {
        {"crust", scene.AddMaterial(Plain("Crust", {0.8f, 0.6f, 0.3f}, 0.8f))},
        {"sauce", scene.AddMaterial(Plain("Tomato sauce", {0.6f, 0.1f, 0.04f}, 0.4f))},
        {"cheese", scene.AddMaterial(Plain("Cheese", {0.98f, 0.85f, 0.45f}, 0.5f))},
        {"pepperoni", scene.AddMaterial(Plain("Pepperoni", {0.6f, 0.12f, 0.08f}, 0.4f))},
    };
    return Object("Pizza", LoadShape("pizza"), materials);
}

}  // namespace Objects
