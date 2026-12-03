#include "objects/Objects.h"

namespace Objects {

Object Toaster(Scene& scene) {
    MaterialNames materials = {
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
        {"black", scene.AddMaterial(Plain("Black", {0.03f, 0.03f, 0.035f}, 0.4f))},
        {"toast", scene.AddMaterial(Plain("Toast", {0.7f, 0.45f, 0.2f}, 0.85f))},
    };
    return Object("Toaster", LoadShape("toaster"), materials);
}

}  // namespace Objects
