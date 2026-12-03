#include "objects/Objects.h"

namespace Objects {

Object Dumbbell(Scene& scene) {
    MaterialNames materials = {
        {"rubber", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.03f}, 0.5f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
    };
    return Object("Dumbbell", LoadShape("dumbbell"), materials);
}

}  // namespace Objects
