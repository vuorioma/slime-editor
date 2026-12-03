#include "objects/Objects.h"

namespace Objects {

Object Toilet(Scene& scene) {
    MaterialNames materials = {
        {"porcelain", scene.AddMaterial(Plain("Porcelain", {0.94f, 0.94f, 0.92f}, 0.15f))},
        {"seat", scene.AddMaterial(Plain("Seat", {0.92f, 0.92f, 0.9f}, 0.3f))},
        {"chrome", scene.AddMaterial(Plain("Chrome", {0.85f, 0.85f, 0.87f}, 0.1f, 1.0f))},
    };
    return Object("Toilet", LoadShape("toilet"), materials);
}

}  // namespace Objects
