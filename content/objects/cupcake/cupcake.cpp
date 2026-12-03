#include "objects/Objects.h"

namespace Objects {

Object Cupcake(Scene& scene) {
    MaterialNames materials = {
        {"paper", scene.AddMaterial(Plain("Cupcake paper", {0.4f, 0.65f, 0.85f}, 0.7f))},
        {"cake", scene.AddMaterial(Plain("Cake", {0.45f, 0.28f, 0.15f}, 0.8f))},
        {"frosting", scene.AddMaterial(Plain("Frosting", {0.95f, 0.9f, 0.85f}, 0.35f))},
        {"cherry", scene.AddMaterial(Plain("Cherry", {0.7f, 0.02f, 0.05f}, 0.15f))},
    };
    return Object("Cupcake", LoadShape("cupcake"), materials);
}

}  // namespace Objects
